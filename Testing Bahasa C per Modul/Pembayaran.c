
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX 1000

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

Transaksi data[MAX];
int jumlahTransaksi = 0;

// Fungsi membaca input
int BacaInput(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        return 0;
    }

    teks[strcspn(teks, "\n")] = '\0';
    return 1;
}

// Fungsi nama status pengerjaan
const char *NamaStatus(int status) {
    switch (status) {
        case 1: return "Menunggu";
        case 2: return "Sedang Dicuci";
        case 3: return "Siap Diambil";
        case 4: return "Sudah Diambil";
        default: return "Tidak diketahui";
    }
}

// Fungsi pembayaran
void Pembayaran(void) {
    int i;
    int ditemukan = 0;
    char idCari[20];
    char input[50];
    char *akhir;
    float uangBayar;
    float kembalian;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada data transaksi!\n");
        return;
    }

    printf("\n===== PEMBAYARAN LAUNDRY =====\n");
    printf("Masukkan ID Transaksi: ");

    if (!BacaInput(idCari, sizeof(idCari))) {
        return;
    }

    for (i = 0; i < jumlahTransaksi; i++) {
        if (strcmp(data[i].id, idCari) == 0) {
            ditemukan = 1;

            printf("\n===== DETAIL PEMBAYARAN =====\n");
            printf("ID Transaksi      : %s\n", data[i].id);
            printf("Nama              : %s\n", data[i].nama);
            printf("Total Biaya       : Rp%.2f\n", data[i].totalBiaya);
            printf("Status Pengerjaan : %s\n",
                   NamaStatus(data[i].status));

            if (data[i].statusPembayaran == 1) {
                printf("Status Pembayaran : Lunas\n");
                printf("Transaksi ini sudah dibayar.\n");
                return;
            }

            printf("Status Pembayaran : Belum Lunas\n");
            printf("\nMasukkan uang pembayaran: Rp");

            if (!BacaInput(input, sizeof(input))) {
                return;
            }

            uangBayar = strtof(input, &akhir);

            while (isspace((unsigned char)*akhir)) {
                akhir++;
            }

            if (akhir == input || *akhir != '\0' ||
                !isfinite(uangBayar) || uangBayar <= 0) {
                printf("Jumlah pembayaran tidak valid!\n");
                return;
            }

            if (uangBayar < data[i].totalBiaya) {
                printf("\nUang pembayaran kurang!\n");
                printf("Kekurangan: Rp%.2f\n",
                       data[i].totalBiaya - uangBayar);
                return;
            }

            kembalian = uangBayar - data[i].totalBiaya;

            // Mengubah status pembayaran menjadi lunas
            data[i].statusPembayaran = 1;

            printf("\n===== PEMBAYARAN BERHASIL =====\n");
            printf("Total Biaya : Rp%.2f\n", data[i].totalBiaya);
            printf("Uang Bayar  : Rp%.2f\n", uangBayar);
            printf("Kembalian   : Rp%.2f\n", kembalian);
            printf("Status      : LUNAS\n");

            break;
        }
    }

    if (!ditemukan) {
        printf("\nTransaksi tidak ditemukan!\n");
    }
}

// Program utama untuk pengujian mandiri
int main(void) {
    jumlahTransaksi = 3;

    strcpy(data[0].id, "L001");
    strcpy(data[0].nama, "Abyan Muhammad Dhiya");
    strcpy(data[0].telepon, "087723313665");
    data[0].layanan = 1;
    data[0].berat = 3.50;
    data[0].totalBiaya = 17500;
    data[0].status = 1;
    data[0].statusPembayaran = 0;

    strcpy(data[1].id, "L002");
    strcpy(data[1].nama, "Akzal Triansyah Damusti");
    strcpy(data[1].telepon, "081223575977");
    data[1].layanan = 2;
    data[1].berat = 4.00;
    data[1].totalBiaya = 28000;
    data[1].status = 2;
    data[1].statusPembayaran = 1;

    strcpy(data[2].id, "L003");
    strcpy(data[2].nama, "Arga Aditia Ramdani");
    strcpy(data[2].telepon, "081210910505");
    data[2].layanan = 3;
    data[2].berat = 5.10;
    data[2].totalBiaya = 45900;
    data[2].status = 3;
    data[2].statusPembayaran = 0;

    Pembayaran();

    return 0;
}
