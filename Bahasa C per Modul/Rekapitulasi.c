#include <stdio.h>

#define MAX 100

struct Transaksi {
    float berat;
    float totalBiaya;
};

struct Transaksi data[MAX];
int jumlahTransaksi;

void Rekapitulasi() {
    int jumlahDiskon = 0;
    float totalBerat = 0;
    float totalPendapatan = 0;

    for (int i = 0; i < jumlahTransaksi; i++) {

        totalBerat = totalBerat + data[i].berat;

        totalPendapatan = totalPendapatan +
                          data[i].totalBiaya;

        if (data[i].berat > 5) {
            jumlahDiskon = jumlahDiskon + 1;
        }
    }

    printf("\n=== REKAPITULASI LAUNDRY ===\n");

    printf("Jumlah Transaksi  : %d\n", jumlahTransaksi);
    printf("Total Berat       : %.2f kg\n", totalBerat);
    printf("Jumlah Diskon     : %d\n", jumlahDiskon);
    printf("Total Pendapatan  : Rp%.2f\n", totalPendapatan);
}

int main() {
    jumlahTransaksi = 2;

    data[0].berat = 6;
    data[0].totalBiaya = 27000;

    data[1].berat = 4;
    data[1].totalBiaya = 20000;

    Rekapitulasi();

    return 0;
}