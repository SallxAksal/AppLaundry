
#include <stdio.h>
#include <string.h>

#define MAX 3

// Deklarasi Struktur Data
struct Transaksi {
    char id[10];
    char nama[50];
    int status;
};

// Deklarasi Variabel Global
struct Transaksi data[MAX] = {
    {"TR001", "Akzal", 1},
    {"TR002", "Abyan", 2},
    {"TR003", "Arga", 3}
};

int jumlahTransaksi = 3;

// Deklarasi Fungsi
void UbahStatus();

// Fungsi Utama
int main() {
    UbahStatus();
    return 0;
}

// Fungsi Ubah Status
void UbahStatus() {
    int i, pilihan;
    int ditemukan = 0;
    char idCari[10];

    if (jumlahTransaksi == 0) {
        printf("Belum ada transaksi!\n");
        return;
    }

    printf("\nMasukkan ID Transaksi: ");
    scanf("%9s", idCari);

    for (i = 0; i < jumlahTransaksi; i++) {

        if (strcmp(data[i].id, idCari) == 0) {

            ditemukan = 1;

            printf("\nData Transaksi Ditemukan!\n");
            printf("ID Transaksi : %s\n", data[i].id);
            printf("Nama         : %s\n", data[i].nama);

            printf("\nStatus Saat Ini: ");

            switch (data[i].status) {
                case 1: printf("Menunggu\n"); break;
                case 2: printf("Sedang Dicuci\n"); break;
                case 3: printf("Siap Diambil\n"); break;
                case 4: printf("Sudah Diambil\n"); break;
                default: printf("Status tidak diketahui\n"); break;
            }

            printf("\n=== PILIH STATUS BARU ===\n");
            printf("1. Menunggu\n");
            printf("2. Sedang Dicuci\n");
            printf("3. Siap Diambil\n");
            printf("4. Sudah Diambil\n");

            do {
                printf("Pilih status: ");

                if (scanf("%d", &pilihan) != 1) {
                    pilihan = 0;
                    while (getchar() != '\n');
                }

                if (pilihan < 1 || pilihan > 4) {
                    printf("Pilihan tidak valid!\n");
                }

            } while (pilihan < 1 || pilihan > 4);

            data[i].status = pilihan;

            printf("\nStatus berhasil diperbarui!\n");

            break;
        }
    }

    if (ditemukan == 0) {
        printf("\nTransaksi tidak ditemukan!\n");
    }
}
