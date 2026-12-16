#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

int main(void){
    int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(fd < 0){
        perror("open");
        return 1;
    }

    char buf[] = "Hello, this is a long text that we want to write completely.";
    size_t total = 0;
    size_t len = strlen(buf);

    while(total < len){
        ssize_t n = write(fd, buf + total, len - total);
        if(n < 0){
            perror("write");
            break;
        }
        total += n;
    }
    close(fd);
    return 0;
}