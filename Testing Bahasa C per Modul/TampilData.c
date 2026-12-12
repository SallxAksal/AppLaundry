#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
char *NamaLayanan(int pilihan);
void Rekapitulasi(void);
void TampilData(void);

/* Modul ReadInput */
void ReadInput(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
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

/* Modul Rekapitulasi */
void Rekapitulasi(void) {
    int i;
    int jumlah = 0;
    float total = 0;

    printf("\n===== REKAPITULASI TRANSAKSI =====\n");

    for (i = 0; i < jumlahTransaksi; i++) {
        jumlah++;
        total += data[i].totalBiaya;
    }

    printf("Jumlah Transaksi : %d\n", jumlah);
    printf("Total Pendapatan : Rp%.0f\n", total);
}

/* Modul TampilData */
void TampilData(void) {
    int pilihan;
    int layananFilter;
    int ditemukan = 0;
    int i;
    char input[100];
    char *akhir;
    long nilai;

    if (jumlahTransaksi == 0) {
        printf("Belum ada data transaksi!\n");
        return;
    }

    printf("\n===== TAMPIL DATA TRANSAKSI =====\n");
    printf("1. Tampilkan seluruh transaksi\n");
    printf("2. Berdasarkan jenis layanan\n");

    /* Input pilihan tampilan */
    do {
        printf("Pilih menu: ");
        ReadInput(input, sizeof(input));

        nilai = strtol(input, &akhir, 10);

        if (akhir == input || *akhir != '\0' ||
            nilai < 1 || nilai > 2) {
            printf("Pilihan tidak valid!\n");
        }

    } while (akhir == input || *akhir != '\0' ||
             nilai < 1 || nilai > 2);

    pilihan = (int)nilai;

    /* Input filter jenis layanan */
    if (pilihan == 2) {
        printf("\nDaftar Jenis Layanan:\n");
        printf("1. %s\n", NamaLayanan(1));
        printf("2. %s\n", NamaLayanan(2));
        printf("3. %s\n", NamaLayanan(3));

        do {
            printf("Pilih layanan: ");
            ReadInput(input, sizeof(input));

            nilai = strtol(input, &akhir, 10);

            if (akhir == input || *akhir != '\0' ||
                nilai < 1 || nilai > 3) {
                printf("Pilihan tidak valid!\n");
            }

        } while (akhir == input || *akhir != '\0' ||
                 nilai < 1 || nilai > 3);

        layananFilter = (int)nilai;
    }

    /* Menampilkan header tabel */
    printf("\n");
    printf("==========================================================================\n");
    printf("%-6s %-18s %-16s %-15s %-8s %-12s\n",
           "ID", "Nama", "Telepon", "Layanan",
           "Berat", "Total Biaya");
    printf("==========================================================================\n");

    /* Menampilkan data transaksi */
    for (i = 0; i < jumlahTransaksi; i++) {

        if (pilihan == 1 ||
            data[i].layanan == layananFilter) {

            printf("%-6s %-18s %-16s %-15s %-8.2f Rp%-10.0f\n",
                   data[i].id,
                   data[i].nama,
                   data[i].telepon,
                   NamaLayanan(data[i].layanan),
                   data[i].berat,
                   data[i].totalBiaya);

            ditemukan = 1;
        }
    }

    printf("==========================================================================\n");

    /* Memeriksa apakah transaksi ditemukan */
    if (ditemukan == 0) {
        printf("Tidak ada transaksi!\n");
    }

    /* Memanggil modul rekapitulasi */
    Rekapitulasi();
}

/* Data Dummy */
int main(void) {
    /* Data contoh untuk pengujian */
    strcpy(data[0].id, "L001");
    strcpy(data[0].nama, "Andi");
    strcpy(data[0].telepon, "081234567890");
    data[0].layanan = 1;
    data[0].berat = 3.0;
    data[0].totalBiaya = 15000;

    strcpy(data[1].id, "L002");
    strcpy(data[1].nama, "Budi");
    strcpy(data[1].telepon, "082345678901");
    data[1].layanan = 2;
    data[1].berat = 4.0;
    data[1].totalBiaya = 28000;

    strcpy(data[2].id, "L003");
    strcpy(data[2].nama, "Citra");
    strcpy(data[2].telepon, "083456789012");
    data[2].layanan = 3;
    data[2].berat = 2.0;
    data[2].totalBiaya = 8000;

    jumlahTransaksi = 3;

    /* Memanggil modul TampilData */
    TampilData();

    return 0;
}