#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(void){
    int server = socket(AF_INET, SOCK_STREAM, 0);
    
    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (struct sockaddr *)&addr, sizeof(addr));
    listen(server, 5);

    int client = accept(server, NULL, NULL);

    char buf[16];
    ssize_t n;

    while((n = recv(client, buf, sizeof(buf), 0)) > 0){
        printf("recv bytes = %zd\n", n);
        printf("buf = %.*s\n", (int)n, buf);
    }
    close(client);
    close(server);
    return 0;
}