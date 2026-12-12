
#include <stdio.h>

// Fungsi untuk menentukan nama layanan
const char* ServiceName(int service) {
    const char *NamaLayanan;

    switch (service) {
        case 1:
            NamaLayanan = "Cuci Kering";
            break;

        case 2:
            NamaLayanan = "Cuci Setrika";
            break;

        case 3:
            NamaLayanan = "Express";
            break;

        default:
            NamaLayanan = "Tidak diketahui";
            break;
    }

    return NamaLayanan;
}

// Program pengujian
int main() {
    int service;

    printf("Masukkan kode layanan (1-3): ");

    if (scanf("%d", &service) != 1) {
        printf("Input harus berupa angka!\n");
        return 1;
    }

    printf("Nama Layanan: %s\n", ServiceName(service));

    return 0;
}
