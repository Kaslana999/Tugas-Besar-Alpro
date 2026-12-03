# Pseudocode Program Segitiga

```text
PROGRAM UTAMA
DEKLARASI
    i, j, n : integer
    m       : char
ALGORITMA
    TAMPILKAN "Masukkan bilangan bulat: "
    INPUT n

    TAMPILKAN "Masukkan karakter: "
    INPUT m

    UNTUK i = 1 SAMPAI n LAKUKAN
        UNTUK j = 1 SAMPAI n - i LAKUKAN
            TAMPILKAN " "
        AKHIR UNTUK

        UNTUK j = 1 SAMPAI (2 * i - 1) LAKUKAN
            TAMPILKAN m
        AKHIR UNTUK

        TAMPILKAN baris baru
    AKHIR UNTUK
AKHIR PROGRAM UTAMA
```
