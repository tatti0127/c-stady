#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<sys/select.h>

int recv_message(int fd, char *buf, size_t bufsize){
    uint32_t nlen;
    ssize_t n;

    n = recv(fd, &nlen, sizeof(nlen), 0);
    if(n <= 0) return -1;
    
    uint32_t len = ntohl(nlen);

    if(len >= bufsize){
        return -1;
    }

    size_t got = 0;
    while(got < len){
        n = recv(fd, buf + got, len - got, 0);
        if(n <= 0) return -1;
        got += n;
    }

    buf[len] = '\0';
    return len;
}

void send_message(int fd, const char *msg){
    uint32_t len = strlen(msg);
    uint32_t nlen = htonl(len);

    send(fd, &nlen, sizeof(nlen), 0);
    send(fd, msg, len, 0);
}

int main(void){

    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server,5);

    printf("Server started. Waiting for client...\n");

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(server, &readfds);

    int max_fd = server;

    char names[FD_SETSIZE][32];
    memset(names, 0, sizeof(names));

    FILE *fileptrs[FD_SETSIZE];
    memset(fileptrs, 0, sizeof(fileptrs));

    uint32_t filesize[FD_SETSIZE];

    while(1){
        fd_set tmp = readfds;
        
        int ready = select(max_fd + 1, &tmp, NULL, NULL, NULL);
        if(ready <= 0){
            perror("select");
            break;
        }

        if(FD_ISSET(server, &tmp)){
            int client = accept(server, NULL, NULL);
            if(client < 0){
                perror("accept");
                continue;
            }

            printf("New client connected: fd=%d\n", client);

            FD_SET(client, &readfds);
            if(client > max_fd){
                max_fd = client;
            }
        }

        for(int fd = 0; fd <= max_fd; fd++){

            if(fd == server) continue;

            if(FD_ISSET(fd, &tmp)){
                uint16_t type;
                uint32_t len;
                if(recv(fd, &type, sizeof(type), 0) <= 0) goto disconnect;
                type = ntohs(type);

                if(recv(fd, &len, sizeof(len), 0) <= 0) goto disconnect;
                len = ntohl(len);

                unsigned char *data = NULL;
                if(len > 0){
                    data = malloc(len);
                    size_t got = 0;

                    while(got < len){
                        ssize_t n = recv(fd, data + got, len - got, 0);
                        if(n <= 0) goto disconnect;
                        got += n;
                    }
                }
                
                if(type == 1){
                    //file_start
                    if(fileptrs[fd]){
                        fclose(fileptrs[fd]);
                        fileptrs[fd] = NULL;
                    }

                    if(len < sizeof(uint32_t)){
                        goto disconnect;
                    }
                    int filename_len = len - sizeof(uint32_t);

                    uint32_t fsize_net;
                    memcpy(&fsize_net, data + filename_len, sizeof(uint32_t));
                    uint32_t total_size = ntohl(fsize_net);

                    char *filename = malloc(filename_len + 1);
                    memcpy(filename, data, filename_len);
                    filename[filename_len] = '\0';

                    filesize[fd] = total_size;
                    
                    for(int other = 0; other <= max_fd; other++){
                        if(other == server) continue;
                        if(other == fd) continue;
                        if(!FD_ISSET(other, &readfds)) continue;

                        uint16_t t = htons(1);
                        uint32_t l = htonl(len);

                        send(other, &t, sizeof(t), 0);
                        send(other, &l, sizeof(l), 0);
                        send(other, data, len, 0);
                    }
                    FILE *fp = fopen(filename, "wb");
                    if(!fp){
                        uint16_t t = htons(101);
                        uint32_t zero = 0;
                        send(fd, &t, sizeof(t), 0);
                        send(fd, &zero, sizeof(zero), 0);
                    }else{
                        fileptrs[fd] = fp;
                        filesize[fd] = total_size;
                        uint16_t t = htons(100);//file_ok
                        uint32_t zero = 0;
                        send(fd, &t, sizeof(t), 0);
                        send(fd, &zero, sizeof(zero), 0);
                    }

                
                    free(filename);
                    continue;
                }else if(type == 2){//chunk
                    if(fileptrs[fd]){
                        fwrite(data, 1, len, fileptrs[fd]);
                    }else{
                        uint16_t t = htons(101);
                        uint32_t zero = 0;
                        send(fd, &t, sizeof(t), 0);
                        send(fd, &zero, sizeof(zero), 0);
                        continue;
                    }
                    for(int other = 0; other <= max_fd; other++){
                        if(other == server) continue;
                        if(other == fd) continue;
                        if(!FD_ISSET(other, &readfds)) continue;

                        uint16_t t = htons(2);
                        uint32_t l = htonl(len);

                        send(other, &t, sizeof(t), 0);
                        send(other, &l, sizeof(l), 0);
                        send(other, data, len, 0);
                    }
                }else if(type == 3){// file_end
                    if(fileptrs[fd]){
                        fclose(fileptrs[fd]);
                        fileptrs[fd] = NULL;
                    }

                    for(int other = 0; other <= max_fd; other++){
                        if(other == server) continue;
                        if(other == fd) continue;
                        if(!FD_ISSET(other, &readfds)) continue;

                        uint16_t t = htons(3);
                        uint32_t l = htonl(0);

                        send(other, &t, sizeof(t), 0);
                        send(other, &l, sizeof(l), 0);
                    }

                    uint16_t t = htons(102);
                    uint32_t zero = 0;
                    send(fd, &t, sizeof(t), 0);
                    send(fd, &zero, sizeof(zero), 0);
                }else if(type == 10){
                    const char *name = (names[fd][0] ? names[fd] : "Guest");

                    char msg[1100];
                    snprintf(msg, sizeof(msg), "%s: %.*s", name, len, data);

                    for(int other = 0; other <= max_fd; other++){
                        if(other == server) continue;
                        if(other == fd) continue;
                        if(!FD_ISSET(other, &readfds)) continue;

                        uint16_t t = htons(10);
                        uint32_t l = htonl(strlen(msg));

                        send(other, &t, sizeof(t), 0);
                        send(other, &l, sizeof(l), 0);
                        send(other, msg, strlen(msg), 0);
                    }
                }else if(type == 11){//name
                    if(len > 0){
                        snprintf(names[fd], sizeof(names[fd]), "%.*s\n", len, data);

                        uint16_t t = htons(11);
                        uint32_t l = htonl(0);
                        send(fd, &t, sizeof(t), 0);
                        send(fd, &l, sizeof(l), 0);
                    }
                }else if(type == 12){//who
                    char list[2048];
                    list[0] = '\0';
                    for(int i = 0; i < max_fd; i++){
                        if(server == i) continue;
                        if(FD_ISSET(i, &readfds)){
                            const char *nm = (names[i][0] ? names[i] : "Guest");
                            strcat(list, nm);
                            strcat(list, "\n");
                        }
                    }
                    uint16_t t = htons(12);
                    uint32_t l = htonl(strlen(list));
                    send(fd, &t, sizeof(t), 0);
                    send(fd, &l, sizeof(l), 0);
                    send(fd, list, strlen(list), 0);
                }else if(type ==13){//quit
                    close(fd);
                    FD_CLR(fd, &readfds);
                    names[fd][0] = '\0';
                }
                if(data) free(data);
                continue;
        disconnect:
                printf("Client disconnect: fd=%d\n", fd);
                close(fd);
                FD_CLR(fd, &readfds);
                names[fd][0] = '\0';
                if(data) free(data);
                continue;
            }
        }
    }
    close(server);
    return 0;
}