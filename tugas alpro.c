#include <stdio.h>
#include <string.h>

typedef struct {
    char NamaFurnitur[100];
    int TotalFurnitur;
} Furnitur;

typedef struct {
    char NamaDosen[100];
    char NamaMataKuliah[50];
    float JadwalMasuk;
    float JadwalSelesai;
    int JumlahMahasiswa;
    int FurniturDigunakan[100];
    int StatusKelas;
} PenggunaanKelas;


// FUNGSI INPUT ANGKA

int InputAngka(char pesan[], int min, int max) {
    int angka;

    do {
        printf("%s", pesan);

        if (scanf("%d", &angka) != 1) {
            printf("Input harus berupa angka!\n");

            while (getchar() != '\n');
            angka = min - 1;
            continue;
        }

        if (angka < min || angka > max) {
            printf("Input harus antara %d sampai %d!\n",
                   min, max);
        }

    } while (angka < min || angka > max);

    return angka;
}


// FUNGSI PEMINJAMAN FURNITUR

void PinjamFurnitur(Furnitur data1[],
                    PenggunaanKelas data2[],
                    int JumlahFurnitur,
                    int indeksKelas) {

    for (int i = 0; i < JumlahFurnitur; i++) {

        data1[i].TotalFurnitur -=
            data2[indeksKelas].FurniturDigunakan[i];
    }

    printf("\nFurnitur berhasil dipinjam!\n");
}


// FUNGSI PENGEMBALIAN FURNITUR

void KembalikanFurnitur(Furnitur data1[],
                        PenggunaanKelas data2[],
                        int JumlahFurnitur,
                        int indeksKelas) {

    if (data2[indeksKelas].StatusKelas != 1) {
        printf("\nKelas belum memiliki peminjaman aktif!\n");
        return;
    }

    for (int i = 0; i < JumlahFurnitur; i++) {

        data1[i].TotalFurnitur +=
            data2[indeksKelas].FurniturDigunakan[i];

        data2[indeksKelas].FurniturDigunakan[i] = 0;
    }

    data2[indeksKelas].StatusKelas = 0;

    printf("\nFurnitur berhasil dikembalikan!\n");
}


// FUNGSI CEK KETERSEDIAAN FURNITUR

int CekKetersediaanFurnitur(Furnitur data1[],
                            int Kebutuhan[],
                            int JumlahFurnitur) {

    int cukup = 1;

    for (int i = 0; i < JumlahFurnitur; i++) {

        if (Kebutuhan[i] > data1[i].TotalFurnitur) {

            printf("\nFurnitur %s tidak mencukupi!\n",
                   data1[i].NamaFurnitur);

            printf("Stok tersedia: %d\n",
                   data1[i].TotalFurnitur);

            printf("Kebutuhan kelas: %d\n",
                   Kebutuhan[i]);

            cukup = 0;
        }
    }

    if (cukup == 1) {
        printf("\nFurnitur mencukupi untuk penggunaan kelas!\n");
    } else {
        printf("\nJadwal kelas tidak dapat disetujui!\n");
    }

    return cukup;
}


// FUNGSI SORTING BUBBLE SORT

void SortingFurnitur(Furnitur data1[],
                     int JumlahFurnitur) {

    Furnitur temp;

    for (int i = 0; i < JumlahFurnitur - 1; i++) {

        for (int j = 0; j < JumlahFurnitur - i - 1; j++) {

            if (strcmp(data1[j].NamaFurnitur,
                       data1[j + 1].NamaFurnitur) > 0) {

                temp = data1[j];
                data1[j] = data1[j + 1];
                data1[j + 1] = temp;
            }
        }
    }

    printf("\nData furnitur berhasil diurutkan!\n");
}


// FUNGSI SEARCHING BINARY SEARCH

int SearchingFurnitur(Furnitur data1[],
                      int JumlahFurnitur,
                      char cari[]) {

    int kiri = 0;
    int kanan = JumlahFurnitur - 1;
    int tengah;

    while (kiri <= kanan) {

        tengah = (kiri + kanan) / 2;

        int hasil = strcmp(
            data1[tengah].NamaFurnitur, cari
        );

        if (hasil == 0) {
            return tengah;
        }
        else if (hasil < 0) {
            kiri = tengah + 1;
        }
        else {
            kanan = tengah - 1;
        }
    }

    return -1;
}


// PROGRAM UTAMA

