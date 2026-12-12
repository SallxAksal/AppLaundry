#include <stdio.h>

int ServiceRate(int service) {
    int rate;

    switch (service) {
        case 1:
            rate = 5000;
            break;

        case 2:
            rate = 7000;
            break;

        case 3:
            rate = 10000;
            break;

        default:
            rate = 0;
            break;
    }

    return rate;
}

int main() {
    int service;

    printf("Masukkan jenis layanan (1-3): ");
    scanf("%d", &service);

    if (ServiceRate(service) == 0) {
        printf("Pilihan layanan tidak valid!\n");
    } else {
        printf("Tarif layanan: Rp%d\n", ServiceRate(service));
    }

    return 0;
}