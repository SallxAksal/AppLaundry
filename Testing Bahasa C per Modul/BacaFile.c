
#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char id[10];
    char nama[50];
    char noHP[20];
    int jenis;
    float berat;
    float total;
} Laundry;

Laundry transaksi[MAX];
int jumlahTransaksi = 0;

void BacaFile() {
    FILE *file = fopen("data_laundry.txt", "r");

    // Jika file tidak ditemukan
    if (file == NULL) {
        printf("File data_laundry.txt tidak ditemukan!\n");
        return;
    }

    jumlahTransaksi = 0;
    char baris[256];

    // Membaca data setiap baris
    while (fgets(baris, sizeof(baris), file) != NULL) {
        Laundry t;

        int hasil = sscanf(
            baris,
            "%9[^|]|%49[^|]|%19[^|]|%d|%f|%f",
            t.id,
            t.nama,
            t.noHP,
            &t.jenis,
            &t.berat,
            &t.total
        );

        // Memastikan 6 kolom berhasil dibaca
        if (hasil == 6) {
            if (jumlahTransaksi < MAX) {
                transaksi[jumlahTransaksi] = t;
                jumlahTransaksi++;
            } else {
                printf("Kapasitas transaksi penuh!\n");
                break;
            }
        } else {
            printf("Format data tidak valid: %s", baris);
        }
    }

    fclose(file);

    printf("Jumlah data berhasil dibaca: %d\n", jumlahTransaksi);
}

int main() {
    BacaFile();

    if (jumlahTransaksi == 0) {
        printf("Belum ada data transaksi!\n");
    } else {
        printf("\n=== DATA TRANSAKSI LAUNDRY ===\n");

        for (int i = 0; i < jumlahTransaksi; i++) {
            printf("%s | %s | %s | %d | %.2f | %.2f\n",
                transaksi[i].id,
                transaksi[i].nama,
                transaksi[i].noHP,
                transaksi[i].jenis,
                transaksi[i].berat,
                transaksi[i].total
            );
        }
    }

    return 0;
}
