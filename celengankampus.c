/* CELENGAN KAMPUS - program tabungan untuk mahasiswa */
#include <stdio.h>
#include <string.h>

#define MAKS_TARGET 20
#define MAKS_UANG 1000000000

/* struct: bentuk data satu target tabungan */
typedef struct {
    char nama[50];
    long nominal;
    long terkumpul;
    int hari;
} Target;

Target data[MAKS_TARGET];   /* array: daftar target */
int jumlah = 0;             /* banyaknya target */

/* Membaca angka. Hasil -1 jika salah, 0 jika input habis */
long bacaAngka(long maks) {
    char baris[100], lebih;
    long angka;
    if (scanf(" %99[^\n]", baris) != 1) return 0;
    if (sscanf(baris, "%ld %c", &angka, &lebih) != 1) return -1;
    if (angka < 0 || angka > maks) return -1;
    return angka;
}

/* File handling: simpan dan muat data */
void simpan(void) {
    FILE *f = fopen("celengan.dat", "wb");
    if (f == NULL) return;
    fwrite(&jumlah, sizeof(int), 1, f);
    fwrite(data, sizeof(Target), jumlah, f);
    fclose(f);
}

void muat(void) {
    FILE *f = fopen("celengan.dat", "rb");
    if (f == NULL) return;
    if (fread(&jumlah, sizeof(int), 1, f) != 1 || jumlah < 0 || jumlah > MAKS_TARGET) jumlah = 0;
    jumlah = fread(data, sizeof(Target), jumlah, f);
    fclose(f);
}

/* Menampilkan satu target */
void tampil(int i) {
    int k;
    long kurang = data[i].nominal - data[i].terkumpul;
    int persen = 100.0 * data[i].terkumpul / data[i].nominal;
    if (persen > 100) persen = 100;

    printf("\n%d. %s\n", i + 1, data[i].nama);
    printf("   Terkumpul : Rp%ld / Rp%ld\n", data[i].terkumpul, data[i].nominal);
    printf("   Progres   : [");
    for (k = 0; k < 20; k++) {
        if (k < persen / 5) printf("#");
        else printf(".");
    }
    printf("] %d%%\n", persen);

    if (kurang <= 0) printf("   Status    : TERCAPAI, selamat!\n");
    else printf("   Saran     : nabung Rp%ld per hari selama %d hari\n",
                (kurang + data[i].hari - 1) / data[i].hari, data[i].hari);
}

void lihat(void) {
    int i;
    if (jumlah == 0) printf("\nBelum ada target.\n");
    for (i = 0; i < jumlah; i++) tampil(i);
}

void tambah(void) {
    Target t;
    if (jumlah == MAKS_TARGET) { printf("Daftar penuh.\n"); return; }
    printf("Nama target: ");
    if (scanf(" %49[^\n]", t.nama) != 1) return;
    scanf("%*[^\n]");
    printf("Nominal target (tanpa titik): ");
    t.nominal = bacaAngka(MAKS_UANG);
    printf("Tercapai dalam berapa hari: ");
    t.hari = bacaAngka(3650);
    if (t.nominal <= 0 || t.hari <= 0) { printf("Input salah, batal.\n"); return; }
    t.terkumpul = 0;
    data[jumlah] = t;
    jumlah++;
    simpan();
    printf("Target berhasil ditambahkan!\n");
}

/* Memilih target, hasil -1 jika batal */
int pilih(void) {
    int nomor;
    lihat();
    if (jumlah == 0) return -1;
    printf("\nPilih nomor target: ");
    nomor = bacaAngka(jumlah);
    if (nomor <= 0) { printf("Dibatalkan.\n"); return -1; }
    return nomor - 1;
}

void setor(void) {
    long uang;
    int i = pilih();
    if (i < 0) return;
    printf("Jumlah setor: ");
    uang = bacaAngka(MAKS_UANG - data[i].terkumpul);
    if (uang <= 0) { printf("Jumlah salah.\n"); return; }
    data[i].terkumpul += uang;
    simpan();
    tampil(i);
}

void tarik(void) {
    long uang;
    char yakin = 'n';
    int i = pilih();
    if (i < 0) return;
    printf("Jumlah tarik: ");
    uang = bacaAngka(data[i].terkumpul);
    if (uang <= 0) { printf("Jumlah salah.\n"); return; }
    printf("PERINGATAN: targetmu jadi mundur. Tetap tarik? (y/n): ");
    scanf(" %c", &yakin);
    scanf("%*[^\n]");
    if (yakin != 'y' && yakin != 'Y') { printf("Batal. Mantap!\n"); return; }
    data[i].terkumpul -= uang;
    simpan();
    tampil(i);
}

/* Searching: cek nama satu per satu */
void cari(void) {
    char kunci[50];
    int i, ketemu = 0;
    printf("Nama yang dicari: ");
    if (scanf(" %49[^\n]", kunci) != 1) return;
    scanf("%*[^\n]");
    for (i = 0; i < jumlah; i++) {
        if (strstr(data[i].nama, kunci) != NULL) { tampil(i); ketemu = 1; }
    }
    if (ketemu == 0) printf("Target tidak ditemukan.\n");
}

/* Sorting: bubble sort dari hari paling sedikit */
void urutkan(void) {
    int i, j;
    Target sementara;
    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (data[j].hari > data[j + 1].hari) {
                sementara = data[j];
                data[j] = data[j + 1];
                data[j + 1] = sementara;
            }
        }
    }
    simpan();
    lihat();
}

int main(void) {
    int menu;
    muat();
    do {
        printf("\n===== CELENGAN KAMPUS =====\n");
        printf("1. Tambah target\n2. Setor uang\n3. Tarik uang\n");
        printf("4. Lihat target\n5. Cari target\n6. Urutkan target\n0. Keluar\n");
        printf("Pilih menu: ");
        menu = bacaAngka(6);
        switch (menu) {
            case 1: tambah(); break;
            case 2: setor(); break;
            case 3: tarik(); break;
            case 4: lihat(); break;
            case 5: cari(); break;
            case 6: urutkan(); break;
            case 0: printf("Terima kasih!\n"); break;
            default: printf("Menu tidak ada.\n");
        }
    } while (menu != 0);
    return 0;
}