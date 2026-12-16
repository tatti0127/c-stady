#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

int main(void){
    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {0};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server,5);

    printf("Server started. Waiting for clients...\n");

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(server, &readfds);

    int max_fd = server;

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
                ssize_t n = recv(fd, buf, sizeof(buf) - 1, 0);
                if(n <= 0){
                    printf("Client disconnected: fd=%d\n", fd);
                    close(fd);
                    FD_CLR(fd, &readfds);
                }else{
                    buf[n] = '\0';
                    printf("Received from fd=%d: %s\n", fd, buf);

                    for(int other = 0; other <= max_fd; other++){
                        if (other == server) continue; // serverは除外
                        if (other == fd) continue;     // 送信者は除外
                        if (!FD_ISSET(other, &readfds)) continue; // 接続中のクライアントのみ       
                        send(other, buf, n, 0);
                        
                    }
                }
            }
        }
    }
    close(server);
    return 0;
}