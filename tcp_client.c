#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Kiem tra tham so dau vao
    if (argc != 3) {
        printf("Sai tham so. Dung: %s <IP> <Port>\n", argv[0]);
        exit(1);
    }

    // Tao socket
    int s = socket(AF_INET, SOCK_STREAM, 0);
    
    // Thiet lap dia chi server
    struct sockaddr_in serv;
    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = inet_addr(argv[1]);
    serv.sin_port = htons(atoi(argv[2]));

    // Ket noi
    if (connect(s, (struct sockaddr *)&serv, sizeof(serv)) < 0) {
        printf("Khong ket noi duoc\n");
        return 1;
    }

    char buf[256];
    while (1) {
        printf("Nhap chuoi: ");
        fgets(buf, sizeof(buf), stdin);
        
        // Gui cho server
        send(s, buf, strlen(buf), 0);
        
        // Neu muon thoat thi dung Ctrl+C hoac them lenh break o day
    }

    close(s);
    return 0;
}