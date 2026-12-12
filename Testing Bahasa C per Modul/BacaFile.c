
#include <stdio.h>
#include <string.h>
#include <math.h>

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

/* Modul BacaFile */
void BacaFile(void) {
    FILE *file;
    char baris[256];
    Transaksi t;
    int hasil;

    file = fopen("data_laundry.txt", "r");

    if (file == NULL) {
        printf("File data_laundry.txt belum tersedia!\n");
        return;
    }

    jumlahTransaksi = 0;

    while (fgets(baris, sizeof(baris), file) != NULL) {

        if (jumlahTransaksi >= MAX) {
            printf("Kapasitas transaksi penuh!\n");
            break;
        }

        hasil = sscanf(
            baris,
            "%9[^|]|%99[^|]|%19[^|]|%d|%f|%f|%d|%d",
            t.id,
            t.nama,
            t.telepon,
            &t.layanan,
            &t.berat,
            &t.totalBiaya,
            &t.status,
            &t.statusPembayaran
        );

        /* Validasi Data */
        if (
            hasil == 8 &&
            t.id[0] != '\0' &&
            t.nama[0] != '\0' &&
            t.telepon[0] != '\0' &&
            t.layanan >= 1 &&
            t.layanan <= 3 &&
            isfinite(t.berat) &&
            t.berat > 0 &&
            isfinite(t.totalBiaya) &&
            t.totalBiaya >= 0 &&
            t.status >= 1 &&
            t.status <= 4 &&
            (t.statusPembayaran == 0 ||
             t.statusPembayaran == 1)
        ) {
            data[jumlahTransaksi] = t;
            jumlahTransaksi++;
        } else {
            printf("Format data tidak valid: %s", baris);
        }
    }

    fclose(file);

    printf("Jumlah data berhasil dibaca: %d\n",
           jumlahTransaksi);
}

/* Program Pengujian Mandiri */
int main(void) {
    int i;

    BacaFile();

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada data transaksi!\n");
    } else {

        printf("\n========== DATA TRANSAKSI LAUNDRY ==========\n");

        for (i = 0; i < jumlahTransaksi; i++) {

            printf("\nID Transaksi : %s\n", data[i].id);
            printf("Nama         : %s\n", data[i].nama);
            printf("Telepon      : %s\n", data[i].telepon);
            printf("Layanan      : %d\n", data[i].layanan);
            printf("Berat        : %.2f kg\n", data[i].berat);
            printf("Total Biaya  : Rp%.0f\n", data[i].totalBiaya);
            printf("Status       : %d\n", data[i].status);

            printf("Pembayaran   : %s\n",
                data[i].statusPembayaran == 1
                ? "Lunas" : "Belum Lunas");
        }
    }

    return 0;
}
