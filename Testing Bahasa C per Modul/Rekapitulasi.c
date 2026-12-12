
#include <stdio.h>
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
void Rekapitulasi(void);

/* Modul Rekapitulasi */
void Rekapitulasi(void) {
    int i;
    int jumlahDiskon = 0;
    int jumlahLunas = 0;
    int jumlahBelumLunas = 0;

    float totalBerat = 0;
    float totalTagihan = 0;
    float totalPendapatan = 0;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada data transaksi!\n");
        return;
    }

    for (i = 0; i < jumlahTransaksi; i++) {
        totalBerat += data[i].berat;
        totalTagihan += data[i].totalBiaya;

        if (data[i].berat > 5) {
            jumlahDiskon++;
        }

        if (data[i].statusPembayaran == 1) {
            jumlahLunas++;
            totalPendapatan += data[i].totalBiaya;
        } else {
            jumlahBelumLunas++;
        }
    }

    printf("\n====================================\n");
    printf("       REKAPITULASI LAUNDRY ARGA\n");
    printf("====================================\n");

    printf("Jumlah Transaksi       : %d\n", jumlahTransaksi);
    printf("Total Berat            : %.2f kg\n", totalBerat);
    printf("Jumlah Transaksi Diskon: %d\n", jumlahDiskon);

    printf("------------------------------------\n");
    printf("Jumlah Transaksi Lunas : %d\n", jumlahLunas);
    printf("Belum Lunas            : %d\n", jumlahBelumLunas);

    printf("------------------------------------\n");
    printf("Total Tagihan          : Rp%.2f\n", totalTagihan);
    printf("Pendapatan Diterima    : Rp%.2f\n", totalPendapatan);

    printf("====================================\n");
}

/* Program Utama untuk Pengujian */
int main(void) {
    jumlahTransaksi = 3;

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

    Rekapitulasi();

    return 0;
}
