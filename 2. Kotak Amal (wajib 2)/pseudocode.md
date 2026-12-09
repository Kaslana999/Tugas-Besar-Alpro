# Pseudocode Program Kotak Amal

```text
KONSTANTA
    MAX_DONATUR = 100

TIPE DATA
    Donatur = RECORD
        nama    : string
        alamat  : string
        nominal : integer (long long)
    END RECORD

FUNGSI login() -> boolean
DEKLARASI
    username, password : string
ALGORITMA
    INPUT username, password
    JIKA username == "masjid" DAN password == "berkahberkah" MAKA
        TAMPILKAN "Login berhasil!"
        KEMBALIKAN true
    LAINNYA
        TAMPILKAN "Username atau password salah. Program berhenti."
        KEMBALIKAN false
    AKHIR JIKA
AKHIR FUNGSI

FUNGSI inputTanggal() -> string
DEKLARASI
    tanggal : string
ALGORITMA
    INPUT tanggal
    KEMBALIKAN tanggal
AKHIR FUNGSI

FUNGSI cariDonatur(daftar : array of Donatur, jumlah : integer, nama : string, alamat : string) -> integer
DEKLARASI
    i : integer
ALGORITMA
    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA daftar[i].nama == nama DAN daftar[i].alamat == alamat MAKA
            KEMBALIKAN i
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN -1
AKHIR FUNGSI

PROSEDUR inputDataDonatur(IN/OUT daftar : array of Donatur, IN/OUT jumlah : integer)
DEKLARASI
    pilihan       : char
    nama, alamat  : string
    nominal       : integer (long long)
    idx           : integer
ALGORITMA
    ULANGI TERUS
        INPUT pilihan   // (y/t)
        JIKA pilihan != 'y' DAN pilihan != 'Y' MAKA
            KELUAR DARI LOOP
        AKHIR JIKA

        JIKA jumlah >= MAX_DONATUR MAKA
            TAMPILKAN "Kapasitas data donatur penuh."
            KELUAR DARI LOOP
        AKHIR JIKA

        INPUT nama, alamat, nominal
        idx = cariDonatur(daftar, jumlah, nama, alamat)

        JIKA idx != -1 MAKA
            daftar[idx].nominal = daftar[idx].nominal + nominal
        LAINNYA
            daftar[jumlah].nama    = nama
            daftar[jumlah].alamat  = alamat
            daftar[jumlah].nominal = nominal
            jumlah = jumlah + 1
        AKHIR JIKA

        TAMPILKAN "Data berhasil disimpan"
    AKHIR ULANGI
AKHIR PROSEDUR

PROSEDUR urutkanDonatur(IN/OUT daftar : array of Donatur, jumlah : integer)
DEKLARASI
    i, j : integer
    temp : Donatur
ALGORITMA
    UNTUK i = 0 SAMPAI jumlah - 2 LAKUKAN
        UNTUK j = 0 SAMPAI jumlah - i - 2 LAKUKAN
            JIKA daftar[j].nominal < daftar[j + 1].nominal MAKA
                temp          = daftar[j]
                daftar[j]     = daftar[j + 1]
                daftar[j + 1] = temp
            AKHIR JIKA
        AKHIR UNTUK
    AKHIR UNTUK
AKHIR PROSEDUR

FUNGSI formatRupiah(angka : integer) -> string
DEKLARASI
    s, hasil : string
    hitung, i : integer
ALGORITMA
    s = konversiKeString(angka)
    hasil = ""
    hitung = 0
    UNTUK i = panjang(s) - 1 TURUN KE 0 LAKUKAN
        hasil = s[i] + hasil
        hitung = hitung + 1
        JIKA hitung MOD 3 == 0 DAN i != 0 MAKA
            hasil = "." + hasil
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN "Rp" + hasil
AKHIR FUNGSI

PROSEDUR tampilkanLaporan(IN/OUT daftar : array of Donatur, jumlah : integer, tanggal : string)
DEKLARASI
    total : integer (long long)
    i     : integer
ALGORITMA
    JIKA jumlah == 0 MAKA
        TAMPILKAN "Belum ada data donatur yang diinputkan."
        TAMPILKAN total infak tanggal = Rp0, donasi 25% = Rp0
        KEMBALI
    AKHIR JIKA

    PANGGIL urutkanDonatur(daftar, jumlah)

    total = 0
    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        total = total + daftar[i].nominal
    AKHIR UNTUK

    TAMPILKAN daftar[0].nama, daftar[0].alamat, formatRupiah(daftar[0].nominal)
    TAMPILKAN tanggal, formatRupiah(total)
    JIKA total MOD 4 == 0 MAKA
        TAMPILKAN formatRupiah(total DIV 4)
    LAINNYA
        TAMPILKAN formatRupiah(total DIV 4) + "," + ((total MOD 4) * 25)
    AKHIR JIKA

    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        TAMPILKAN (i + 1), daftar[i].nama, daftar[i].alamat, formatRupiah(daftar[i].nominal)
    AKHIR UNTUK
AKHIR PROSEDUR

PROGRAM UTAMA
DEKLARASI
    daftar  : array[MAX_DONATUR] of Donatur
    jumlah  : integer
    tanggal : string
ALGORITMA
    JIKA TIDAK login() MAKA
        SELESAI
    AKHIR JIKA

    jumlah  = 0
    tanggal = inputTanggal()
    PANGGIL inputDataDonatur(daftar, jumlah)
    PANGGIL tampilkanLaporan(daftar, jumlah, tanggal)
AKHIR PROGRAM UTAMA
```
