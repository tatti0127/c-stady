#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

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

            buf[strcspn(buf, "\n")] = '\0';
            
            send(sock, buf, strlen(buf), 0);
        }

        //受信時
        if(FD_ISSET(sock, &readfds)){
            char buf[1024];
            ssize_t n = recv(sock, buf, sizeof(buf) - 1, 0);

            if(n <= 0){
                printf("recv error\n");
                break;
            }

            buf[n] = '\0';
            printf("[chat]: %s\n", buf);
        }
    }
    close(sock);
    return 0;
}