int main() {

    int TotalRuangan;

    Furnitur data1[100];
    PenggunaanKelas data2[100];

    int JumlahFurnitur = 0;
    int JumlahKelas = 0;

    char pilihan[10];
    char cari[100];

    int hasil;
    int indeksKelas;

    FILE *file;


    // INPUT INVENTARIS FURNITUR

    printf("Ruangan yang Tersedia: ");
    scanf("%d", &TotalRuangan);

    do {

        if (JumlahFurnitur >= 100) {
            printf("Kapasitas furnitur penuh!\n");
            break;
        }

        printf("\nNama Furnitur: ");
        scanf(" %99[^\n]", data1[JumlahFurnitur].NamaFurnitur);

        data1[JumlahFurnitur].TotalFurnitur =
            InputAngka("Total Furnitur: ", 0, 100000);

        JumlahFurnitur++;

        printf("\nApakah Ada Penambahan Furnitur?\n");
        printf("ya atau tidak: ");
        scanf("%9s", pilihan);

    } while (strcmp(pilihan, "ya") == 0);


    // SORTING FURNITUR

    SortingFurnitur(data1, JumlahFurnitur);


    // MENYIMPAN DATA INVENTARIS

    file = fopen("data_inventaris.txt", "w");

    if (file == NULL) {
        printf("File gagal dibuka!\n");
        return 1;
    }

    fprintf(file, "Total Ruangan: %d\n", TotalRuangan);

    for (int i = 0; i < JumlahFurnitur; i++) {

        fprintf(file, "Nama Furnitur: %s\n",
                data1[i].NamaFurnitur);

        fprintf(file, "Total Furnitur: %d\n",
                data1[i].TotalFurnitur);
    }

    fclose(file);


    // SEARCHING FURNITUR

    printf("\nMasukkan nama furnitur yang ingin dicari: ");
    scanf(" %99[^\n]", cari);

    hasil = SearchingFurnitur(
        data1, JumlahFurnitur, cari
    );

    if (hasil != -1) {

        printf("\nFurnitur ditemukan!\n");

        printf("Nama Furnitur: %s\n",
               data1[hasil].NamaFurnitur);

        printf("Total Furnitur: %d\n",
               data1[hasil].TotalFurnitur);

    } else {

        printf("\nFurnitur tidak ditemukan!\n");
    }


    // INPUT PENGGUNAAN KELAS

    do {

        if (JumlahKelas >= 100) {
            printf("Kapasitas kelas penuh!\n");
            break;
        }

        indeksKelas = JumlahKelas;

        printf("\nApakah Ada Penambahan Input Penggunaan Kelas?\n");
        printf("ya atau tidak: ");
        scanf("%9s", pilihan);

        if (strcmp(pilihan, "ya") == 0) {

            printf("\nDosen: ");
            scanf(" %99[^\n]",
                  data2[indeksKelas].NamaDosen);

            printf("Mata Kuliah: ");
            scanf(" %49[^\n]",
                  data2[indeksKelas].NamaMataKuliah);

            printf("Jadwal Masuk Kelas: ");
            scanf("%f",
                  &data2[indeksKelas].JadwalMasuk);

            printf("Jadwal Selesai Kelas: ");
            scanf("%f",
                  &data2[indeksKelas].JadwalSelesai);

            data2[indeksKelas].JumlahMahasiswa =
                InputAngka("Jumlah Mahasiswa: ", 1, 100000);


            // INPUT KEBUTUHAN FURNITUR

            for (int i = 0; i < JumlahFurnitur; i++) {

                printf("\nKebutuhan %s: ",
                       data1[i].NamaFurnitur);

                data2[indeksKelas].FurniturDigunakan[i] =
                    InputAngka("Jumlah: ", 0, 100000);
            }


            // CEK KETERSEDIAAN

            if (CekKetersediaanFurnitur(
                    data1,
                    data2[indeksKelas].FurniturDigunakan,
                    JumlahFurnitur)) {

                PinjamFurnitur(
                    data1,
                    data2,
                    JumlahFurnitur,
                    indeksKelas
                );

                data2[indeksKelas].StatusKelas = 1;

            } else {

                data2[indeksKelas].StatusKelas = 0;

                printf("Penggunaan kelas ditolak!\n");
            }

            JumlahKelas++;
        }

        else if (strcmp(pilihan, "tidak") == 0) {

            printf("\nPendataan kelas selesai!\n");

        }

        else {

            printf("\nJawaban tidak valid!\n");
        }

    } while (strcmp(pilihan, "ya") == 0);


    // PENGEMBALIAN FURNITUR

    for (int i = 0; i < JumlahKelas; i++) {

        if (data2[i].StatusKelas == 1) {

            printf("\nKelas ke-%d\n", i + 1);

            printf("Dosen: %s\n",
                   data2[i].NamaDosen);

            printf("Mata Kuliah: %s\n",
                   data2[i].NamaMataKuliah);

            printf("Apakah furnitur kelas ini ingin dikembalikan?\n");
            printf("ya atau tidak: ");

            scanf("%9s", pilihan);

            if (strcmp(pilihan, "ya") == 0) {

                KembalikanFurnitur(
                    data1,
                    data2,
                    JumlahFurnitur,
                    i
                );
            }
        }
    }


    // MENYIMPAN STOK TERBARU

    file = fopen("data_inventaris.txt", "w");

    if (file != NULL) {

        fprintf(file, "Total Ruangan: %d\n", TotalRuangan);

        for (int i = 0; i < JumlahFurnitur; i++) {

            fprintf(file, "Nama Furnitur: %s\n",
                    data1[i].NamaFurnitur);

            fprintf(file, "Total Furnitur: %d\n",
                    data1[i].TotalFurnitur);
        }

        fclose(file);
    }

    printf("\nProgram inventaris selesai!\n");

    return 0;
}
