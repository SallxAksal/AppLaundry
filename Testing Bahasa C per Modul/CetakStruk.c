
#include <stdio.h>
#include <string.h>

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

// Fungsi nama layanan
const char *NamaLayanan(int layanan) {
    switch (layanan) {
        case 1: return "Cuci Kering";
        case 2: return "Cuci Setrika";
        case 3: return "Express";
        default: return "Tidak diketahui";
    }
}

// Fungsi nama status pengerjaan
const char *NamaStatus(int status) {
    switch (status) {
        case 1: return "Menunggu";
        case 2: return "Sedang Dicuci";
        case 3: return "Siap Diambil";
        case 4: return "Sudah Diambil";
        default: return "Tidak diketahui";
    }
}

// Fungsi status pembayaran
const char *NamaPembayaran(int statusPembayaran) {
    if (statusPembayaran == 1) {
        return "LUNAS";
    }

    return "BELUM LUNAS";
}

// Fungsi membaca input
int BacaInput(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        return 0;
    }

    teks[strcspn(teks, "\n")] = '\0';
    return 1;
}

// Fungsi cetak struk
void CetakStruk(void) {
    int i;
    int ditemukan = 0;
    char idCari[20];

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

            printf("\n");
            printf("====================================\n");
            printf("          LAUNDRY ARGA\n");
            printf("====================================\n");
            printf("ID Transaksi : %s\n", data[i].id);
            printf("Nama         : %s\n", data[i].nama);
            printf("Telepon      : %s\n", data[i].telepon);
            printf("Layanan      : %s\n",
                   NamaLayanan(data[i].layanan));
            printf("Berat        : %.2f kg\n", data[i].berat);
            printf("------------------------------------\n");

            if (data[i].berat > 5) {
                printf("Diskon       : 10%%\n");
            } else {
                printf("Diskon       : Tidak ada\n");
            }

            printf("Total Biaya  : Rp%.2f\n", data[i].totalBiaya);
            printf("Status Kerja : %s\n",
                   NamaStatus(data[i].status));
            printf("Pembayaran   : %s\n",
                   NamaPembayaran(data[i].statusPembayaran));

            printf("====================================\n");
            printf("Terima kasih telah menggunakan\n");
            printf("layanan Laundry Arga!\n");
            printf("====================================\n");

            break;
        }
    }

    if (!ditemukan) {
        printf("\nTransaksi tidak ditemukan!\n");
    }
}

// Program utama untuk pengujian mandiri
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

    CetakStruk();

    return 0;
}
