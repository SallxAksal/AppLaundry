
#include <stdio.h>

// Fungsi untuk menentukan tarif layanan
float ServiceRate(int service) {
    if (service == 1) {
        return 5000;
    } else if (service == 2) {
        return 7000;
    } else if (service == 3) {
        return 10000;
    } else {
        return 0;
    }
}

// Fungsi untuk menghitung biaya
float CalculateCost(int service, float weight) {
    float biayaAwal, diskon, totalBiaya;

    biayaAwal = weight * ServiceRate(service);

    if (weight > 5) {
        diskon = biayaAwal * 10 / 100;
    } else {
        diskon = 0;
    }

    totalBiaya = biayaAwal - diskon;

    return totalBiaya;
}

int main() {
    int service;
    float weight, totalBiaya;

    printf("Masukkan jenis layanan (1/2/3): ");
    scanf("%d", &service);

    printf("Masukkan berat barang (kg): ");
    scanf("%f", &weight);

    if (ServiceRate(service) == 0 || weight <= 0) {
        printf("Input tidak valid!\n");
        return 1;
    }

    totalBiaya = CalculateCost(service, weight);

    printf("Total biaya: Rp%.2f\n", totalBiaya);

    return 0;
}
