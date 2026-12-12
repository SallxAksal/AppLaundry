
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

#define MAX 1000

/* Struktur Data */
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

/* Variabel Global */
Transaksi data[MAX];
int jumlahTransaksi = 0;

/* Prototype Fungsi */
void ReadInput(char text[], int size);
void BuatID(char id[]);
char *NamaLayanan(int pilihan);
float HitungBiaya(int pilihan, float berat);
int BacaFile(void);
int SaveFile(void);
void InputTransaksi(void);

/* Membaca Input */
void ReadInput(char text[], int size) {
    size_t panjang;
    int karakter;

    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }

    panjang = strlen(text);

    if (panjang > 0 && text[panjang - 1] == '\n') {
        text[panjang - 1] = '\0';
    } else {
        while ((karakter = getchar()) != '\n' &&
               karakter != EOF);
    }
}

/* Menentukan Nama Layanan */
char *NamaLayanan(int pilihan) {
    switch (pilihan) {
        case 1: return "Cuci Kering";
        case 2: return "Cuci Setrika";
        case 3: return "Express";
        default: return "Tidak Diketahui";
    }
}

/* Menghitung Biaya */
float HitungBiaya(int pilihan, float berat) {
    float tarif;
    float total;

    switch (pilihan) {
        case 1: tarif = 5000; break;
        case 2: tarif = 7000; break;
        case 3: tarif = 10000; break;
        default: return 0;
    }

    total = tarif * berat;

    if (berat > 5) {
        total *= 0.90f;
    }

    return total;
}

/* Membuat ID Transaksi */
void BuatID(char id[]) {
    int terbesar = 0;
    int nomor;
    int i;

    for (i = 0; i < jumlahTransaksi; i++) {
        if (data[i].id[0] == 'L') {
            char *akhir;
            long nilai = strtol(data[i].id + 1, &akhir, 10);

            if (*akhir == '\0' && nilai >= 0 && nilai <= 999) {
                nomor = (int)nilai;

                if (nomor > terbesar) {
                    terbesar = nomor;
                }
            }
        }
    }

    if (terbesar >= 999) {
        strcpy(id, "PENUH");
        return;
    }

    sprintf(id, "L%03d", terbesar + 1);
}

/* Membaca Data dari File */
int BacaFile(void) {
    FILE *file;
    char baris[300];
    Transaksi sementara;
    int jumlahLama = 0;
    int hasil;

    file = fopen("data_laundry.txt", "r");

    if (file == NULL) {
        jumlahTransaksi = 0;
        return 1;
    }

    while (fgets(baris, sizeof(baris), file) != NULL) {

        if (jumlahLama >= MAX) {
            printf("Kapasitas transaksi penuh!\n");
            fclose(file);
            return 0;
        }

        hasil = sscanf(baris,
            "%9[^|]|%99[^|]|%19[^|]|%d|%f|%f|%d|%d",
            sementara.id,
            sementara.nama,
            sementara.telepon,
            &sementara.layanan,
            &sementara.berat,
            &sementara.totalBiaya,
            &sementara.status,
            &sementara.statusPembayaran);

        if (hasil == 8 &&
            sementara.id[0] != '\0' &&
            sementara.nama[0] != '\0' &&
            sementara.telepon[0] != '\0' &&
            sementara.layanan >= 1 &&
            sementara.layanan <= 3 &&
            isfinite(sementara.berat) &&
            sementara.berat > 0 &&
            isfinite(sementara.totalBiaya) &&
            sementara.totalBiaya >= 0 &&
            sementara.status >= 1 &&
            sementara.status <= 4 &&
            (sementara.statusPembayaran == 0 ||
             sementara.statusPembayaran == 1)) {

            data[jumlahLama] = sementara;
            jumlahLama++;

        } else {
            printf("Peringatan: Ada baris data yang dilewati.\n");
        }
    }

    fclose(file);

    jumlahTransaksi = jumlahLama;

    return 1;
}

/* Menyimpan Data ke File */
int SaveFile(void) {
    FILE *file;
    int i;

    file = fopen("data_laundry.txt", "w");

    if (file == NULL) {
        printf("Gagal membuka file penyimpanan!\n");
        return 0;
    }

    for (i = 0; i < jumlahTransaksi; i++) {

        if (fprintf(file,
            "%s|%s|%s|%d|%.2f|%.2f|%d|%d\n",
            data[i].id,
            data[i].nama,
            data[i].telepon,
            data[i].layanan,
            data[i].berat,
            data[i].totalBiaya,
            data[i].status,
            data[i].statusPembayaran) < 0) {

            fclose(file);
            printf("Gagal menulis data!\n");
            return 0;
        }
    }

    if (fclose(file) != 0) {
        printf("Gagal menutup file!\n");
        return 0;
    }

    return 1;
}

