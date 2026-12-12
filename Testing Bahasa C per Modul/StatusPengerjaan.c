
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

/* Struktur Data */
typedef struct {
    char id[10];
    char nama[100];
    char telepon[20];
    int layanan;
    float berat;
    float totalBiaya;
    int status;
    int statusPembayaran;
} Transaksi;

/* Variabel Global */
Transaksi data[MAX];
int jumlahTransaksi = 0;

/* Prototype Modul */
int ReadInput(char text[], int size);
const char *NamaStatus(int status);
const char *NamaPembayaran(int status);
void UbahStatus(void);

/* Modul ReadInput */
int ReadInput(char text[], int size) {
    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }

    text[strcspn(text, "\n")] = '\0';
    return 1;
}

/* Modul NamaStatus */
const char *NamaStatus(int status) {
    switch (status) {
        case 1: return "Menunggu";
        case 2: return "Sedang Dicuci";
        case 3: return "Siap Diambil";
        case 4: return "Sudah Diambil";
        default: return "Tidak Diketahui";
    }
}

/* Modul NamaPembayaran */
const char *NamaPembayaran(int status) {
    return status == 1 ? "Lunas" : "Belum Lunas";
}

/* Modul UbahStatus */
void UbahStatus(void) {
    int i;
    int pilihan;
    int ditemukan = 0;
    char idCari[20];
    char input[100];
    char *akhir;
    long nilai;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada transaksi!\n");
        return;
    }

    printf("\n===== UBAH STATUS PENGERJAAN =====\n");
    printf("Masukkan ID Transaksi: ");

    if (!ReadInput(idCari, sizeof(idCari))) {
        return;
    }

    for (i = 0; i < jumlahTransaksi; i++) {

        if (strcmp(data[i].id, idCari) == 0) {

            ditemukan = 1;

            printf("\nData Transaksi Ditemukan!\n");
            printf("ID Transaksi      : %s\n", data[i].id);
            printf("Nama              : %s\n", data[i].nama);
            printf("Status Saat Ini   : %s\n",
                   NamaStatus(data[i].status));
            printf("Status Pembayaran : %s\n",
                   NamaPembayaran(data[i].statusPembayaran));

            printf("\n===== PILIH STATUS BARU =====\n");
            printf("1. Menunggu\n");
            printf("2. Sedang Dicuci\n");
            printf("3. Siap Diambil\n");
            printf("4. Sudah Diambil\n");

            while (1) {
                printf("Pilih status: ");

                if (!ReadInput(input, sizeof(input))) {
                    return;
                }

                nilai = strtol(input, &akhir, 10);

                while (*akhir == ' ' || *akhir == '\t') {
                    akhir++;
                }

                if (akhir == input || *akhir != '\0' ||
                    nilai < 1 || nilai > 4) {
                    printf("Pilihan tidak valid! Masukkan angka 1-4.\n");
                } else {
                    break;
                }
            }

            pilihan = (int)nilai;

            data[i].status = pilihan;

            printf("\nStatus berhasil diperbarui!\n");
            printf("Status Baru : %s\n",
                   NamaStatus(data[i].status));

            break;
        }
    }

    if (!ditemukan) {
        printf("\nTransaksi tidak ditemukan!\n");
    }
}

/* Program utama untuk pengujian mandiri */
int main(void) {

    strcpy(data[0].id, "L001");
    strcpy(data[0].nama, "Abyan Muhammad Dhiya");
    strcpy(data[0].telepon, "087723313665");
    data[0].layanan = 1;
    data[0].berat = 3.50;
    data[0].totalBiaya = 17500.00;
    data[0].status = 1;
    data[0].statusPembayaran = 0;

    strcpy(data[1].id, "L002");
    strcpy(data[1].nama, "Akzal Triansyah Damusti");
    strcpy(data[1].telepon, "081223575977");
    data[1].layanan = 2;
    data[1].berat = 4.00;
    data[1].totalBiaya = 28000.00;
    data[1].status = 2;
    data[1].statusPembayaran = 1;

    strcpy(data[2].id, "L003");
    strcpy(data[2].nama, "Arga Aditia Ramdani");
    strcpy(data[2].telepon, "081210910505");
    data[2].layanan = 3;
    data[2].berat = 5.10;
    data[2].totalBiaya = 45900.00;
    data[2].status = 3;
    data[2].statusPembayaran = 0;

    jumlahTransaksi = 3;

    UbahStatus();

    return 0;
}
