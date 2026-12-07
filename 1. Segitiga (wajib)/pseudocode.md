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

PROSEDUR cetakSegitiga(IN s : Segitiga)
DEKLARASI
    i, j : integer
ALGORITMA
    UNTUK i = 1 SAMPAI s.tinggi LAKUKAN
        UNTUK j = 1 SAMPAI s.tinggi - i LAKUKAN
            TAMPILKAN " "
        AKHIR UNTUK

        UNTUK j = 1 SAMPAI hitungJumlahKarakter(i) LAKUKAN
            TAMPILKAN s.karakter
        AKHIR UNTUK

        TAMPILKAN baris baru
    AKHIR UNTUK
AKHIR PROSEDUR

PROGRAM UTAMA
DEKLARASI
    s : Segitiga
ALGORITMA
    s = inputSegitiga()
    PANGGIL cetakSegitiga(s)
AKHIR PROGRAM UTAMA
```
