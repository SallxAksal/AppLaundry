
#include <stdio.h>

#define MAX 1000

struct Transaksi {
    char id[10];
    char nama[50];
    char telepon[20];
    int layanan;
    float berat;
    float totalBiaya;
};

// Data sementara untuk pengujian
struct Transaksi data[MAX] = {
    {"TR001", "Abyan Muhammad Dhiya", "087723313665", 1, 3.5, 17500},
    {"TR002", "Akzal Triansyah Damusti", "081223575977", 2, 4.0, 28000},
    {"TR003", "Arga Aditia Ramdhani", "081210910505", 3, 5.10, 42000}
};

int jumlahTransaksi = 3;

void SimpanFile() {
    FILE *file;

    file = fopen("data_laundry.txt", "w");

    if (file == NULL) {
        printf("Gagal menyimpan data!\n");
        return;
    }

    printf("\n=== PROSES PENYIMPANAN DATA ===\n");

    for (int i = 0; i < jumlahTransaksi; i++) {
        fprintf(file, "%s|%s|%s|%d|%.2f|%.2f\n",
            data[i].id,
            data[i].nama,
            data[i].telepon,
            data[i].layanan,
            data[i].berat,
            data[i].totalBiaya
        );

        printf("Data %s berhasil disimpan.\n", data[i].id);
    }

    fclose(file);

    printf("\nData berhasil disimpan ke data_laundry.txt\n");
}

int main() {
    SimpanFile();
    return 0;
}
