#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Kiem tra tham so dong lenh
    if (argc != 4) {
        printf("Su dung: %s <Cong> <File cau chao> <File ghi noi dung>\n", argv[0]);
        exit(1);
    }

    // 1. Tao socket TCP
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        perror("Loi tao socket");
        exit(1);
    }

    // 2. Thiet lap dia chi server
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY; // Lang nghe tren moi giao dien
    serv_addr.sin_port = htons(atoi(argv[1]));

    // 3. Bind socket vao cong
    if (bind(s, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Loi bind");
        exit(1);
    }

    // 4. Bat dau lan nghe
    listen(s, 5);
    printf("Server dang cho ket noi tai cong %s...\n", argv[1]);

    while (1) {
        struct sockaddr_in client_addr;
        int len = sizeof(client_addr);
        
        // 5. Chap nhan ket noi tu client
        int c = accept(s, (struct sockaddr *)&client_addr, &len);
        if (c < 0) continue;
        
        printf("Co client moi ket noi\n");

        // 6. Doc file cau chao va gui cho client
        FILE *f_chao = fopen(argv[2], "r");
        if (f_chao != NULL) {
            char chao[256];
            // Doc tung dong trong file va gui
            while (fgets(chao, sizeof(chao), f_chao) != NULL) {
                send(c, chao, strlen(chao), 0);
            }
            fclose(f_chao);
        } else {
            char *msg = "Chao ban den voi server!\n";
            send(c, msg, strlen(msg), 0);
        }

        // 7. Nhan du lieu tu client va ghi vao file ket qua
        FILE *f_ghi = fopen(argv[3], "a"); // dung "a" (append) de ghi tiep vao file
        if (f_ghi != NULL) {
            char buf[1024];
            int n;
            // Nhan den khi client dong ket noi
            while ((n = recv(c, buf, sizeof(buf), 0)) > 0) {
                fwrite(buf, 1, n, f_ghi);
            }
            fclose(f_ghi);
        }

        printf("Da nhan va ghi noi dung tu client vao file %s\n", argv[3]);
        
        // Dong ket noi voi client nay de cho client tiep theo
        close(c);
    }

    close(s);
    return 0;
}