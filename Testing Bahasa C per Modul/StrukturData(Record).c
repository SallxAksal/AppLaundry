
#include <stdio.h>

#define MAX 1000

/* Struktur Data Transaksi */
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

/* Program Utama untuk Pengujian */
int main(void) {

    printf("===== STRUKTUR DATA LAUNDRY =====\n");
    printf("Kapasitas Transaksi : %d\n", MAX);
    printf("Jumlah Transaksi    : %d\n", jumlahTransaksi);

    printf("\nStruktur data berhasil dibuat!\n");

    return 0;
}
