# Pseudocode Program Persegi Panjang

```text
KONSTANTA
    MAX_COORD = 10001

TIPE DATA
    PersegiPanjang = RECORD
        a : integer   // sisi terpendek
        b : integer   // sisi terpanjang
    END RECORD

KELAS FenwickTree
    bit : array of integer
    n   : integer

    KONSTRUKTOR FenwickTree(size : integer)
        n = size
        bit = array berukuran (size + 1) bernilai 0
    AKHIR KONSTRUKTOR

    PROSEDUR tambah(idx : integer, val : integer)
        SELAMA idx <= n LAKUKAN
            bit[idx] = bit[idx] + val
            idx = idx + (idx AND -idx)
        AKHIR SELAMA
    AKHIR PROSEDUR

    FUNGSI jumlahPrefix(idx : integer) -> integer
        sum = 0
        SELAMA idx > 0 LAKUKAN
            sum = sum + bit[idx]
            idx = idx - (idx AND -idx)
        AKHIR SELAMA
        KEMBALIKAN sum
    AKHIR FUNGSI
AKHIR KELAS

FUNGSI bandingkan(p : PersegiPanjang, q : PersegiPanjang) -> boolean
    JIKA p.a != q.a MAKA
        KEMBALIKAN p.a < q.a
    AKHIR JIKA
    KEMBALIKAN p.b < q.b
AKHIR FUNGSI

PROGRAM UTAMA
DEKLARASI
    n, i, j, k          : integer
    x1, y1, x2, y2      : integer
    w, h                : integer
    daftar              : array of PersegiPanjang
    bit                 : FenwickTree
    tidakKomparabel     : integer (long long)
    totalTerpasang      : integer
    leqB                : integer
ALGORITMA
    INPUT n
    UNTUK i = 0 SAMPAI n - 1 LAKUKAN
        INPUT x1, y1, x2, y2
        w = |x2 - x1|
        h = |y2 - y1|
        daftar[i].a = min(w, h)
        daftar[i].b = max(w, h)
    AKHIR UNTUK

    URUTKAN daftar menggunakan fungsi bandingkan

    bit = FenwickTree(MAX_COORD)
    tidakKomparabel = 0
    totalTerpasang  = 0
    i = 0

    SELAMA i < n LAKUKAN
        j = i
        SELAMA j < n DAN daftar[j].a == daftar[i].a LAKUKAN
            leqB = bit.jumlahPrefix(daftar[j].b + 1)
            tidakKomparabel = tidakKomparabel + (totalTerpasang - leqB)
            j = j + 1
        AKHIR SELAMA

        UNTUK k = i SAMPAI j - 1 LAKUKAN
            PANGGIL bit.tambah(daftar[k].b + 1, 1)
            totalTerpasang = totalTerpasang + 1
        AKHIR UNTUK

        i = j
    AKHIR SELAMA

    TAMPILKAN tidakKomparabel
AKHIR PROGRAM UTAMA
```
