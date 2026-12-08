
#include <stdio.h>

#define MAX 1000

// Struktur data transaksi
struct Transaksi {
    char id[10];
    char nama[50];
    char telepon[20];
    int layanan;
    float berat;
    float totalBiaya;
};

// Variabel global
struct Transaksi data[MAX];
int jumlahTransaksi = 0;

int main() {
    printf("STRUKTUR DATA LAUNDRY\n");
    printf("Kapasitas transaksi: %d\n", MAX);
    printf("Jumlah transaksi: %d\n", jumlahTransaksi);

    return 0;
}
