
#include <stdio.h>
#include <string.h>
#include <ctype.h>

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

// Fungsi nama status pembayaran
const char *NamaPembayaran(int status) {
    return status == 1 ? "Lunas" : "Belum Lunas";
}

// Fungsi membaca input
int BacaInput(char teks[], int ukuran) {
    if (fgets(teks, ukuran, stdin) == NULL) {
        return 0;
    }

    teks[strcspn(teks, "\n")] = '\0';
    return 1;
}

// Fungsi menampilkan detail transaksi
void TampilDetail(int i) {
    printf("\n===== DATA TRANSAKSI =====\n");
    printf("ID Transaksi       : %s\n", data[i].id);
    printf("Nama               : %s\n", data[i].nama);
    printf("Telepon            : %s\n", data[i].telepon);
    printf("Layanan            : %s\n",
           NamaLayanan(data[i].layanan));
    printf("Berat              : %.2f kg\n", data[i].berat);
    printf("Total Biaya        : Rp%.2f\n", data[i].totalBiaya);
    printf("Status Pengerjaan  : %s\n",
           NamaStatus(data[i].status));
    printf("Status Pembayaran  : %s\n",
           NamaPembayaran(data[i].statusPembayaran));
}

// Fungsi hapus transaksi
void HapusTransaksi(void) {
    int i, j;
    int ditemukan = 0;
    char idCari[20];
    char konfirmasi[10];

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

            printf("\nYakin ingin menghapus transaksi? (Y/T): ");

            if (!BacaInput(konfirmasi, sizeof(konfirmasi))) {
                return;
            }

            if (strlen(konfirmasi) == 1 &&
                toupper((unsigned char)konfirmasi[0]) == 'Y') {

                // Menggeser data setelah transaksi dihapus
                for (j = i; j < jumlahTransaksi - 1; j++) {
                    data[j] = data[j + 1];
                }

                jumlahTransaksi--;

                printf("\nTransaksi berhasil dihapus!\n");
                printf("Sisa transaksi: %d\n", jumlahTransaksi);

            } else if (strlen(konfirmasi) == 1 &&
                       toupper((unsigned char)konfirmasi[0]) == 'T') {

                printf("\nPenghapusan dibatalkan!\n");

            } else {
                printf("\nKonfirmasi tidak valid!\n");
            }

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

    HapusTransaksi();

    return 0;
}
