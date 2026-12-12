#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX 1000

/* Struktur Data */
typedef struct {
    char id[8];
    char nama[100];
    char telepon[20];
    int layanan;
    float berat;
    float totalBiaya;
} Transaksi;

/* Variabel Global */
Transaksi data[MAX];
int jumlahTransaksi = 0;

/* Prototype Modul */
void ReadInput(char text[], int size);
void BuatID(char id[]);
char *NamaLayanan(int pilihan);
float HitungBiaya(int pilihan, float berat);
void SaveFile(void);
void InputTransaksi(void);

/* Modul ReadInput */
void ReadInput(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

/* Modul BuatID */
void BuatID(char id[]) {
    int terbesar = 0;
    int nomor;
    int i;

    for (i = 0; i < jumlahTransaksi; i++) {
        nomor = atoi(data[i].id + 1);

        if (nomor > terbesar) {
            terbesar = nomor;
        }
    }

    sprintf(id, "L%03d", terbesar + 1);
}

/* Modul NamaLayanan */
char *NamaLayanan(int pilihan) {
    switch (pilihan) {
        case 1:
            return "Cuci Kering";
        case 2:
            return "Cuci Setrika";
        case 3:
            return "Setrika";
        default:
            return "Tidak Diketahui";
    }
}

/* Modul HitungBiaya */
float HitungBiaya(int pilihan, float berat) {
    float tarif;

    switch (pilihan) {
        case 1:
            tarif = 5000;
            break;
        case 2:
            tarif = 7000;
            break;
        case 3:
            tarif = 4000;
            break;
        default:
            tarif = 0;
    }

    float total = tarif * berat;

    if (berat > 5) {
        total = total * 0.90;
    }

    return total;
}

/* Modul SaveFile */
void SaveFile(void) {
    FILE *file;
    int i;

    file = fopen("data_laundry.txt", "w");

    if (file == NULL) {
        printf("Gagal menyimpan file!\n");
        return;
    }

    for (i = 0; i < jumlahTransaksi; i++) {
        fprintf(file, "%s|%s|%s|%d|%.2f|%.0f\n",
                data[i].id,
                data[i].nama,
                data[i].telepon,
                data[i].layanan,
                data[i].berat,
                data[i].totalBiaya);
    }

    fclose(file);
}

/* Modul InputTransaksi */
void InputTransaksi(void) {
    Transaksi baru;
    char input[100];
    char *akhir;
    long pilihan;
    float berat;

    if (jumlahTransaksi >= MAX) {
        printf("Kapasitas transaksi penuh!\n");
        return;
    }

    /* Input nama pelanggan */
    do {
        printf("Nama pelanggan: ");
        ReadInput(baru.nama, sizeof(baru.nama));

        if (baru.nama[0] == '\0' ||
            strchr(baru.nama, '|') != NULL) {
            printf("Nama tidak valid!\n");
        }

    } while (baru.nama[0] == '\0' ||
             strchr(baru.nama, '|') != NULL);

    /* Input nomor telepon */
    do {
        printf("Nomor telepon: ");
        ReadInput(baru.telepon, sizeof(baru.telepon));

        if (baru.telepon[0] == '\0' ||
            strchr(baru.telepon, '|') != NULL) {
            printf("Nomor telepon tidak valid!\n");
        }

    } while (baru.telepon[0] == '\0' ||
             strchr(baru.telepon, '|') != NULL);

    /* Menampilkan daftar layanan */
    printf("\nDaftar Jenis Layanan:\n");
    printf("1. %s\n", NamaLayanan(1));
    printf("2. %s\n", NamaLayanan(2));
    printf("3. %s\n", NamaLayanan(3));

    /* Input pilihan layanan */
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

    /* Input berat cucian */
    do {
        printf("Berat cucian (kg): ");
        ReadInput(input, sizeof(input));

        berat = strtof(input, &akhir);

        if (akhir == input || *akhir != '\0' || berat <= 0) {
            printf("Berat harus lebih besar dari 0!\n");
        }

    } while (akhir == input || *akhir != '\0' || berat <= 0);

    /* Membuat ID transaksi */
    BuatID(baru.id);

    baru.layanan = (int)pilihan;
    baru.berat = berat;

    /* Menghitung biaya transaksi */
    baru.totalBiaya = HitungBiaya(pilihan, berat);

    /* Menyimpan transaksi ke array */
    data[jumlahTransaksi] = baru;
    jumlahTransaksi++;

    /* Menyimpan data ke file */
    SaveFile();

    /* Menampilkan hasil transaksi */
    printf("\n===== TRANSAKSI BERHASIL =====\n");
    printf("ID Transaksi : %s\n", baru.id);
    printf("Nama         : %s\n", baru.nama);
    printf("Layanan      : %s\n", NamaLayanan(baru.layanan));
    printf("Berat        : %.2f kg\n", baru.berat);
    printf("Total Biaya  : Rp%.0f\n", baru.totalBiaya);

    if (berat > 5) {
        printf("Diskon       : 10%%\n");
    } else {
        printf("Diskon       : Tidak ada diskon\n");
    }
}

/* Program Utama */
int main(void) {
    printf("================================\n");
    printf("   LAUNDRY ARGA MANAGEMENT\n");
    printf("================================\n\n");

    InputTransaksi();

    printf("\nProgram selesai.\n");

    return 0;
}