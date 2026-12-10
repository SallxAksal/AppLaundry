#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    char nama[50];
    float berat;
    float totalBiaya;
} Transaksi;

Transaksi data[MAX];
int jumlahTransaksi = 0;

void BacaFile() {
    FILE *file;
    char baris[200];

    file = fopen("data_laundry.txt", "r");

    // Jika file tidak ditemukan
    if (file == NULL) {
        file = fopen("data_laundry.txt", "w");

        if (file != NULL) {
            fclose(file);
        } else {
            printf("Gagal membuat file!\n");
        }

        return;
    }

    jumlahTransaksi = 0;

    // Membaca file baris demi baris
    while (fgets(baris, sizeof(baris), file) != NULL) {
        char nama[50];
        float berat, totalBiaya;
        char tambahan;

        // Membaca data berdasarkan pemisah "|"
        if (sscanf(baris, "%49[^|]|%f|%f %c",
                   nama, &berat, &totalBiaya, &tambahan) == 3) {

            if (jumlahTransaksi < MAX) {
                strcpy(data[jumlahTransaksi].nama, nama);
                data[jumlahTransaksi].berat = berat;
                data[jumlahTransaksi].totalBiaya = totalBiaya;

                jumlahTransaksi++;
            }
        }
    }

    fclose(file);
}