# Pseudocode Program Persegi Panjang

```text
KONSTANTA
    MAX_N = 10000

TIPE DATA
    PersegiPanjang = RECORD
        id : integer   // nomor urut input (1..N)
        a  : integer   // sisi terpendek
        b  : integer   // sisi terpanjang
    END RECORD

PROSEDUR inputPersegiPanjang(IN/OUT daftar : array of PersegiPanjang, n : integer)
DEKLARASI
    i, x1, y1, x2, y2, w, h : integer
ALGORITMA
    UNTUK i = 0 SAMPAI n - 1 LAKUKAN
        INPUT x1, y1, x2, y2
        w = |x2 - x1|
        h = |y2 - y1|
        daftar[i].id = i + 1
        daftar[i].a  = min(w, h)
        daftar[i].b  = max(w, h)
        JIKA n <= 50 MAKA
            TAMPILKAN hasil normalisasi R(i + 1) -> (a, b)
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR

FUNGSI apakahKomparabel(p : PersegiPanjang, q : PersegiPanjang) -> boolean
ALGORITMA
    KEMBALIKAN (p.a <= q.a DAN p.b <= q.b) ATAU (q.a <= p.a DAN q.b <= p.b)
AKHIR FUNGSI

FUNGSI prosesPasanganKeStream(IN/OUT out : stream, daftar : array of PersegiPanjang, n : integer, tampilDetail : boolean) -> integer (long long)
DEKLARASI
    tidakKomparabel : integer (long long)
    i, j            : integer
    komparabel      : boolean
ALGORITMA
    tidakKomparabel = 0
    UNTUK i = 0 SAMPAI n - 2 LAKUKAN
        UNTUK j = i + 1 SAMPAI n - 1 LAKUKAN
            komparabel = apakahKomparabel(daftar[i], daftar[j])
            JIKA TIDAK komparabel MAKA
                tidakKomparabel = tidakKomparabel + 1
            AKHIR JIKA

            JIKA tampilDetail MAKA
                TULIS KE out: pasangan R(daftar[i].id) vs R(daftar[j].id) dan statusnya
            AKHIR JIKA
        AKHIR UNTUK
    AKHIR UNTUK
    KEMBALIKAN tidakKomparabel
AKHIR FUNGSI

FUNGSI hitungTidakKomparabel(daftar : array of PersegiPanjang, n : integer) -> integer (long long)
ALGORITMA
    KEMBALIKAN prosesPasanganKeStream(layar, daftar, n, n <= 50)
AKHIR FUNGSI

PROSEDUR simpanHasilKeFile(daftar : array of PersegiPanjang, n : integer, hasil : integer)
DEKLARASI
    file : ofstream
    i    : integer
ALGORITMA
    BUKA file "hasil_persegi_panjang.txt"
    JIKA file gagal dibuka MAKA
        TAMPILKAN "Gagal menyimpan hasil ke file."
        KEMBALI
    AKHIR JIKA

    JIKA n <= 50 MAKA
        UNTUK i = 0 SAMPAI n - 1 LAKUKAN
            TULIS KE file: daftar[i].id, daftar[i].a, daftar[i].b
        AKHIR UNTUK
        PANGGIL prosesPasanganKeStream(file, daftar, n, true)
    AKHIR JIKA

    TULIS KE file: hasil
    TUTUP file
    TAMPILKAN "Hasil berhasil disimpan ke file: hasil_persegi_panjang.txt"
AKHIR PROSEDUR

PROGRAM UTAMA
DEKLARASI
    n      : integer
    daftar : array[MAX_N] of PersegiPanjang
    hasil  : integer (long long)
ALGORITMA
    INPUT n
    JIKA n < 1 ATAU n > MAX_N MAKA
        SELESAI
    AKHIR JIKA

    PANGGIL inputPersegiPanjang(daftar, n)
    hasil = hitungTidakKomparabel(daftar, n)
    TAMPILKAN hasil
    PANGGIL simpanHasilKeFile(daftar, n, hasil)
AKHIR PROGRAM UTAMA
```
