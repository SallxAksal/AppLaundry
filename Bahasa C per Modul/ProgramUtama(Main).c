
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int choice;
    char input[20];
    char *remainder;

    do {
        printf("\n================================\n");
        printf("     LAUNDRY ARGA MANAGEMENT SYSTEM\n");
        printf("================================\n");
        printf("1. Input Transaksi\n");
        printf("2. Cetak Data Laundry\n");
        printf("0. Keluar Program\n");
        printf("================================\n");

        do {
            printf("Pilih menu: ");

            if (fgets(input, sizeof(input), stdin) == NULL) {
                return 0;
            }

            choice = (int)strtol(input, &remainder, 10);

            while (*remainder == ' ' || *remainder == '\t') {
                remainder++;
            }

            if (remainder == input ||
                (*remainder != '\n' && *remainder != '\0') ||
                choice < 0) {

                choice = -1;
                printf("Menu tidak tersedia!\n");
            }

        } while (choice < 0);

        if (choice == 1) {
            printf("Menu Input Transaksi dipilih.\n");
        }
        else if (choice == 2) {
            printf("Menu Cetak Data Laundry dipilih.\n");
        }
        else if (choice == 0) {
            printf("Data tersimpan. Program selesai.\n");
        }

    } while (choice != 0);

    return 0;
}
