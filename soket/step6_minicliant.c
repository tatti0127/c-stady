#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(void){
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (struct sockaddr *)&addr, sizeof(addr));

    char buf[] = "Hello, this is a long message that will be sent in parts.";
    size_t len = strlen(buf);
    size_t total = 0;

    while(total < len){
        ssize_t n = send(sock, buf + total, len - total, 0);
        if(n <= 0) break;
        total += n;
    }

    close(sock);
    return 0;
}