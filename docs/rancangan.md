# ALGORITMA SISTEM PENGELOLAAN DAN PENDATAAN FURNITUR DI KAMPUS

## Deklarasi Struktur Data dan Variabel

DEKLARASI :

    TYPE Furnitur:
        NamaFurnitur : STRING
        TotalFurnitur : INTEGER

    TYPE PenggunaanKelas:
        NamaDosen : STRING
        NamaMataKuliah : STRING
        JadwalMasuk : REAL
        JadwalSelesai : REAL
        JumlahMahasiswa : INTEGER
        FurniturDigunakan[100] : ARRAY OF INTEGER
        StatusKelas : INTEGER

    data1[100] : ARRAY OF Furnitur
    data2[100] : ARRAY OF PenggunaanKelas

    TotalRuangan : INTEGER
    JumlahFurnitur : INTEGER
    JumlahKelas : INTEGER
    pilihan : STRING
    cari : STRING
    hasil : INTEGER
    indeksKelas : INTEGER
    file : FILE

    JumlahFurnitur <- 0
    JumlahKelas <- 0

## Fungsi Input Angka

FUNCTION InputAngka(pesan, min, max)

    REPEAT
        OUTPUT pesan
        INPUT angka

        IF input bukan angka THEN
            OUTPUT "Input harus berupa angka!"
            bersihkan input
            angka <- min - 1

        ELSE IF angka < min OR angka > max THEN
            OUTPUT "Input harus antara min sampai max!"
        ENDIF

    UNTIL angka >= min AND angka <= max

    RETURN angka

END FUNCTION

## Fungsi Sorting Furnitur(Bubble Sort)

PROCEDURE SortingFurnitur(data1, JumlahFurnitur)

    FOR i <- 0 TO JumlahFurnitur - 2 DO

        FOR j <- 0 TO JumlahFurnitur - i - 2 DO

            IF NamaFurnitur[j] > NamaFurnitur[j+1] THEN

                temp <- data1[j]
                data1[j] <- data1[j+1]
                data1[j+1] <- temp

            ENDIF

        ENDFOR

    ENDFOR

    OUTPUT "Data furnitur berhasil diurutkan!"

END PROCEDURE

## Fungsi Searching Furnitur (Binary Searching)

FUNCTION SearchingFurnitur(data1, JumlahFurnitur, cari)

    kiri <- 0
    kanan <- JumlahFurnitur - 1

    WHILE kiri <= kanan DO

        tengah <- (kiri + kanan) DIV 2

        IF NamaFurnitur[tengah] = cari THEN

            RETURN tengah

        ELSE IF NamaFurnitur[tengah] < cari THEN

            kiri <- tengah + 1

        ELSE

            kanan <- tengah - 1

        ENDIF

    ENDWHILE

    RETURN -1

END FUNCTION

## Fungsi Cek Ketersediaan Furnitur

FUNCTION CekKetersediaanFurnitur(data1, Kebutuhan, JumlahFurnitur)

    cukup <- 1

    FOR i <- 0 TO JumlahFurnitur - 1 DO

        IF Kebutuhan[i] > TotalFurnitur[i] THEN

            OUTPUT "Furnitur tidak mencukupi!"
            OUTPUT "Nama furnitur"
            OUTPUT "Stok tersedia"
            OUTPUT "Kebutuhan kelas"

            cukup <- 0

        ENDIF

    ENDFOR

    IF cukup = 1 THEN

        OUTPUT "Furnitur mencukupi untuk penggunaan kelas!"

    ELSE

        OUTPUT "Jadwal kelas tidak dapat disetujui!"

    ENDIF

    RETURN cukup

END FUNCTION

## Fungsi Peminjaman Furnitur

PROCEDURE PinjamFurnitur(data1, data2, JumlahFurnitur, indeksKelas)

    FOR i <- 0 TO JumlahFurnitur - 1 DO

        TotalFurnitur[i] <-
            TotalFurnitur[i] - FurniturDigunakan[indeksKelas][i]

    ENDFOR

    OUTPUT "Furnitur berhasil dipinjam!"

END PROCEDURE

## Fungsi Pengembalian Furnitur

PROCEDURE KembalikanFurnitur(data1, data2, JumlahFurnitur, indeksKelas)

    IF StatusKelas[indeksKelas] != 1 THEN

        OUTPUT "Kelas belum memiliki peminjaman aktif!"
        RETURN

    ENDIF

    FOR i <- 0 TO JumlahFurnitur - 1 DO

        TotalFurnitur[i] <-
            TotalFurnitur[i] + FurniturDigunakan[indeksKelas][i]

        FurniturDigunakan[indeksKelas][i] <- 0

    ENDFOR

    StatusKelas[indeksKelas] <- 0

    OUTPUT "Furnitur berhasil dikembalikan!"

END PROCEDURE