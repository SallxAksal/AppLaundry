
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    int choice;
    char input[20];
    char *remainder;

    do {
        printf("\n========================================\n");
        printf("       LAUNDRY ARGA MANAGEMENT\n");
        printf("========================================\n");
        printf("1. Input Transaksi\n");
        printf("2. Tampil Data Laundry\n");
        printf("3. Cari Transaksi\n");
        printf("4. Edit Transaksi\n");
        printf("5. Hapus Transaksi\n");
        printf("6. Ubah Status Pengerjaan\n");
        printf("7. Pembayaran\n");
        printf("8. Cetak Struk\n");
        printf("9. Rekapitulasi Pendapatan\n");
        printf("\n");
        printf("0. Keluar Program\n");
        printf("========================================\n");

        do {
            printf("Pilih Menu: ");

            if (fgets(input, sizeof(input), stdin) == NULL) {
                return 0;
            }

            choice = (int)strtol(input, &remainder, 10);

            while (isspace((unsigned char)*remainder)) {
                remainder++;
            }

            if (remainder == input ||
                *remainder != '\0' ||
                choice < 0 || choice > 9) {

                choice = -1;
                printf("Menu tidak tersedia!\n");
            }

        } while (choice < 0);

        switch (choice) {
            case 1:
                printf("Menu Input Transaksi dipilih.\n");
                break;

            case 2:
                printf("Menu Tampil Data Laundry dipilih.\n");
                break;

            case 3:
                printf("Menu Cari Transaksi dipilih.\n");
                break;

            case 4:
                printf("Menu Edit Transaksi dipilih.\n");
                break;

            case 5:
                printf("Menu Hapus Transaksi dipilih.\n");
                break;

            case 6:
                printf("Menu Ubah Status Pengerjaan dipilih.\n");
                break;

            case 7:
                printf("Menu Pembayaran dipilih.\n");
                break;

            case 8:
                printf("Menu Cetak Struk dipilih.\n");
                break;

            case 9:
                printf("Menu Rekapitulasi Pendapatan dipilih.\n");
                break;

            case 0:
                printf("Data tersimpan. Program selesai.\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
