#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

void send_message(int sock, const char *msg){
    uint32_t len = strlen(msg);
    uint32_t nlen = htonl(len);

    send(sock, &nlen, sizeof(nlen), 0);

    send(sock, msg, len, 0);
}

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

void send_file(int sock, const char *filename){
    FILE *fp = fopen(filename, "rb");
    if(!fp){
        printf("Cannot open file: %s\n", filename);
        return;
    }

    char chunk[512];
    while(1){
        size_t r = fread(chunk, 1, sizeof(chunk), fp);
        if(r == 0) break;

        char sendbuf[600];
        snprintf(sendbuf, sizeof(sendbuf), "/chunk %.*s", (int)r, chunk);

        send_message(sock, sendbuf);
    }

    fclose(fp);

    send_message(sock, "/file_end");

    printf("File %s sent.\n", filename);
}

int main(void){
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {0};//クライアントの箱を作り中身を空にする。
    addr.sin_family = AF_INET;//通信方法をIPv4指定
    addr.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (struct sockaddr *)&addr, sizeof(addr));

    printf("Connected to chat server.\n");

    fd_set readfds;

    while(1){
        FD_ZERO(&readfds);
        FD_SET(0, &readfds);
        FD_SET(sock, &readfds);

        int max_fd = sock;

        select(max_fd + 1, &readfds, NULL, NULL, NULL);
        
        //キーボード入力（送信時？？）
        if(FD_ISSET(0, &readfds)){
            char buf[1024];
            fgets(buf, sizeof(buf), stdin);
            if(strncmp(buf, "/file ", 6)== 0){
                char *filename = buf + 6;
                filename[strcspn(filename, "\n")] = '\0';

                send_message(sock, buf);

                char reply[1024];
                int n = recv_message(sock, reply, sizeof(reply));
                if(n <= 0 || strcmp(reply, "FILE_OK") != 0){
                    printf("Server refused file.\n");
                    continue;
                }
                send_file(sock, filename);
                continue;
            }

            if(strcmp(buf, "/quit")== 0 || strcmp(buf, "/quit\n") == 0){
                send_message(sock, "/quit");
                printf("Bye!\n");
                break;
            }
            send_message(sock, buf);
        }

        //受信時
        if(FD_ISSET(sock, &readfds)){
            char buf[1024];
            int n = recv_message(sock, buf, sizeof(buf));

            if(n <= 0){
                printf("recv error\n");
                break;
            }

            printf("[chat]: %s\n", buf);
        }
    }
    close(sock);
    return 0;
}