/* Input Transaksi */
void InputTransaksi(void) {
    Transaksi baru;
    char input[100];
    char *akhir;
    long pilihan;
    float berat;
    int i;
    int valid;

    if (jumlahTransaksi >= MAX) {
        printf("Kapasitas transaksi penuh!\n");
        return;
    }

    /* Input Nama */
    do {
        printf("Nama pelanggan: ");
        ReadInput(baru.nama, sizeof(baru.nama));

        if (baru.nama[0] == '\0' ||
            strchr(baru.nama, '|') != NULL) {
            printf("Nama tidak valid!\n");
        }

    } while (baru.nama[0] == '\0' ||
             strchr(baru.nama, '|') != NULL);

    /* Input Nomor Telepon */
    do {
        printf("Nomor telepon: ");
        ReadInput(baru.telepon, sizeof(baru.telepon));

        valid = baru.telepon[0] != '\0';

        for (i = 0; baru.telepon[i] != '\0'; i++) {
            if (!isdigit((unsigned char)baru.telepon[i]) &&
                !(i == 0 && baru.telepon[i] == '+')) {
                valid = 0;
                break;
            }
        }

        if (!valid || strlen(baru.telepon) < 8 ||
            strlen(baru.telepon) > 15) {
            printf("Nomor telepon tidak valid!\n");
        }

    } while (!valid || strlen(baru.telepon) < 8 ||
             strlen(baru.telepon) > 15);

    /* Menampilkan Daftar Layanan */
    printf("\nDaftar Jenis Layanan:\n");
    printf("1. %s - Rp5000/kg\n", NamaLayanan(1));
    printf("2. %s - Rp7000/kg\n", NamaLayanan(2));
    printf("3. %s - Rp10000/kg\n", NamaLayanan(3));

    /* Input Pilihan Layanan */
    do {
        printf("Pilih layanan: ");
        ReadInput(input, sizeof(input));

        pilihan = strtol(input, &akhir, 10);

        if (akhir == input || *akhir != '\0' ||
            pilihan < 1 || pilihan > 3) {
            printf("Pilihan harus 1, 2, atau 3!\n");
        }

    } while (akhir == input || *akhir != '\0' ||
             pilihan < 1 || pilihan > 3);

    /* Input Berat Cucian */
    do {
        printf("Berat cucian (kg): ");
        ReadInput(input, sizeof(input));

        berat = strtof(input, &akhir);

        if (akhir == input || *akhir != '\0' ||
            !isfinite(berat) || berat <= 0) {
            printf("Berat harus berupa angka lebih dari 0!\n");
        }

    } while (akhir == input || *akhir != '\0' ||
             !isfinite(berat) || berat <= 0);

    /* Membuat ID */
    BuatID(baru.id);

    if (strcmp(baru.id, "PENUH") == 0) {
        printf("Nomor ID transaksi sudah mencapai batas!\n");
        return;
    }

    baru.layanan = (int)pilihan;
    baru.berat = berat;

    /* Menghitung Biaya */
    baru.totalBiaya = HitungBiaya(baru.layanan, baru.berat);

    /* Menentukan Status Awal */
    baru.status = 1;
    baru.statusPembayaran = 0;

    /* Menambahkan Data ke Array */
    data[jumlahTransaksi] = baru;
    jumlahTransaksi++;

    /* Menyimpan Data */
    if (!SaveFile()) {
        jumlahTransaksi--;
        printf("Transaksi gagal disimpan!\n");
        return;
    }

    /* Menampilkan Hasil */
    printf("\n===== TRANSAKSI BERHASIL =====\n");
    printf("ID Transaksi : %s\n", baru.id);
    printf("Nama         : %s\n", baru.nama);
    printf("Telepon      : %s\n", baru.telepon);
    printf("Layanan      : %s\n", NamaLayanan(baru.layanan));
    printf("Berat        : %.2f kg\n", baru.berat);
    printf("Total Biaya  : Rp%.0f\n", baru.totalBiaya);
    printf("Status       : Menunggu\n");
    printf("Pembayaran   : Belum Lunas\n");

    if (berat > 5) {
        printf("Diskon       : 10%%\n");
    } else {
        printf("Diskon       : Tidak ada diskon\n");
    }
}

/* Program Utama Pengujian */
int main(void) {
    printf("================================\n");
    printf("   LAUNDRY ARGA MANAGEMENT\n");
    printf("================================\n\n");

    if (!BacaFile()) {
        printf("Gagal membaca data transaksi!\n");
        return 1;
    }

    printf("Jumlah transaksi sebelumnya: %d\n\n",
           jumlahTransaksi);

    InputTransaksi();

    printf("\nProgram selesai.\n");

    return 0;
}
