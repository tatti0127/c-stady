#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <sys/stat.h>

void send_chunk(int sock, const unsigned char *data, uint32_t len){
    uint16_t type = htons(2);
    uint32_t nlen = htonl(len);

    send(sock, &type, sizeof(type), 0);
    send(sock, &nlen, sizeof(nlen), 0);
    send(sock, data, len, 0);
}

void send_file(int sock, const char *filename){
    FILE *fp = fopen(filename, "rb");
    if(!fp){
        printf("Cannot open file: %s\n", filename);
        return;
    }

    struct stat st;
    if(stat(filename, &st) != 0){
        perror("stat");
        fclose(fp);
        return;
    }

    struct timeval start, now;
    gettimeofday(&start, NULL);
    size_t total_size = st.st_size;
    size_t sent_size =  0;

    unsigned char buf[4096];
    size_t r;

    while((r = fread(buf, 1, sizeof(buf), fp)) > 0){
        send_chunk(sock, buf, (uint32_t)r);
        sent_size += r;

        gettimeofday(&now, NULL);

        double elapsed = (now.tv_sec - start.tv_sec) + (now.tv_usec - start.tv_usec)/ 1000000.0;
        double speed_kb = (sent_size / elapsed) / 1024.0;

        size_t remaining = total_size - sent_size;
        double eta_sec = remaining / speed_kb;

        int percent = (int)((sent_size * 100)/ total_size);
        print_progress_bar(percent, speed_kb, eta_sec);
    }

    print_progress_bar(100, speed_kb, eta_sec);
    printf("\n");
    fclose(fp);

    uint16_t type = htons(3);
    uint32_t zero = 0;

    send(sock, &type, sizeof(type), 0);
    send(sock, &zero, sizeof(zero), 0);

    printf("Binary file %s sent.\n", filename);
}

void print_recv_progress(int percent, double speed_kb, double eta_sec){
    int bar_width = 50;
    int filled = (percent * bar_width) / 100;

    const char *color;
    if(percent < 50){
        color = "\033[32m]";
    }else if(percent < 80){
        color = "\033[33m]";
    }else{
        color = "\033[31m]";
    }

    printf("%s[", color);
    for(int i = 0; i < filled; i++) printf("■");
    for(int i = filled; i < bar_width; i++) printf("□");
    printf("] %d%% %.lf KB/s ETA: %.lf sec\033[0m\r", percent, speed_kb, eta_sec);

    fflush(stdout);
}

void print_progress_bar(int percent, double speed_kb, double eta_sec){
    int bar_width = 50;
    int filled = (percent * bar_width) / 100;

    const char *color;
    if(percent < 50){
        color = "\033[32m]";
    }else if(percent < 80){
        color = "\033[33m]";
    }else{
        color = "\033[31m]";
    }

    printf("%s[", color);
    for(int i = 0; i < filled; i++) printf("■");
    for(int i = filled; i < bar_width; i++) printf("□");
    printf("] %d%% %.lf KB/s ETA: %.lf sec\033[0m\r", percent, speed_kb, eta_sec);

    fflush(stdout);
}

void send_file_start(int sock, const char *filename){
    struct stat st;
    if(stat(filename, &st) < 0){
        perror("stat");
        return -1;
    }

    uint32_t total_size = st.st_size;

    uint32_t filename_len = strlen(filename);
    uint32_t data_len = filename_len + sizeof(uint32_t);

    unsigned char *data = malloc(data_len);
    if(!data) return -1;

    memcpy(data, filename, filename_len);
    uint32_t fsize_net = htonl(total_size);
    memcpy(data + filename_len, &fsize_net, sizeof(uint32_t));

    uint16_t type = htons(1);
    uint32_t len_net = htonl(data_len);

    send(sock, &type, sizeof(type), 0);
    send(sock, &len_net, sizeof(len_net), 0);
    send(sock, data, data_len, 0);

    free(data);

    return 0;
}

int recv_file_ok(int sock){
    uint16_t type;
    uint32_t len;

    if(recv(sock, &type, sizeof(type), 0) <= 0) return 0;
    type = ntohs(type);

    if(recv(sock, &len, sizeof(len), 0) <= 0) return 0;
    len = ntohl(len);

    if(type == 100){
        return 1;
    }
    return 0;
}

int recv_binary(int sock, uint16_t *type, unsigned char **data, uint32_t *len){
    //type受信
    if(recv(sock, type, sizeof(uint16_t), 0)<= 0) return 0;
    *type = ntohs(*type);
    //len受信
    if(recv(sock, len, sizeof(uint32_t), 0)<= 0) return 0;
    *len = ntohl(*len);
    //data受信
    if(*len > 0){
        *data = malloc(*len);
        size_t got = 0;

        while(got < *len){
            ssize_t n = recv(sock, *data + got, *len - got, 0);
            if(n <= 0){
                free(*data);
                return 0;
            }
            got += n;
        }
    }else{
        *data = NULL;
    }
    return 1;
}

void send_file_full(int sock, const char *filename){
    send_file_start(sock, filename);

    if(!recv_file_ok(sock)){
        printf("Server refuused file.\n");
        return;
    }

    send_file(sock, filename);
    uint16_t type;
    uint32_t len;
    unsigned char *data;

    if(!recv_binary(sock, &type, &data, &len)){
        printf("Error: failed to receive FILE_RECEIVED.\n");
        return;
    }
    if(type == 102){
        printf("Server: FILE_RECEIVED\n");
    }

    if(data) free(data);
}

