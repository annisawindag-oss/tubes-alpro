
#include <stdio.h>

#define MAKS 100

// Variabel global
int uangJajan = 0;
int totalTabungan = 0;
int targetTabungan = 0;
int riwayat[MAKS];
int jumlahRiwayat = 0;

// Fungsi menampilkan menu
void tampilkanMenu() {
    printf("\n====================================\n");
    printf("       APLIKASI TABUNGAN MAHASISWA\n");
    printf("====================================\n");
    printf("1. Input Uang Jajan\n");
    printf("2. Tambah Tabungan\n");
    printf("3. Lihat Total Tabungan\n");
    printf("4. Atur Target Tabungan\n");
    printf("5. Lihat Sisa Uang Jajan\n");
    printf("6. Riwayat Tabungan\n");
    printf("7. Keluar\n");
    printf("====================================\n");
    printf("Pilih menu: ");
}

// Fungsi input uang jajan
void inputUangJajan() {
    printf("\nMasukkan uang jajan harian: Rp");
    scanf("%d", &uangJajan);

    if (uangJajan > 0) {
        printf("Uang jajan berhasil disimpan!\n");
    } else {
        printf("Nominal tidak valid!\n");
        uangJajan = 0;
    }
}

// Fungsi menambah tabungan
void tambahTabungan() {
    int nominal;

    if (uangJajan <= 0) {
        printf("\nMasukkan uang jajan terlebih dahulu!\n");
        return;
    }

    printf("\nMasukkan nominal yang ingin ditabung: Rp");
    scanf("%d", &nominal);

    if (nominal <= 0) {
        printf("Nominal tabungan tidak valid!\n");
    } else if (nominal > uangJajan) {
        printf("Tabungan melebihi uang jajan!\n");
    } else if (jumlahRiwayat >= MAKS) {
        printf("Riwayat tabungan sudah penuh!\n");
    } else {
        totalTabungan += nominal;
        uangJajan -= nominal;

        riwayat[jumlahRiwayat] = nominal;
        jumlahRiwayat++;

        printf("Tabungan berhasil ditambahkan!\n");
        printf("Sisa uang jajan: Rp%d\n", uangJajan);
    }
}

// Fungsi melihat total tabungan
void lihatTotalTabungan() {
    printf("\n========== TOTAL TABUNGAN ==========\n");
    printf("Total tabungan : Rp%d\n", totalTabungan);

    if (targetTabungan > 0) {
        printf("Target tabungan: Rp%d\n", targetTabungan);
        printf("Kekurangan     : Rp%d\n",
               targetTabungan > totalTabungan ?
               targetTabungan - totalTabungan : 0);
    }
}

// Fungsi mengatur target tabungan
void aturTarget() {
    printf("\nMasukkan target tabungan: Rp");
    scanf("%d", &targetTabungan);

    if (targetTabungan > 0) {
        printf("Target berhasil disimpan!\n");
    } else {
        printf("Target tidak valid!\n");
        targetTabungan = 0;
    }
}

// Fungsi melihat sisa uang jajan
void lihatSisaUang() {
    printf("\n========== SISA UANG JAJAN ==========\n");
    printf("Sisa uang jajan: Rp%d\n", uangJajan);
}

// Fungsi menampilkan riwayat tabungan
void lihatRiwayat() {
    printf("\n========== RIWAYAT TABUNGAN ==========\n");

    if (jumlahRiwayat == 0) {
        printf("Belum ada riwayat tabungan.\n");
    } else {
        for (int i = 0; i < jumlahRiwayat; i++) {
            printf("Tabungan ke-%d: Rp%d\n",
                   i + 1, riwayat[i]);
        }

        printf("-------------------------------------\n");
        printf("Total tabungan: Rp%d\n", totalTabungan);
    }
}

// Fungsi utama
int main() {
    int pilihan;

    do {
        tampilkanMenu();
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                inputUangJajan();
                break;

            case 2:
                tambahTabungan();
                break;

            case 3:
                lihatTotalTabungan();
                break;

            case 4:
                aturTarget();
                break;

            case 5:
                lihatSisaUang();
                break;

            case 6:
                lihatRiwayat();
                break;

            case 7:
                printf("\nTerima kasih telah menggunakan\n");
                printf("Aplikasi Tabungan Mahasiswa!\n");
                break;

            default:
                printf("\nPilihan tidak tersedia!\n");
        }

    } while (pilihan != 7);

    return 0;
}

