# Pseudocode Program Segitiga

```text
TIPE DATA
    Segitiga = RECORD
        tinggi   : integer
        karakter : char
    END RECORD

FUNGSI inputSegitiga() -> Segitiga
DEKLARASI
    s : Segitiga
ALGORITMA
    TAMPILKAN "Masukkan bilangan bulat: "
    INPUT s.tinggi

    TAMPILKAN "Masukkan karakter: "
    INPUT s.karakter

    KEMBALIKAN s
AKHIR FUNGSI

FUNGSI hitungJumlahKarakter(baris : integer) -> integer
ALGORITMA
    KEMBALIKAN 2 * baris - 1
AKHIR FUNGSI

PROSEDUR cetakSegitigaKeStream(IN/OUT out : stream, IN s : Segitiga)
DEKLARASI
    i, j : integer
ALGORITMA
    UNTUK i = 1 SAMPAI s.tinggi LAKUKAN
        UNTUK j = 1 SAMPAI s.tinggi - i LAKUKAN
            TULIS KE out: " "
        AKHIR UNTUK

        UNTUK j = 1 SAMPAI hitungJumlahKarakter(i) LAKUKAN
            TULIS KE out: s.karakter
        AKHIR UNTUK

        TULIS KE out: baris baru
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR cetakSegitiga(IN s : Segitiga)
ALGORITMA
    PANGGIL cetakSegitigaKeStream(layar, s)
AKHIR PROSEDUR

PROSEDUR simpanSegitigaKeFile(IN s : Segitiga)
DEKLARASI
    file : ofstream
ALGORITMA
    BUKA file "hasil_segitiga.txt"
    JIKA file gagal dibuka MAKA
        TAMPILKAN "Gagal menyimpan hasil ke file."
        KEMBALI
    AKHIR JIKA

    PANGGIL cetakSegitigaKeStream(file, s)
    TUTUP file
    TAMPILKAN "Hasil segitiga berhasil disimpan ke file: hasil_segitiga.txt"
AKHIR PROSEDUR

PROGRAM UTAMA
DEKLARASI
    s : Segitiga
ALGORITMA
    s = inputSegitiga()
    PANGGIL cetakSegitiga(s)
    PANGGIL simpanSegitigaKeFile(s)
AKHIR PROGRAM UTAMA
```