void send_chat(int sock, const char *msg){
    uint16_t type = htons(10);
    uint32_t len = htonl(strlen(msg));

    send(sock, &type, sizeof(type), 0);
    send(sock, &len, sizeof(len), 0);
    send(sock, msg, strlen(msg), 0);
}

void send_name(int sock, const char *msg){
    uint16_t type = htons(11);
    uint32_t len = htonl(strlen(msg));

    send(sock, &type, sizeof(type), 0);
    send(sock, &len, sizeof(len), 0);
    send(sock, msg, strlen(msg), 0);
}

void send_who(int sock){
    uint16_t type = htons(12);
    uint32_t len = htonl(0);

    send(sock, &type, sizeof(type), 0);
    send(sock, &len, sizeof(len), 0);
}

void send_quit(int sock){
    uint16_t type = htons(13);
    uint32_t len = htonl(0);

    send(sock, &type, sizeof(type), 0);
    send(sock, &len, sizeof(len), 0);
}

void make_unique_filename(char *filename){
    struct stat st;
    // 動作仕様(p1 ファイル名衝突チェック)手順2
    if(stat(filename, &st) != 0){
        return;
    }
    // 動作仕様(p1 ファイル名衝突チェック)手順3
    char base[256];
    char ext[64];
    //拡張子分離
    char *dot = strrchr(filename, '.');//最後の.の位置のアドレスを返す。
    if(dot){
        strncpy(base, filename, dot - filename);
        base[dot - filename] = '\0';
        strcpy(ext, dot);
    }else{
        strcpy(base, filename);
        ext[0] = '\0';
    }
    int num = 1;
    while(1){
        char newname[256];
        snprintf(newname, sizeof(newname), "%s(%d)%s", base, num, ext);

        if(stat(newname, &st) != 0){
            strcpy(filename, newname);
            return;
        }
        num++;
    }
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


    FILE *recv_fp = NULL;
    uint32_t recv_total_size = 0;
    uint32_t recv_sent = 0;
    struct timeval recv_start;
    char recv_filename[256];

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

                
                send_file_full(sock, filename);
                continue;
            }
            if(strcmp(buf, "/name")== 0 || strcmp(buf, "/name\n") == 0){
                char *newname = buf + 4;
                newname[strcspn(newname, "\n")] = '\0';
                send_name(sock, newname);
                continue;
            }
            if(strcmp(buf, "/who")== 0 || strcmp(buf, "/who\n") == 0){
                send_who(sock);
                continue;                
            }
            if(strcmp(buf, "/quit")== 0 || strcmp(buf, "/quit\n") == 0){
                send_quit(sock);
                printf("Bye!\n");
                break;
            }
            
            send_chat(sock, buf);
        }

        //受信時
        if(FD_ISSET(sock, &readfds)){
            uint16_t type;
            uint32_t len;
            unsigned char *data;

            if(!recv_binary(sock, &type, &data, &len)){
                printf("disconnect\n");
                break;
            }



            if(type == 1){
                int filename_len = len - sizeof(uint32_t);

                char *filename = malloc(filename_len + 1);
                memcpy(filename, data, filename_len);
                filename[filename_len] = '\0';

                uint32_t fsize_net;
                memcpy(&fsize_net, data + filename_len, sizeof(uint32_t));
                uint32_t total_size = ntohl(fsize_net);
                recv_total_size = total_size;
                recv_sent = 0;

                strcpy(recv_filename, filename);
                make_unique_filename(recv_filename);

                recv_fp = fopen(recv_filename, "wb");
                if(!recv_fp){
                    perror("fopen");
                    free(filename);
                    continue;
                    } else {
                    printf("Receiving file: %s\n", recv_filename);
                    gettimeofday(&recv_start, NULL);
                    free(filename);
                    continue;
                }
            }else if(type == 2){
                if(recv_fp){
                    fwrite(data, 1, len, recv_fp);
                    recv_sent += len;

                    struct timeval now;
                    gettimeofday(&now, NULL);

                    double elapsed = (now.tv_sec - recv_start.tv_sec) + (now.tv_usec - recv_start.tv_usec) / 1000000.0;

                    double speed_bps = recv_sent / elapsed;
                    double speed_kb = speed_bps / 1024.0;

                    uint32_t remaining = recv_total_size - recv_sent;
                    double eta_sec = remaining / speed_bps;

                    int percent = (recv_sent * 100) / recv_total_size;
                    
                    print_recv_progress(percent, speed_kb, eta_sec);
                }
            }else if(type == 3){
                if(recv_fp){
                    fclose(recv_fp);
                    recv_fp = NULL;
                    print_recv_progress(100, 0, 0);
                    printf("File received: %s\n", recv_filename);

                }
            }else if(type == 10){
                printf("[chat]: %.*s\n", len, data);
            }else if(type == 102){
                printf("[server]: FILE_RECEIVED\n");
            }else if(type == 100){
                printf("[server] FILE_OK\n");
            }else if(type == 11){//name
                printf("[server]: name changed\n");
            }else if(type == 12){//who
                printf("[who]:\n%.*s", len, data);
            }else if(type == 13){//quit
                printf("[server]: quit acknowledged\n");
            }

            if(data) free(data);
        }
    }
    close(sock);
    return 0;
}