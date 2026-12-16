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
                char buf[1024];
                int n = recv_message(fd, buf, sizeof(buf));
                if(n <= 0){
                    printf("Client disconnect: fd=%d\n", fd);
                    close(fd);
                    FD_CLR(fd, &readfds);
                    names[fd][0] = '\0';

                    if(fileptrs[fd]){
                    fclose(fileptrs[fd]);
                    fileptrs[fd] = NULL;
                    }
                    continue;
                }else{
                    printf("Receive from fd=%d: %s\n", fd, buf);
                    //quit（切断処理）
                    if(strcmp(buf, "/quit")== 0){
                        printf("Client quit: fd=%d\n", fd);
                        close(fd);
                        FD_CLR(fd, &readfds);
                        names[fd][0]= '\0';
                        continue;
                    }
                    //nameコマンド判定
                    if(strncmp(buf, "/name ", 6) == 0){//strncmpは前2つ(bufと"")が完全一致の場合は0
                        char *newname = buf + 6;
                        newname[strcspn(newname, "\n")] = '\0';
                        size_t newlen = strlen(newname);

                        if(newlen == 0){
                            send_message(fd, "Error: name cannot be empty.");
                            continue;
                        }else if(newlen > 31){
                            send_message(fd, "Error: name too long (max 31 chars).");
                            continue;
                        }

                        for(int other = 0; other <= max_fd; other++){
                            if(other == server) continue;
                            if(!FD_ISSET(other, &readfds)) continue;
                            if(strcmp(names[other], newname) == 0){
                                send_message(fd, "Error: name already in use.");
                                goto name_end;
                            }
                        }

                        strncpy(names[fd], newname, sizeof(names[fd]) - 1);
                        names[fd][31] = '\0';

                        printf("Client %d changed name to %s\n", fd, names[fd]);

                        char msg[128];
                        snprintf(msg, sizeof(msg), "%s has changed name to %s\n", names[fd], newname);

                        for(int other = 0; other <= max_fd; other++){
                            if(other == server) continue;
                            if(other == fd) continue;
                            if(!FD_ISSET(other, &readfds)) continue;
                            send_message(other, msg);
                        }
                        name_end:
                        continue;//名前判定後に通常メッセージと混同するのを防ぐため
                    }
                    //who
                    if(strcmp(buf, "/who") == 0){
                        char list[1024];
                        int pos = 0;

                        pos += snprintf(list + pos, sizeof(list), "[chat]: 現在の参加者一覧\n");

                        for(int other = 0; other <= max_fd; other++){
                            if(other == server) continue;
                            if(!FD_ISSET(other, &readfds)) continue;

                            const char *name = (names[other][0] ? names[other] :"Guest");
                            pos += snprintf(list + pos, sizeof(list) - pos, "- %s\n", name);
                        }
                        send_message(fd, list);
                        continue;
                    }
                    //file送信
                    if(strncmp(buf, "/file ", 6)== 0){
                        char *filename = buf + 6;
                        filename[strcspn(filename, "\n")]= '\0';

                        //ファイルを開く
                        FILE *fp = fopen(filename, "wb");
                        if(!fp){
                            send_message(fd, "Error: cannot open file.");
                            continue;
                        }
                        fileptrs[fd] = fp;
                        send_message(fd, "FILE_OK");
                        continue;
                    }


                    if(strncmp(buf, "/chunk ", 7)== 0){
                        char *data = buf + 7;
                    
                        if(fileptrs[fd]){
                            fwrite(data, 1, strlen(data), fileptrs[fd]);
                        }
                        continue;
                    }

                    if(strcmp(buf, "/file_end")== 0){
                        if(fileptrs[fd]){
                            fclose(fileptrs[fd]);
                            fileptrs[fd] = NULL;
                        }

                        send_message(fd, "FILE_RECEIVED");
                        continue;
                    }
                
                    //通常メッセージ
                    char msg[1100];
                    const char *name = (names[fd][0] ? names[fd] : "Guest");
                    snprintf(msg, sizeof(msg), "%s: %s", name, buf);

                    for(int other = 0; other <= max_fd; other++){
                        if(other == server) continue;
                        if(other == fd) continue;
                        if(!FD_ISSET(other, &readfds)) continue;
                        send_message(other, msg);
                    }
                }
            }
        }
    }
    close(server);
    return 0;
}