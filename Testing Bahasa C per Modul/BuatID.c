
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

typedef struct {
    char id[8];
} Transaksi;

/* Variabel global */
Transaksi data[MAX];
int jumlahTransaksi = 0;

/* Modul BuatID */
void BuatID(char id[]) {
    int terbesar = 0;
    int nomor;
    int i;

    for (i = 0; i < jumlahTransaksi; i++) {
        if (data[i].id[0] == 'L') {
            nomor = atoi(data[i].id + 1);

            if (nomor > terbesar) {
                terbesar = nomor;
            }
        }
    }

    if (terbesar >= 999) {
        strcpy(id, "PENUH");
        return;
    }

    sprintf(id, "L%03d", terbesar + 1);
}

/* Program pengujian mandiri */
int main() {
    char idBaru[8];

    /* Contoh data transaksi sebelumnya */
    strcpy(data[0].id, "L001");
    strcpy(data[1].id, "L002");
    strcpy(data[2].id, "L003");

    jumlahTransaksi = 3;

    BuatID(idBaru);

    printf("ID Transaksi Berikutnya: %s\n", idBaru);

    return 0;
}
