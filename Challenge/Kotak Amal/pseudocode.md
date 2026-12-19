# Pseudocode Program Manajemen Kotak Amal

Pseudocode ini disusun agar sesuai sepenuhnya dengan logika, struktur data, validasi, dan alur pada program C++ **Manajemen Kotak Amal / Infaq Masjid**.

```text
PROGRAM Manajemen_Kotak_Amal

// ===================== KONSTANTA =====================
KONSTANTA MAX_DONATUR = 100
KONSTANTA MAX_HARI = 60
KONSTANTA MAX_TRANSAKSI_HARI = 100
KONSTANTA MAX_TRANSAKSI_DONATUR = 60
KONSTANTA MAX_RIWAYAT_TANGGAL = 60
KONSTANTA MAX_BONUS_DONATUR = 50
KONSTANTA MAX_PENERIMA_BONUS = 50
KONSTANTA BONUS_NAMA_TERBALIK_X1000 = 1000000      // 1.000 poin dalam skala x1000
KONSTANTA MAX_NOMINAL_INPUT = 999999999999999

// ===================== STRUKTUR DATA =====================
STRUKTUR Tanggal
    hari, bulan, tahun : Bilangan Bulat
AKHIR STRUKTUR

STRUKTUR RiwayatTransaksi
    tanggal : Teks
    nominal, poinDasarX1000, bonusKembarX1000 : Bilangan Bulat Besar
    tanggalKembar : Boolean
AKHIR STRUKTUR

STRUKTUR RiwayatBonus
    tanggal, keterangan : Teks
    poinBonusX1000 : Bilangan Bulat Besar
AKHIR STRUKTUR

STRUKTUR Donatur
    nama, alamat : Teks
    nominal, poinDasarX1000, bonusKembarX1000 : Bilangan Bulat Besar
    bonusNamaTerbalikX1000, totalPoinX1000 : Bilangan Bulat Besar
    riwayatTanggal[MAX_RIWAYAT_TANGGAL] : Teks
    jumlahTanggal : Bilangan Bulat
    riwayatTransaksi[MAX_TRANSAKSI_DONATUR] : RiwayatTransaksi
    jumlahTransaksi : Bilangan Bulat
    riwayatBonus[MAX_BONUS_DONATUR] : RiwayatBonus
    jumlahBonus : Bilangan Bulat
AKHIR STRUKTUR

STRUKTUR Transaksi
    nama, alamat : Teks
    nominal, poinDasarX1000, bonusKembarX1000 : Bilangan Bulat Besar
    tanggalKembar : Boolean
AKHIR STRUKTUR

STRUKTUR PenerimaBonus
    namaKey, alamatKey, nama, alamat : Teks
AKHIR STRUKTUR

STRUKTUR DataHarian
    tanggal : Tanggal
    tanggalStr : Teks
    tanggalKembar : Boolean
    transaksi[MAX_TRANSAKSI_HARI] : Transaksi
    jumlahTransaksi : Bilangan Bulat
    penerimaSudahBonus[MAX_PENERIMA_BONUS] : PenerimaBonus
    jumlahPenerimaBonus : Bilangan Bulat
    totalNominal, totalPoinDasarX1000 : Bilangan Bulat Besar
    totalBonusKembarX1000, totalBonusNamaTerbalikX1000 : Bilangan Bulat Besar
    totalPoinX1000 : Bilangan Bulat Besar
AKHIR STRUKTUR

// ===================== FUNGSI BANTU TANGGAL =====================
FUNGSI jumlahHariBulan(bulan : Bilangan Bulat) -> Bilangan Bulat
    JIKA bulan == 2 MAKA
        KEMBALIKAN 28
    AKHIR JIKA
    KEMBALIKAN 30
AKHIR FUNGSI

FUNGSI isTanggalKembar(t : Tanggal) -> Boolean
    KEMBALIKAN (t.hari == t.bulan)
AKHIR FUNGSI

FUNGSI validasiTanggal(teks : Teks, REF hasil : Tanggal, REF pesanError : Teks) -> Boolean
    JIKA panjang(teks) != 10 ATAU teks[2] != '-' ATAU teks[5] != '-' MAKA
        pesanError = "Format harus DD-MM-YYYY"
        KEMBALIKAN SALAH
    AKHIR JIKA

    UNTUK i = 0 SAMPAI 9
        JIKA i == 2 ATAU i == 5 MAKA LANJUTKAN
        JIKA teks[i] bukan digit (0..9) MAKA
            pesanError = "Tanggal, bulan, dan tahun harus berupa angka"
            KEMBALIKAN SALAH
        AKHIR JIKA
    AKHIR UNTUK

    hari  = ubahKeAngka(teks[0..1])
    bulan = ubahKeAngka(teks[3..4])
    tahun = ubahKeAngka(teks[6..9])

    JIKA tahun < 1 MAKA
        pesanError = "Tahun tidak valid (minimal 0001)"
        KEMBALIKAN SALAH
    AKHIR JIKA

    JIKA bulan < 1 ATAU bulan > 12 MAKA
        pesanError = "Bulan tidak valid (01..12)"
        KEMBALIKAN SALAH
    AKHIR JIKA

    batasHari = jumlahHariBulan(bulan)
    JIKA hari < 1 ATAU hari > batasHari MAKA
        pesanError = "Hari melebihi batas bulan"
        KEMBALIKAN SALAH
    AKHIR JIKA

    hasil = {hari, bulan, tahun}
    KEMBALIKAN BENAR
AKHIR FUNGSI

FUNGSI tanggalBerikutnya(t : Tanggal) -> Tanggal
    lanjut = t
    batasHari = jumlahHariBulan(lanjut.bulan)
    lanjut.hari = lanjut.hari + 1
    JIKA lanjut.hari > batasHari MAKA
        lanjut.hari = 1
        lanjut.bulan = lanjut.bulan + 1
        JIKA lanjut.bulan > 12 MAKA
            lanjut.bulan = 1
            lanjut.tahun = lanjut.tahun + 1
        AKHIR JIKA
    AKHIR JIKA
    KEMBALIKAN lanjut
AKHIR FUNGSI

// ===================== FUNGSI LOGIN & INPUT =====================
FUNGSI login() -> Boolean
    TAMPILKAN "LOGIN PENGELOLA KOTAK AMAL"
    INPUT username, password
    JIKA username == "masjid" DAN password == "berkahberkah" MAKA
        TAMPILKAN "Login berhasil!"
        KEMBALIKAN BENAR
    SELAIN ITU
        TAMPILKAN "Username atau password salah. Program berhenti."
        KEMBALIKAN SALAH
    AKHIR JIKA
AKHIR FUNGSI

FUNGSI inputTanggal() -> Tanggal
    t = {1, 1, 2027}
    SELAMA BENAR
        TAMPILKAN "Input tanggal infaq kotak amal (DD-MM-YYYY): "
        INPUT input (per baris)
        JIKA input selesai (EOF) MAKA
            KEMBALIKAN t
        AKHIR JIKA
        input = trimSpasi(input)
        JIKA validasiTanggal(input, t, pesanError) == BENAR MAKA
            KEMBALIKAN t
        AKHIR JIKA
        TAMPILKAN "Tanggal tidak valid! " + pesanError
    AKHIR SELAMA
AKHIR FUNGSI

FUNGSI inputTeksWajib(pesan : Teks) -> Teks
    SELAMA BENAR
        TAMPILKAN pesan
        INPUT teks (per baris)
        JIKA teks selesai (EOF) MAKA
            KEMBALIKAN ""
        AKHIR JIKA
        teks = trimSpasi(teks)
        JIKA teks tidak kosong MAKA
            KEMBALIKAN teks
        AKHIR JIKA
        TAMPILKAN "Input tidak boleh kosong. Silakan ulangi."
    AKHIR SELAMA
AKHIR FUNGSI

FUNGSI inputYaTidak(pesan : Teks) -> Boolean
    SELAMA BENAR
        TAMPILKAN pesan
        INPUT input (per baris)
        JIKA input selesai (EOF) MAKA
            KEMBALIKAN SALAH
        AKHIR JIKA
        input = trimSpasi(input)
        JIKA input == "y" ATAU input == "Y" MAKA
            KEMBALIKAN BENAR
        AKHIR JIKA
        JIKA input == "t" ATAU input == "T" MAKA
            KEMBALIKAN SALAH
        AKHIR JIKA
        TAMPILKAN "Pilihan tidak valid. Masukkan 'y' atau 't'."
    AKHIR SELAMA
AKHIR FUNGSI

FUNGSI inputNominal() -> Bilangan Bulat Besar
    SELAMA BENAR
        TAMPILKAN "Nominal : "
        INPUT input (per baris)
        JIKA input selesai (EOF) MAKA
            KEMBALIKAN -1
        AKHIR JIKA
        input = trimSpasi(input)
        JIKA input kosong ATAU mengandung karakter non-digit ATAU panjang(input) > 15 MAKA
            TAMPILKAN pesan error validasi nominal
            LANJUTKAN
        AKHIR JIKA
        nominal = ubahKeBilanganBesar(input)
        JIKA nominal <= 0 ATAU nominal > MAX_NOMINAL_INPUT MAKA
            TAMPILKAN "Nominal infak harus lebih besar dari Rp0."
            LANJUTKAN
        AKHIR JIKA
        KEMBALIKAN nominal
    AKHIR SELAMA
AKHIR FUNGSI

FUNGSI inputPilihanMenu(pesan : Teks, minPilihan, maxPilihan : Bilangan Bulat) -> Bilangan Bulat
    SELAMA BENAR
        TAMPILKAN pesan
        INPUT input (per baris)
        JIKA input selesai (EOF) MAKA
            KEMBALIKAN 0
        AKHIR JIKA
        input = trimSpasi(input)
        JIKA input valid berupa angka DAN panjang(input) <= 9 MAKA
            pilihan = ubahKeAngka(input)
            JIKA pilihan >= minPilihan DAN pilihan <= maxPilihan MAKA
                KEMBALIKAN pilihan
            AKHIR JIKA
        AKHIR JIKA
        TAMPILKAN pesan error rentang pilihan
    AKHIR SELAMA
AKHIR FUNGSI

// ===================== POIN, DONATUR & BONUS =====================
FUNGSI cariDonatur(daftar[], jumlah, nama, alamat) -> Bilangan Bulat
    namaBesar = keHurufBesar(nama)
    alamatBesar = keHurufBesar(alamat)
    UNTUK i = 0 SAMPAI jumlah - 1
        JIKA keHurufBesar(daftar[i].nama) == namaBesar DAN keHurufBesar(daftar[i].alamat) == alamatBesar MAKA
            KEMBALIKAN i
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN -1
AKHIR FUNGSI

PROSEDUR catatKeDaftarDonatur(REF daftar[], REF jumlah, tanggalStr, nama, alamat, nominal, poinDasarX1000, bonusKembarX1000, tanggalKembar)
    idx = cariDonatur(daftar, jumlah, nama, alamat)
    JIKA idx == -1 MAKA
        JIKA jumlah >= MAX_DONATUR MAKA KEMBALI
        idx = jumlah
        Inisialisasi daftar[idx] dengan nama & alamat (semua nilai awal 0)
        jumlah = jumlah + 1
    AKHIR JIKA

    daftar[idx].nominal += nominal
    daftar[idx].poinDasarX1000 += poinDasarX1000
    daftar[idx].bonusKembarX1000 += bonusKembarX1000
    daftar[idx].totalPoinX1000 += (poinDasarX1000 + bonusKembarX1000)

    JIKA tanggalStr belum ada di riwayatTanggal DAN jumlahTanggal < MAX_RIWAYAT_TANGGAL MAKA
        Tambahkan tanggalStr ke riwayatTanggal
    AKHIR JIKA

    JIKA jumlahTransaksi < MAX_TRANSAKSI_DONATUR MAKA
        Tambahkan {tanggalStr, nominal, poinDasarX1000, bonusKembarX1000, tanggalKembar} ke riwayatTransaksi
    AKHIR JIKA

    JIKA bonusKembarX1000 > 0 DAN jumlahBonus < MAX_BONUS_DONATUR MAKA
        Tambahkan {tanggalStr, "Bonus poin ganda tanggal kembar", bonusKembarX1000} ke riwayatBonus
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR periksaBonusNamaTerbalik(REF hari, REF daftarKeseluruhan[], jumlahDonatur, tampilkanNotif)
    JIKA hari.tanggalKembar == SALAH MAKA
        KEMBALI
    AKHIR JIKA

    UNTUK i = 0 SAMPAI hari.jumlahTransaksi - 1
        namaA = keHurufBesar(hari.transaksi[i].nama)
        alamatA = keHurufBesar(hari.transaksi[i].alamat)

        JIKA panjang(namaA) < 2 ATAU balikString(namaA) != namaA MAKA
            LANJUTKAN
        AKHIR JIKA

        JIKA (namaA, alamatA) sudah ada di hari.penerimaSudahBonus MAKA
            LANJUTKAN
        AKHIR JIKA

        JIKA hari.jumlahPenerimaBonus >= MAX_PENERIMA_BONUS MAKA
            KEMBALI
        AKHIR JIKA

        Simpan {namaA, alamatA, nama, alamat} ke hari.penerimaSudahBonus
        hari.jumlahPenerimaBonus = hari.jumlahPenerimaBonus + 1

        Cari donatur di daftarKeseluruhan; jika ditemukan:
            bonusNamaTerbalikX1000 += BONUS_NAMA_TERBALIK_X1000
            totalPoinX1000 += BONUS_NAMA_TERBALIK_X1000
            Tambahkan riwayat bonus "Bonus nama terbalik (palindrom)" (+1.000 poin)

        hari.totalBonusNamaTerbalikX1000 += BONUS_NAMA_TERBALIK_X1000
        hari.totalPoinX1000 += BONUS_NAMA_TERBALIK_X1000

        JIKA tampilkanNotif == BENAR MAKA
            TAMPILKAN "BONUS NAMA TERBALIK (PALINDROM)! +1.000 poin"
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR inputDataDonatur(REF hari, REF daftarKeseluruhan[], REF jumlahDonatur)
    SELAMA inputYaTidak("Apakah anda ingin menginputkan data donatur? (y/t): ") == BENAR
        JIKA hari.jumlahTransaksi >= MAX_TRANSAKSI_HARI MAKA
            TAMPILKAN "Kapasitas transaksi pada tanggal ini penuh."
            HENTIKAN LOOP
        AKHIR JIKA

        nama = inputTeksWajib("Nama    : ")
        JIKA nama kosong MAKA HENTIKAN LOOP
        alamat = inputTeksWajib("Alamat  : ")
        JIKA alamat kosong MAKA HENTIKAN LOOP

        JIKA cariDonatur(daftarKeseluruhan, jumlahDonatur, nama, alamat) == -1 DAN jumlahDonatur >= MAX_DONATUR MAKA
            TAMPILKAN "Kapasitas data donatur keseluruhan penuh."
            LANJUTKAN
        AKHIR JIKA

        nominal = inputNominal()
        JIKA nominal <= 0 MAKA HENTIKAN LOOP

        // 0,1% dari nominal = nominal / 1000 poin = nominal dalam skala x1000
        poinDasarX1000 = nominal
        JIKA hari.tanggalKembar == BENAR MAKA
            bonusKembarX1000 = poinDasarX1000
        SELAIN ITU
            bonusKembarX1000 = 0
        AKHIR JIKA

        Simpan transaksi ke hari.transaksi[hari.jumlahTransaksi]
        hari.jumlahTransaksi = hari.jumlahTransaksi + 1
        hari.totalNominal += nominal
        hari.totalPoinDasarX1000 += poinDasarX1000
        hari.totalBonusKembarX1000 += bonusKembarX1000
        hari.totalPoinX1000 += (poinDasarX1000 + bonusKembarX1000)

        PANGGIL catatKeDaftarDonatur(...)

        TAMPILKAN rincian poin dasar, bonus tanggal kembar (jika ada), dan total poin transaksi
        PANGGIL periksaBonusNamaTerbalik(hari, daftarKeseluruhan, jumlahDonatur, BENAR)
    AKHIR SELAMA
AKHIR PROSEDUR

// ===================== PENGURUTAN & LAPORAN =====================
PROSEDUR urutkanDonatur(REF daftar[], jumlah)
    // Bubble sort menurun berdasarkan nominal, lalu totalPoinX1000
    UNTUK i = 0 SAMPAI jumlah - 2
        UNTUK j = 0 SAMPAI jumlah - i - 2
            JIKA daftar[j].nominal < daftar[j + 1].nominal ATAU
                 (daftar[j].nominal == daftar[j + 1].nominal DAN
                  daftar[j].totalPoinX1000 < daftar[j + 1].totalPoinX1000) MAKA
                TUKAR daftar[j] DENGAN daftar[j + 1]
            AKHIR JIKA
        AKHIR UNTUK
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR simpanLaporanKeFile(semuaHari[], jumlahHari, daftarKeseluruhan[], jumlahDonatur)
    BUKA file "laporan_infaq.txt" untuk ditulis
    JIKA file gagal dibuka MAKA
        TAMPILKAN "Gagal menyimpan laporan ke file."
        KEMBALI
    AKHIR JIKA

    UNTUK i = 0 SAMPAI jumlahHari - 1
        Tulis laporan harian semuaHari[i] ke file (rekap -> urutkan -> ringkasan, donasi bencana 25%, poin, bonus palindrom, peringkat)
    AKHIR UNTUK
    Tulis laporan keseluruhan ke file (jumlah semua hari -> urutkan -> ringkasan, donasi bencana 25%, poin, peringkat, riwayat donatur)

    TUTUP file
    TAMPILKAN "Laporan berhasil disimpan ke file: laporan_infaq.txt"
AKHIR PROSEDUR

PROSEDUR tampilkanMenuLaporan(semuaHari[], jumlahHari, daftarKeseluruhan[], jumlahDonatur)
    SELAMA BENAR
        TAMPILKAN menu:
            1. Lihat Laporan Per Tanggal
            2. Lihat Laporan Keseluruhan
            3. Lihat Laporan Lengkap (Semua + Keseluruhan)
            4. Simpan Ulang Laporan ke laporan_infaq.txt
            0. Keluar
        pilihan = inputPilihanMenu("Pilih menu (0-4): ", 0, 4)

        JIKA pilihan == 0 MAKA
            TAMPILKAN "Terima kasih telah menggunakan Manajemen Kotak Amal."
            HENTIKAN LOOP
        SELAIN JIKA pilihan == 1 MAKA
            TAMPILKAN daftar tanggal tercatat (0 untuk kembali)
            idx = inputPilihanMenu("Nomor tanggal: ", 0, jumlahHari)
            JIKA idx > 0 MAKA
                Tulis laporan harian semuaHari[idx - 1] ke layar
            AKHIR JIKA
        SELAIN JIKA pilihan == 2 MAKA
            Tulis laporan keseluruhan ke layar
        SELAIN JIKA pilihan == 3 MAKA
            Tulis semua laporan harian + keseluruhan ke layar
            PANGGIL simpanLaporanKeFile(...)
        SELAIN JIKA pilihan == 4 MAKA
            PANGGIL simpanLaporanKeFile(...)
        AKHIR JIKA
    AKHIR SELAMA
AKHIR PROSEDUR

// ===================== PROGRAM UTAMA =====================
MULAI
    JIKA login() == SALAH MAKA
        SELESAI
    AKHIR JIKA

    DEKLARASI semuaHari[MAX_HARI] : DataHarian
    jumlahHari = 0
    DEKLARASI daftarKeseluruhan[MAX_DONATUR] : Donatur
    jumlahDonatur = 0

    tanggalSekarang = inputTanggal()

    SELAMA jumlahHari < MAX_HARI
        Inisialisasi semuaHari[jumlahHari] dengan tanggalSekarang
        Cek tanggalKembar = isTanggalKembar(tanggalSekarang)

        TAMPILKAN header tanggal (+ tanda tanggal kembar 2x jika berlaku)
        PANGGIL inputDataDonatur(semuaHari[jumlahHari], daftarKeseluruhan, jumlahDonatur)
        TAMPILKAN ringkasan transaksi, total infak, dan total poin hari ini

        jumlahHari = jumlahHari + 1

        JIKA jumlahHari >= MAX_HARI MAKA
            TAMPILKAN "Batas maksimum 60 hari telah tercapai."
            HENTIKAN LOOP
        AKHIR JIKA

        JIKA inputYaTidak("Apakah anda ingin melanjutkan ke tanggal berikutnya? (y/t): ") == SALAH MAKA
            HENTIKAN LOOP
        AKHIR JIKA

        tanggalLama = tanggalSekarang
        tanggalSekarang = tanggalBerikutnya(tanggalSekarang)
        TAMPILKAN perpindahan tanggal otomatis dari tanggalLama ke tanggalSekarang
    AKHIR SELAMA

    PANGGIL simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
    PANGGIL tampilkanMenuLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
SELESAI
```
