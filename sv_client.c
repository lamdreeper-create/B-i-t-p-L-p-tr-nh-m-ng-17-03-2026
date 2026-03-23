#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    // Kiem tra tham so dong lenh
    if (argc != 3) {
        printf("Su dung: %s <IP Server> <Port>\n", argv[0]);
        return 1;
    }

    // 1. Tao socket
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        perror("Loi tao socket");
        return 1;
    }

    // 2. Thiet lap dia chi server
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(atoi(argv[2]));

    // 3. Ket noi den server
    if (connect(s, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Ket noi that bai");
        return 1;
    }

    // 4. Khai bao cac bien chua thong tin sinh vien
    char mssv[20], ho_ten[100], ngay_sinh[20], diem[10];
    char send_buf[256];

    // Nhap du lieu tu ban phim
    printf("Nhap MSSV: ");
    scanf("%s", mssv);
    getchar(); // Xoa ki tu xuong dong con xot lai trong buffer

    printf("Nhap ho ten: ");
    fgets(ho_ten, sizeof(ho_ten), stdin);
    ho_ten[strlen(ho_ten) - 1] = '\0'; // Xoa ki tu \n o cuoi xau do fgets nhan ca \n

    printf("Nhap ngay sinh (dd/mm/yyyy): ");
    scanf("%s", ngay_sinh);

    printf("Nhap diem trung binh: ");
    scanf("%s", diem);

    // 5. Dong goi du lieu thanh mot chuoi de gui
    // Dung sprintf de format giong nhu dang in ra man hinh nhung luu vao bien send_buf
    sprintf(send_buf, "MSSV: %s, Ho ten: %s, Ngay sinh: %s, Diem: %s", 
            mssv, ho_ten, ngay_sinh, diem);

    // 6. Gui cho server
    int bytes_sent = send(s, send_buf, strlen(send_buf), 0);
    if (bytes_sent > 0) {
        printf("Da gui\n");
    }

    close(s);
    return 0;
}