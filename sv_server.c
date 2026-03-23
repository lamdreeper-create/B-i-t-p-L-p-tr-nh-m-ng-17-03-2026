#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char *argv[]) {
    // 1. Kiem tra tham so dong lenh
    if (argc != 3) {
        printf("Su dung: %s <Cong> <File log>\n", argv[0]);
        return 1;
    }

    // 2. Tao socket TCP
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        perror("Loi tao socket");
        return 1;
    }

    // 3. Thiet lap dia chi server
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(argv[1]));

    // 4. Bind va Listen
    if (bind(s, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Loi bind");
        return 1;
    }
    listen(s, 5);
    printf("Server dang cho ket noi o cong %s...\n", argv[1]);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);
        
        // 5. Chap nhan ket noi
        int c = accept(s, (struct sockaddr *)&client_addr, &len);
        if (c < 0) continue;

        // Lay dia chi IP cua client
        char *client_ip = inet_ntoa(client_addr.sin_addr);

        // 6. Nhan du lieu tu client
        char buf[256];
        int n = recv(c, buf, sizeof(buf) - 1, 0);
        if (n > 0) {
            buf[n] = '\0'; // Ket thuc xau

            // 7. Lay thoi gian he thong
            time_t t = time(NULL);
            struct tm *tm_info = localtime(&t);
            char time_str[26];
            strftime(time_str, 26, "%Y-%m-%d %H:%M:%S", tm_info);

            // 8. In ra man hinh va ghi vao file log
            printf("%s %s %s\n", client_ip, time_str, buf);

            FILE *f = fopen(argv[2], "a"); // Mo file de ghi tiep (append)
            if (f != NULL) {
                fprintf(f, "%s %s %s\n", client_ip, time_str, buf);
                fclose(f);
            }
        }

        close(c);
    }

    close(s);
    return 0;
}