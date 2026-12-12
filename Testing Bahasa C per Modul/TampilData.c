
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

/* Prototype Modul */
void ReadInput(char text[], int size);
char *NamaLayanan(int pilihan);
char *NamaStatus(int status);
char *NamaPembayaran(int status);
void Rekapitulasi(int layananFilter);
void TampilData(void);

/* Modul ReadInput */
void ReadInput(char text[], int size) {
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}

/* Modul NamaLayanan */
char *NamaLayanan(int pilihan) {
    switch (pilihan) {
        case 1: return "Cuci Kering";
        case 2: return "Cuci Setrika";
        case 3: return "Express";
        default: return "Tidak Diketahui";
    }
}

/* Modul NamaStatus */
char *NamaStatus(int status) {
    switch (status) {
        case 1: return "Menunggu";
        case 2: return "Sedang Dicuci";
        case 3: return "Siap Diambil";
        case 4: return "Sudah Diambil";
        default: return "Tidak Diketahui";
    }
}

/* Modul NamaPembayaran */
char *NamaPembayaran(int status) {
    return status == 1 ? "Lunas" : "Belum Lunas";
}

/* Modul Rekapitulasi */
void Rekapitulasi(int layananFilter) {
    int i;
    int jumlah = 0;
    int jumlahLunas = 0;
    int jumlahBelumLunas = 0;
    float totalTagihan = 0;
    float totalDibayar = 0;

    printf("\n===== REKAPITULASI TRANSAKSI =====\n");

    for (i = 0; i < jumlahTransaksi; i++) {
        if (layananFilter == 0 ||
            data[i].layanan == layananFilter) {

            jumlah++;
            totalTagihan += data[i].totalBiaya;

            if (data[i].statusPembayaran == 1) {
                jumlahLunas++;
                totalDibayar += data[i].totalBiaya;
            } else {
                jumlahBelumLunas++;
            }
        }
    }

    printf("Jumlah Transaksi       : %d\n", jumlah);
    printf("Jumlah Sudah Lunas     : %d\n", jumlahLunas);
    printf("Jumlah Belum Lunas     : %d\n", jumlahBelumLunas);
    printf("Total Tagihan          : Rp%.0f\n", totalTagihan);
    printf("Total Pembayaran Lunas : Rp%.0f\n", totalDibayar);
}

/* Modul TampilData */
void TampilData(void) {
    int pilihan;
    int layananFilter = 0;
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
    printf("================================================================================================================================\n");
    printf("%-6s %-28s %-16s %-15s %-8s %-12s %-16s %-14s\n",
           "ID", "Nama", "Telepon", "Layanan",
           "Berat", "Total Biaya", "Pengerjaan", "Pembayaran");
    printf("================================================================================================================================\n");

    /* Menampilkan data transaksi */
    for (i = 0; i < jumlahTransaksi; i++) {

        if (layananFilter == 0 ||
            data[i].layanan == layananFilter) {

            printf("%-6s %-28.28s %-16s %-15s %-8.2f Rp%-10.0f %-16s %-14s\n",
                   data[i].id,
                   data[i].nama,
                   data[i].telepon,
                   NamaLayanan(data[i].layanan),
                   data[i].berat,
                   data[i].totalBiaya,
                   NamaStatus(data[i].status),
                   NamaPembayaran(data[i].statusPembayaran));

            ditemukan = 1;
        }
    }

    printf("================================================================================================================================\n");

    if (ditemukan == 0) {
        printf("Tidak ada transaksi!\n");
    }

    /* Memanggil modul rekapitulasi */
    Rekapitulasi(layananFilter);
}

/* Program Pengujian Mandiri */
int main(void) {

    /* Data dummy untuk pengujian */
    strcpy(data[0].id, "L001");
    strcpy(data[0].nama, "Abyan Muhammad Dhiya");
    strcpy(data[0].telepon, "087723313665");
    data[0].layanan = 1;
    data[0].berat = 3.50;
    data[0].totalBiaya = 17500.00;
    data[0].status = 1;
    data[0].statusPembayaran = 0;

    strcpy(data[1].id, "L002");
    strcpy(data[1].nama, "Akzal Triansyah Damusti");
    strcpy(data[1].telepon, "081223575977");
    data[1].layanan = 2;
    data[1].berat = 4.00;
    data[1].totalBiaya = 28000.00;
    data[1].status = 2;
    data[1].statusPembayaran = 1;

    strcpy(data[2].id, "L003");
    strcpy(data[2].nama, "Arga Aditia Ramdani");
    strcpy(data[2].telepon, "081210910505");
    data[2].layanan = 3;
    data[2].berat = 5.10;
    data[2].totalBiaya = 45900.00;
    data[2].status = 3;
    data[2].statusPembayaran = 0;

    jumlahTransaksi = 3;

    /* Memanggil modul TampilData */
    TampilData();

    return 0;
}
