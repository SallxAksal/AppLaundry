
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX 1000

typedef struct {
    char id[10];
    char nama[100];
    char telepon[20];
    int layanan;
    float berat;
    float totalBiaya;
    int status;
    int statusPembayaran;
} Transaksi;

Transaksi data[MAX];
int jumlahTransaksi = 0;

// Menentukan tarif layanan
float TarifLayanan(int layanan) {
    switch (layanan) {
        case 1: return 5000;
        case 2: return 7000;
        case 3: return 10000;
        default: return 0;
    }
}

// Menghitung biaya laundry
float HitungBiaya(int layanan, float berat) {
    float total = TarifLayanan(layanan) * berat;

    if (berat > 5) {
        total *= 0.9f;
    }

    return total;
}

// Mengambil nama layanan
const char *NamaLayanan(int layanan) {
    switch (layanan) {
        case 1: return "Cuci Kering";
        case 2: return "Cuci Setrika";
        case 3: return "Express";
        default: return "Tidak diketahui";
    }
}

// Mengambil nama status pengerjaan
const char *NamaStatus(int status) {
    switch (status) {
        case 1: return "Menunggu";
        case 2: return "Sedang Dicuci";
        case 3: return "Siap Diambil";
        case 4: return "Sudah Diambil";
        default: return "Tidak diketahui";
    }
}

// Mengambil nama status pembayaran
const char *NamaPembayaran(int status) {
    return status == 1 ? "Lunas" : "Belum Lunas";
}

// Membaca input teks
int BacaInput(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        return 0;
    }

    teks[strcspn(teks, "\n")] = '\0';
    return 1;
}

// Memeriksa input kosong atau hanya spasi
int InputKosong(const char teks[]) {
    int i;

    for (i = 0; teks[i] != '\0'; i++) {
        if (!isspace((unsigned char)teks[i])) {
            return 0;
        }
    }

    return 1;
}

// Menampilkan detail transaksi
void TampilDetail(int i) {
    printf("\n===== DATA TRANSAKSI =====\n");
    printf("ID Transaksi       : %s\n", data[i].id);
    printf("Nama               : %s\n", data[i].nama);
    printf("Telepon            : %s\n", data[i].telepon);
    printf("Layanan            : %s\n", NamaLayanan(data[i].layanan));
    printf("Berat              : %.2f kg\n", data[i].berat);
    printf("Total Biaya        : Rp%.2f\n", data[i].totalBiaya);
    printf("Status Pengerjaan  : %s\n", NamaStatus(data[i].status));
    printf("Status Pembayaran  : %s\n",
           NamaPembayaran(data[i].statusPembayaran));
}

// Mengedit transaksi
void EditTransaksi(void) {
    int i;
    int pilihan;
    int layananBaru;
    char idCari[20];
    char namaBaru[100];
    char teleponBaru[20];
    char input[30];
    char *akhir;
    float beratBaru;
    int ditemukan = 0;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada data transaksi!\n");
        return;
    }

    printf("\nMasukkan ID Transaksi: ");

    if (!BacaInput(idCari, sizeof(idCari))) {
        return;
    }

    for (i = 0; i < jumlahTransaksi; i++) {
        if (strcmp(data[i].id, idCari) == 0) {
            ditemukan = 1;

            TampilDetail(i);

            printf("\n===== MENU EDIT TRANSAKSI =====\n");
            printf("1. Nama Pelanggan\n");
            printf("2. Nomor Telepon\n");
            printf("3. Jenis Layanan\n");
            printf("4. Berat Laundry\n");
            printf("Pilih data yang ingin diubah: ");

            if (!BacaInput(input, sizeof(input))) {
                return;
            }

            pilihan = (int)strtol(input, &akhir, 10);

            while (isspace((unsigned char)*akhir)) {
                akhir++;
            }

            if (akhir == input || *akhir != '\0' ||
                pilihan < 1 || pilihan > 4) {
                printf("Pilihan tidak tersedia!\n");
                return;
            }

            switch (pilihan) {
                case 1:
                    printf("Masukkan nama baru: ");

                    if (!BacaInput(namaBaru, sizeof(namaBaru)) ||
                        InputKosong(namaBaru)) {
                        printf("Nama tidak valid!\n");
                        return;
                    }

                    strcpy(data[i].nama, namaBaru);
                    break;

                case 2:
                    printf("Masukkan nomor telepon baru: ");

                    if (!BacaInput(teleponBaru, sizeof(teleponBaru)) ||
                        InputKosong(teleponBaru)) {
                        printf("Nomor telepon tidak valid!\n");
                        return;
                    }

                    strcpy(data[i].telepon, teleponBaru);
                    break;

                case 3:
                    printf("Masukkan layanan baru (1-3): ");

                    if (!BacaInput(input, sizeof(input))) {
                        return;
                    }

                    layananBaru = (int)strtol(input, &akhir, 10);

                    while (isspace((unsigned char)*akhir)) {
                        akhir++;
                    }

                    if (akhir == input || *akhir != '\0' ||
                        layananBaru < 1 || layananBaru > 3) {
                        printf("Jenis layanan tidak valid!\n");
                        return;
                    }

                    data[i].layanan = layananBaru;
                    break;

                case 4:
                    printf("Masukkan berat baru (kg): ");

                    if (!BacaInput(input, sizeof(input))) {
                        return;
                    }

                    beratBaru = strtof(input, &akhir);

                    while (isspace((unsigned char)*akhir)) {
                        akhir++;
                    }

                    if (akhir == input || *akhir != '\0' ||
                        !isfinite(beratBaru) || beratBaru <= 0) {
                        printf("Berat laundry tidak valid!\n");
                        return;
                    }

                    data[i].berat = beratBaru;
                    break;
            }

            data[i].totalBiaya = HitungBiaya(
                data[i].layanan,
                data[i].berat
            );

            printf("\nData transaksi berhasil diubah!\n");

            TampilDetail(i);
            break;
        }
    }

    if (!ditemukan) {
        printf("\nTransaksi tidak ditemukan!\n");
    }
}

// Pengujian mandiri
int main(void) {
    jumlahTransaksi = 3;

    strcpy(data[0].id, "L001");
    strcpy(data[0].nama, "Abyan Muhammad Dhiya");
    strcpy(data[0].telepon, "087723313665");
    data[0].layanan = 1;
    data[0].berat = 3.50;
    data[0].totalBiaya = 17500;
    data[0].status = 1;
    data[0].statusPembayaran = 0;

    strcpy(data[1].id, "L002");
    strcpy(data[1].nama, "Akzal Triansyah Damusti");
    strcpy(data[1].telepon, "081223575977");
    data[1].layanan = 2;
    data[1].berat = 4.00;
    data[1].totalBiaya = 28000;
    data[1].status = 2;
    data[1].statusPembayaran = 1;

    strcpy(data[2].id, "L003");
    strcpy(data[2].nama, "Arga Aditia Ramdani");
    strcpy(data[2].telepon, "081210910505");
    data[2].layanan = 3;
    data[2].berat = 5.10;
    data[2].totalBiaya = 45900;
    data[2].status = 3;
    data[2].statusPembayaran = 0;

    EditTransaksi();

    return 0;
}
