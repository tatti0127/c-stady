#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <unistd.h>
#include<arpa/inet.h>
#include<sys/socket.h>
#include<sys/select.h>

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
                ssize_t n = recv(fd, buf, sizeof(buf), 0);
                if(n <= 0){
                    printf("Client disconnect: fd=%d\n", fd);
                    close(fd);
                    FD_CLR(fd, &readfds);
                    names[fd][0] = '\0';
                }else{
                    buf[n] = '\0';
                    printf("Receive from fd=%d: %s\n", fd, buf);
                    //nameコマンド判定
                    if(strncmp(buf, "/name ", 6) == 0){//strncmpは前2つ(bufと"")が完全一致の場合は0
                        char *newname = buf + 6;

                        newname[strcspn(newname, "\n")] = '\0';

                        strncpy(names[fd], newname, sizeof(names[fd]) - 1);
                        names[fd][31] = '\0';

                        printf("Client %d changed name to %s\n", fd, names[fd]);

                        char msg[128];
                        snprintf(msg, sizeof(msg), "%s has changed name to %s\n", names[fd], newname);

                        for(int other = 0; other <= max_fd; other++){
                            if(other == server) continue;
                            if(other == fd) continue;
                            if(!FD_ISSET(other, &readfds)) continue;
                            send(other, msg, strlen(msg), 0);
                        }

                        continue;//名前判定後に通常メッセージと混同するのを防ぐため
                    }
                    //who判定
                    if(strncmp(buf, "/who", 4)){
                        char list[1024];
                        int pos = 0;

                        pos += snprintf(list + pos, sizeof(list), "[chat]: 現在の参加者一覧\n");

                        for(int other = 0; other <= max_fd; other++){
                            if(other == server) continue;
                            if(!FD_ISSET(other, &readfds)) continue;

                            const char *name = (names[other][0] ? names[other] :"Guest");
                            pos += snprintf(list + pos, sizeof(list) - pos, "- %s\n", name);
                        }
                        send(fd, list, strlen(list), 0);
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
                        send(other, msg, strlen(msg), 0);
                    }
                }
            }
        }
    }
    close(server);
    return 0;
}