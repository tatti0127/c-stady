#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(void){
    int sock = socket(AF_INET, SOCK_STREAM, 0);//受け口作成

    struct sockaddr_in addr = {0};//接続先の箱作成
    addr.sin_family =  AF_INET;//通信方法指定(IPv4)
    addr.sin_port = htons(12345);//ポート指定
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (struct sockaddr *)&addr, sizeof(addr));//サーバー接続

    char buf[] = "Hello, this is a complete message using length-prefix protocol!";//送信メッセージ指定
    uint32_t len = strlen(buf);//メッセージ長
    uint32_t nlen = htonl(len);//CPUバイト長→ネットワークバイト長（PCのものをネットワークを通して送るため）

    //メッセージ長の送信
    send(sock, &nlen, sizeof(nlen), 0);

    //本メッセージを送信
    size_t total = 0;//送信済みバイト
    while(total < len){
        ssize_t n = send(sock, buf + total, len - total, 0);//n=にするのはtotalに足さないといけないから？
        if(n <= 0) break;
        total += n;
    }
    //終了処理
    close(sock);
    return 0;
}