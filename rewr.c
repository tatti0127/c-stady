#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>

int main(void){
    int fd = open("test.txt", O_RDONLY);
    if(fd < 0){
        perror("open");
        return 1;
    }

    char buf[16];
    ssize_t n;

    while((n = read(fd,buf,sizeof(buf))) > 0){
        printf("read bytes = %zd\n", n);
        printf("buf = %.*s\n", (int)n, buf);
    }

    if(n < 0){
        perror("read");
    }

    close(fd);
    return 0;
}