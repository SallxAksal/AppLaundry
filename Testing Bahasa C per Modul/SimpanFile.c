
#include <stdio.h>

#define MAX 1000

struct Transaksi {
    char id[10];
    char nama[100];
    char telepon[20];
    int layanan;
    float berat;
    float totalBiaya;
    int status;
    int statusPembayaran;
};

// Data dummy untuk pengujian
struct Transaksi data[MAX] = {
    {"L001", "Abyan Muhammad Dhiya", "087723313665", 1, 3.5, 17500, 1, 0},
    {"L002", "Akzal Triansyah Damusti", "081223575977", 2, 4.0, 28000, 2, 1},
    {"L003", "Arga Aditia Ramdani", "081210910505", 3, 5.10, 45900, 3, 0}
};

int jumlahTransaksi = 3;

// Fungsi SimpanFile
void SimpanFile(void) {
    FILE *file;
    int i;

    file = fopen("data_laundry.txt", "w");

    if (file == NULL) {
        printf("Gagal membuka file penyimpanan!\n");
        return;
    }

    printf("\n=== PROSES PENYIMPANAN DATA ===\n");

    for (i = 0; i < jumlahTransaksi; i++) {

        if (fprintf(file, "%s|%s|%s|%d|%.2f|%.2f|%d|%d\n",
            data[i].id,
            data[i].nama,
            data[i].telepon,
            data[i].layanan,
            data[i].berat,
            data[i].totalBiaya,
            data[i].status,
            data[i].statusPembayaran) < 0) {

            printf("Gagal menyimpan data %s!\n", data[i].id);
            fclose(file);
            return;
        }

        printf("Data %s berhasil disimpan.\n", data[i].id);
    }

    if (fclose(file) != 0) {
        printf("Gagal menyelesaikan penyimpanan!\n");
        return;
    }

    printf("\nData berhasil disimpan ke data_laundry.txt\n");
}

// Program pengujian mandiri
int main(void) {
    SimpanFile();
    return 0;
}
