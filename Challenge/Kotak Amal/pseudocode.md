# Pseudocode Program Manajemen Kotak Amal

```text
KONSTANTA
    MAX_DONATUR                = 100
    MAX_HARI                   = 60
    MAX_TRANSAKSI_HARI         = 100
    MAX_TRANSAKSI_DONATUR      = 60
    MAX_RIWAYAT_TANGGAL        = 60
    MAX_BONUS_DONATUR          = 50
    MAX_PENERIMA_BONUS         = 50
    BONUS_NAMA_TERBALIK_X1000  = 1000 * 1000   // 1.000 poin dalam skala x1000
    MAX_NOMINAL_INPUT          = 999999999999999

TIPE DATA
    Tanggal = RECORD
        hari  : integer
        bulan : integer
        tahun : integer
    END RECORD

    RiwayatTransaksi = RECORD
        tanggal          : string
        nominal          : integer (long long)
        poinDasarX1000   : integer (long long)
        bonusKembarX1000 : integer (long long)
        tanggalKembar    : boolean
    END RECORD

    RiwayatBonus = RECORD
        tanggal        : string
        keterangan     : string
        poinBonusX1000 : integer (long long)
    END RECORD

    Donatur = RECORD
        nama                   : string
        alamat                 : string
        nominal                : integer (long long)
        poinDasarX1000         : integer (long long)
        bonusKembarX1000       : integer (long long)
        bonusNamaTerbalikX1000 : integer (long long)
        totalPoinX1000         : integer (long long)
        riwayatTanggal         : array[MAX_RIWAYAT_TANGGAL] of string
        jumlahTanggal          : integer
        riwayatTransaksi       : array[MAX_TRANSAKSI_DONATUR] of RiwayatTransaksi
        jumlahTransaksi        : integer
        riwayatBonus           : array[MAX_BONUS_DONATUR] of RiwayatBonus
        jumlahBonus            : integer
    END RECORD

    Transaksi = RECORD
        nama             : string
        alamat           : string
        nominal          : integer (long long)
        poinDasarX1000   : integer (long long)
        bonusKembarX1000 : integer (long long)
        tanggalKembar    : boolean
    END RECORD

    PenerimaBonus = RECORD
        namaKey   : string   // huruf besar
        alamatKey : string   // huruf besar
        nama      : string
        alamat    : string
    END RECORD

    DataHarian = RECORD
        tanggal                     : Tanggal
        tanggalStr                  : string
        tanggalKembar               : boolean
        transaksi                   : array[MAX_TRANSAKSI_HARI] of Transaksi
        jumlahTransaksi             : integer
        penerimaSudahBonus          : array[MAX_PENERIMA_BONUS] of PenerimaBonus
        jumlahPenerimaBonus         : integer
        totalNominal                : integer (long long)
        totalPoinDasarX1000         : integer (long long)
        totalBonusKembarX1000       : integer (long long)
        totalBonusNamaTerbalikX1000 : integer (long long)
        totalPoinX1000              : integer (long long)
    END RECORD

// ===================== FUNGSI BANTU FORMAT & TEKS =====================

PROSEDUR cetakGaris(simbol : char = '=', panjang : integer = 65, IN/OUT out : stream = layar)
ALGORITMA
    TULIS KE out: simbol diulang sebanyak panjang + baris baru
AKHIR PROSEDUR

FUNGSI isSpasi(c : char) -> boolean
ALGORITMA
    KEMBALIKAN (c == ' ' ATAU c == '\t' ATAU c == '\r' ATAU c == '\n')
AKHIR FUNGSI

FUNGSI isDigit(c : char) -> boolean
ALGORITMA
    KEMBALIKAN (c >= '0' DAN c <= '9')
AKHIR FUNGSI

FUNGSI trimSpasi(teks : string) -> string
DEKLARASI
    awal, akhir : integer
ALGORITMA
    awal = 0
    akhir = panjang(teks) - 1
    SELAMA awal <= akhir DAN isSpasi(teks[awal]) LAKUKAN
        awal = awal + 1
    AKHIR SELAMA
    SELAMA akhir >= awal DAN isSpasi(teks[akhir]) LAKUKAN
        akhir = akhir - 1
    AKHIR SELAMA
    JIKA awal > akhir MAKA
        KEMBALIKAN ""
    AKHIR JIKA
    KEMBALIKAN substring(teks, awal, akhir - awal + 1)
AKHIR FUNGSI

FUNGSI keHurufBesar(teks : string) -> string
DEKLARASI
    hasil : string
    i     : integer
ALGORITMA
    hasil = teks
    UNTUK i = 0 SAMPAI panjang(hasil) - 1 LAKUKAN
        JIKA hasil[i] >= 'a' DAN hasil[i] <= 'z' MAKA
            hasil[i] = ubahKeKapital(hasil[i])
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN hasil
AKHIR FUNGSI

FUNGSI balikString(teks : string) -> string
DEKLARASI
    hasil : string
    i     : integer
ALGORITMA
    hasil = ""
    UNTUK i = panjang(teks) - 1 TURUN KE 0 LAKUKAN
        hasil = hasil + teks[i]
    AKHIR UNTUK
    KEMBALIKAN hasil
AKHIR FUNGSI

FUNGSI duaDigit(angka : integer) -> string
ALGORITMA
    JIKA angka < 10 MAKA
        KEMBALIKAN "0" + konversiKeString(angka)
    AKHIR JIKA
    KEMBALIKAN konversiKeString(angka)
AKHIR FUNGSI

FUNGSI empatDigit(angka : integer) -> string
DEKLARASI
    s : string
ALGORITMA
    s = konversiKeString(angka)
    SELAMA panjang(s) < 4 LAKUKAN
        s = "0" + s
    AKHIR SELAMA
    KEMBALIKAN s
AKHIR FUNGSI

FUNGSI formatRibuan(angka : integer) -> string
DEKLARASI
    s, hasil  : string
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
    KEMBALIKAN hasil
AKHIR FUNGSI

FUNGSI formatRupiah(angka : integer) -> string
ALGORITMA
    KEMBALIKAN "Rp" + formatRibuan(angka)
AKHIR FUNGSI

FUNGSI formatPoin(poinX1000 : integer) -> string
DEKLARASI
    bagianBulat, bagianDesimal : integer
    desimal                    : string
ALGORITMA
    bagianBulat   = poinX1000 DIV 1000
    bagianDesimal = poinX1000 MOD 1000

    JIKA bagianDesimal == 0 MAKA
        KEMBALIKAN formatRibuan(bagianBulat)
    AKHIR JIKA

    desimal = konversiKeString(bagianDesimal)
    SELAMA panjang(desimal) < 3 LAKUKAN
        desimal = "0" + desimal
    AKHIR SELAMA
    SELAMA desimal tidak kosong DAN karakterTerakhir(desimal) == '0' LAKUKAN
        hapus karakter terakhir desimal
    AKHIR SELAMA

    KEMBALIKAN formatRibuan(bagianBulat) + "," + desimal
AKHIR FUNGSI

PROSEDUR tulisDonasiBencana(IN/OUT out : stream, total : integer)
ALGORITMA
    JIKA total MOD 4 == 0 MAKA
        TULIS KE out: "Adapun 25% dari infaq yaitu sebesar " + formatRupiah(total DIV 4)
    LAINNYA
        TULIS KE out: "Adapun 25% dari infaq yaitu sebesar " + formatRupiah(total DIV 4) + "," + ((total MOD 4) * 25)
    AKHIR JIKA
AKHIR PROSEDUR

// ===================== FUNGSI TANGGAL OTOMATIS =====================

FUNGSI jumlahHariBulan(bulan : integer) -> integer
ALGORITMA
    JIKA bulan == 2 MAKA
        KEMBALIKAN 28
    AKHIR JIKA
    KEMBALIKAN 30
AKHIR FUNGSI

FUNGSI formatTanggal(t : Tanggal) -> string
ALGORITMA
    KEMBALIKAN duaDigit(t.hari) + "-" + duaDigit(t.bulan) + "-" + empatDigit(t.tahun)
AKHIR FUNGSI

FUNGSI validasiTanggal(teks : string, OUT hasil : Tanggal, OUT pesanError : string) -> boolean
DEKLARASI
    i, hari, bulan, tahun, batasHari : integer
ALGORITMA
    JIKA panjang(teks) != 10 ATAU teks[2] != '-' ATAU teks[5] != '-' MAKA
        pesanError = "Format harus DD-MM-YYYY (contoh: 29-01-2027)."
        KEMBALIKAN false
    AKHIR JIKA

    UNTUK i = 0 SAMPAI 9 LAKUKAN
        JIKA i == 2 ATAU i == 5 MAKA
            LANJUTKAN
        AKHIR JIKA
        JIKA TIDAK isDigit(teks[i]) MAKA
            pesanError = "Tanggal, bulan, dan tahun harus berupa angka."
            KEMBALIKAN false
        AKHIR JIKA
    AKHIR UNTUK

    hari  = konversiKeInteger(substring(teks, 0, 2))
    bulan = konversiKeInteger(substring(teks, 3, 2))
    tahun = konversiKeInteger(substring(teks, 6, 4))

    JIKA tahun < 1 MAKA
        pesanError = "Tahun tidak valid (minimal 0001)."
        KEMBALIKAN false
    AKHIR JIKA

    JIKA bulan < 1 ATAU bulan > 12 MAKA
        pesanError = "Bulan tidak valid (harus 01 sampai 12)."
        KEMBALIKAN false
    AKHIR JIKA

    batasHari = jumlahHariBulan(bulan)
    JIKA hari < 1 ATAU hari > batasHari MAKA
        JIKA bulan == 2 MAKA
            pesanError = "Bulan Februari hanya memiliki 28 hari (01 sampai 28)."
        LAINNYA
            pesanError = "Bulan tersebut hanya memiliki 30 hari (01 sampai 30)."
        AKHIR JIKA
        KEMBALIKAN false
    AKHIR JIKA

    hasil.hari  = hari
    hasil.bulan = bulan
    hasil.tahun = tahun
    KEMBALIKAN true
AKHIR FUNGSI

FUNGSI tanggalBerikutnya(t : Tanggal) -> Tanggal
DEKLARASI
    lanjut    : Tanggal
    batasHari : integer
ALGORITMA
    lanjut = t
    batasHari = jumlahHariBulan(lanjut.bulan)

    lanjut.hari = lanjut.hari + 1
    JIKA lanjut.hari > batasHari MAKA
        lanjut.hari  = 1
        lanjut.bulan = lanjut.bulan + 1
        JIKA lanjut.bulan > 12 MAKA
            lanjut.bulan = 1
            lanjut.tahun = lanjut.tahun + 1
        AKHIR JIKA
    AKHIR JIKA

    KEMBALIKAN lanjut
AKHIR FUNGSI

FUNGSI isTanggalKembar(t : Tanggal) -> boolean
ALGORITMA
    KEMBALIKAN (t.hari == t.bulan)
AKHIR FUNGSI

// ===================== FUNGSI VALIDASI & INPUT =====================

FUNGSI login() -> boolean
DEKLARASI
    username, password : string
ALGORITMA
    INPUT username, password
    bersihkan sisa baris input

    JIKA username == "masjid" DAN password == "berkahberkah" MAKA
        TAMPILKAN "Login berhasil!"
        KEMBALIKAN true
    LAINNYA
        TAMPILKAN "Username atau password salah. Program berhenti."
        KEMBALIKAN false
    AKHIR JIKA
AKHIR FUNGSI

FUNGSI inputTanggal() -> Tanggal
DEKLARASI
    t                 : Tanggal
    input, pesanError : string
ALGORITMA
    t = {1, 1, 2027}
    ULANGI TERUS
        INPUT baris input   // DD-MM-YYYY
        JIKA input mencapai EOF MAKA
            TAMPILKAN "Input selesai."
            KEMBALIKAN t
        AKHIR JIKA

        input = trimSpasi(input)
        JIKA validasiTanggal(input, t, pesanError) MAKA
            KEMBALIKAN t
        AKHIR JIKA

        TAMPILKAN "Tanggal tidak valid! " + pesanError
    AKHIR ULANGI
AKHIR FUNGSI

FUNGSI inputTeksWajib(pesan : string) -> string
DEKLARASI
    teks : string
ALGORITMA
    ULANGI TERUS
        TAMPILKAN pesan
        INPUT baris teks
        JIKA input mencapai EOF MAKA
            KEMBALIKAN ""
        AKHIR JIKA

        teks = trimSpasi(teks)
        JIKA teks tidak kosong MAKA
            KEMBALIKAN teks
        AKHIR JIKA

        TAMPILKAN "Input tidak boleh kosong. Silakan ulangi."
    AKHIR ULANGI
AKHIR FUNGSI

FUNGSI inputYaTidak(pesan : string) -> boolean
DEKLARASI
    input : string
ALGORITMA
    ULANGI TERUS
        TAMPILKAN pesan
        INPUT baris input
        JIKA input mencapai EOF MAKA
            KEMBALIKAN false
        AKHIR JIKA

        input = trimSpasi(input)
        JIKA input == "y" ATAU input == "Y" MAKA
            KEMBALIKAN true
        AKHIR JIKA
        JIKA input == "t" ATAU input == "T" MAKA
            KEMBALIKAN false
        AKHIR JIKA

        TAMPILKAN "Pilihan tidak valid. Masukkan 'y' atau 't'."
    AKHIR ULANGI
AKHIR FUNGSI

FUNGSI inputNominal() -> integer
DEKLARASI
    input      : string
    semuaDigit : boolean
    i          : integer
    nominal    : integer (long long)
ALGORITMA
    ULANGI TERUS
        TAMPILKAN "Nominal : "
        INPUT baris input
        JIKA input mencapai EOF MAKA
            KEMBALIKAN -1
        AKHIR JIKA

        input = trimSpasi(input)
        JIKA input kosong MAKA
            TAMPILKAN "Nominal tidak boleh kosong."
            LANJUTKAN
        AKHIR JIKA

        semuaDigit = true
        UNTUK i = 0 SAMPAI panjang(input) - 1 LAKUKAN
            JIKA TIDAK isDigit(input[i]) MAKA
                semuaDigit = false
                KELUAR DARI LOOP
            AKHIR JIKA
        AKHIR UNTUK

        JIKA TIDAK semuaDigit MAKA
            TAMPILKAN "Nominal harus berupa angka bulat positif tanpa titik/spasi."
            LANJUTKAN
        AKHIR JIKA

        JIKA panjang(input) > 15 MAKA
            TAMPILKAN "Nominal terlalu besar."
            LANJUTKAN
        AKHIR JIKA

        nominal = konversiKeLongLong(input)
        JIKA nominal <= 0 ATAU nominal > MAX_NOMINAL_INPUT MAKA
            TAMPILKAN "Nominal infak harus lebih besar dari Rp0."
            LANJUTKAN
        AKHIR JIKA

        KEMBALIKAN nominal
    AKHIR ULANGI
AKHIR FUNGSI

FUNGSI inputPilihanMenu(pesan : string, minPilihan : integer, maxPilihan : integer) -> integer
DEKLARASI
    input      : string
    semuaDigit : boolean
    i, pilihan : integer
ALGORITMA
    ULANGI TERUS
        TAMPILKAN pesan
        INPUT baris input
        JIKA input mencapai EOF MAKA
            KEMBALIKAN 0
        AKHIR JIKA

        input = trimSpasi(input)
        JIKA input kosong MAKA
            TAMPILKAN "Pilihan tidak boleh kosong."
            LANJUTKAN
        AKHIR JIKA

        semuaDigit = true
        UNTUK i = 0 SAMPAI panjang(input) - 1 LAKUKAN
            JIKA TIDAK isDigit(input[i]) MAKA
                semuaDigit = false
                KELUAR DARI LOOP
            AKHIR JIKA
        AKHIR UNTUK

        JIKA TIDAK semuaDigit ATAU panjang(input) > 9 MAKA
            TAMPILKAN "Masukkan angka antara minPilihan sampai maxPilihan."
            LANJUTKAN
        AKHIR JIKA

        pilihan = konversiKeInteger(input)
        JIKA pilihan >= minPilihan DAN pilihan <= maxPilihan MAKA
            KEMBALIKAN pilihan
        AKHIR JIKA

        TAMPILKAN "Pilihan harus antara minPilihan sampai maxPilihan."
    AKHIR ULANGI
AKHIR FUNGSI

// ===================== FUNGSI POIN & BONUS NAMA TERBALIK =====================

FUNGSI hitungPoinDasarX1000(nominal : integer) -> integer
ALGORITMA
    // 0,1% dari nominal = nominal / 1000 poin = nominal dalam skala x1000
    KEMBALIKAN nominal
AKHIR FUNGSI

FUNGSI hitungBonusKembarX1000(poinDasarX1000 : integer, tanggalKembar : boolean) -> integer
ALGORITMA
    JIKA tanggalKembar MAKA
        KEMBALIKAN poinDasarX1000
    AKHIR JIKA
    KEMBALIKAN 0
AKHIR FUNGSI

FUNGSI sudahDapatPalindrom(hari : DataHarian, namaBesar : string, alamatBesar : string) -> boolean
DEKLARASI
    i : integer
ALGORITMA
    UNTUK i = 0 SAMPAI hari.jumlahPenerimaBonus - 1 LAKUKAN
        JIKA hari.penerimaSudahBonus[i].namaKey == namaBesar DAN
             hari.penerimaSudahBonus[i].alamatKey == alamatBesar MAKA
            KEMBALIKAN true
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN false
AKHIR FUNGSI

// ===================== FUNGSI PENGELOLAAN DATA DONATUR =====================

PROSEDUR initDonatur(OUT d : Donatur, nama : string, alamat : string)
ALGORITMA
    d.nama                   = nama
    d.alamat                 = alamat
    d.nominal                = 0
    d.poinDasarX1000         = 0
    d.bonusKembarX1000       = 0
    d.bonusNamaTerbalikX1000 = 0
    d.totalPoinX1000         = 0
    d.jumlahTanggal          = 0
    d.jumlahTransaksi        = 0
    d.jumlahBonus            = 0
AKHIR PROSEDUR

PROSEDUR initDataHarian(OUT hari : DataHarian, t : Tanggal)
ALGORITMA
    hari.tanggal                     = t
    hari.tanggalStr                  = formatTanggal(t)
    hari.tanggalKembar               = isTanggalKembar(t)
    hari.jumlahTransaksi             = 0
    hari.jumlahPenerimaBonus         = 0
    hari.totalNominal                = 0
    hari.totalPoinDasarX1000         = 0
    hari.totalBonusKembarX1000       = 0
    hari.totalBonusNamaTerbalikX1000 = 0
    hari.totalPoinX1000              = 0
AKHIR PROSEDUR

FUNGSI cariDonatur(daftar : array of Donatur, jumlah : integer, nama : string, alamat : string) -> integer
DEKLARASI
    namaBesar, alamatBesar : string
    i                      : integer
ALGORITMA
    namaBesar   = keHurufBesar(nama)
    alamatBesar = keHurufBesar(alamat)
    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA keHurufBesar(daftar[i].nama) == namaBesar DAN
             keHurufBesar(daftar[i].alamat) == alamatBesar MAKA
            KEMBALIKAN i
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN -1
AKHIR FUNGSI

FUNGSI sudahAdaTanggal(d : Donatur, tanggalStr : string) -> boolean
DEKLARASI
    i : integer
ALGORITMA
    UNTUK i = 0 SAMPAI d.jumlahTanggal - 1 LAKUKAN
        JIKA d.riwayatTanggal[i] == tanggalStr MAKA
            KEMBALIKAN true
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN false
AKHIR FUNGSI

PROSEDUR tambahRiwayatBonus(IN/OUT d : Donatur, tanggalStr : string, keterangan : string, poinBonusX1000 : integer)
ALGORITMA
    JIKA d.jumlahBonus < MAX_BONUS_DONATUR MAKA
        d.riwayatBonus[d.jumlahBonus].tanggal        = tanggalStr
        d.riwayatBonus[d.jumlahBonus].keterangan     = keterangan
        d.riwayatBonus[d.jumlahBonus].poinBonusX1000 = poinBonusX1000
        d.jumlahBonus = d.jumlahBonus + 1
    AKHIR JIKA
AKHIR PROSEDUR

FUNGSI catatKeDaftarDonatur(
    IN/OUT daftar : array of Donatur, IN/OUT jumlah : integer,
    tanggalStr : string, nama : string, alamat : string,
    nominal : integer, poinDasarX1000 : integer, bonusKembarX1000 : integer,
    tanggalKembar : boolean
) -> boolean
DEKLARASI
    idx : integer
ALGORITMA
    idx = cariDonatur(daftar, jumlah, nama, alamat)
    JIKA idx == -1 MAKA
        JIKA jumlah >= MAX_DONATUR MAKA
            KEMBALIKAN false
        AKHIR JIKA
        idx = jumlah
        PANGGIL initDonatur(daftar[idx], nama, alamat)
        jumlah = jumlah + 1
    AKHIR JIKA

    daftar[idx].nominal          = daftar[idx].nominal + nominal
    daftar[idx].poinDasarX1000   = daftar[idx].poinDasarX1000 + poinDasarX1000
    daftar[idx].bonusKembarX1000 = daftar[idx].bonusKembarX1000 + bonusKembarX1000
    daftar[idx].totalPoinX1000   = daftar[idx].totalPoinX1000 + poinDasarX1000 + bonusKembarX1000

    JIKA TIDAK sudahAdaTanggal(daftar[idx], tanggalStr) DAN daftar[idx].jumlahTanggal < MAX_RIWAYAT_TANGGAL MAKA
        daftar[idx].riwayatTanggal[daftar[idx].jumlahTanggal] = tanggalStr
        daftar[idx].jumlahTanggal = daftar[idx].jumlahTanggal + 1
    AKHIR JIKA

    JIKA daftar[idx].jumlahTransaksi < MAX_TRANSAKSI_DONATUR MAKA
        Simpan transaksi (tanggalStr, nominal, poinDasarX1000, bonusKembarX1000, tanggalKembar)
        ke daftar[idx].riwayatTransaksi[daftar[idx].jumlahTransaksi]
        daftar[idx].jumlahTransaksi = daftar[idx].jumlahTransaksi + 1
    AKHIR JIKA

    JIKA bonusKembarX1000 > 0 MAKA
        PANGGIL tambahRiwayatBonus(daftar[idx], tanggalStr, "Bonus poin ganda tanggal kembar", bonusKembarX1000)
    AKHIR JIKA

    KEMBALIKAN true
AKHIR FUNGSI

PROSEDUR tambahBonusNamaTerbalikKeDonatur(
    IN/OUT daftar : array of Donatur, jumlah : integer,
    tanggalStr : string, nama : string, alamat : string
)
DEKLARASI
    idx : integer
ALGORITMA
    idx = cariDonatur(daftar, jumlah, nama, alamat)
    JIKA idx != -1 MAKA
        daftar[idx].bonusNamaTerbalikX1000 = daftar[idx].bonusNamaTerbalikX1000 + BONUS_NAMA_TERBALIK_X1000
        daftar[idx].totalPoinX1000         = daftar[idx].totalPoinX1000 + BONUS_NAMA_TERBALIK_X1000
        PANGGIL tambahRiwayatBonus(daftar[idx], tanggalStr, "Bonus nama terbalik (palindrom)", BONUS_NAMA_TERBALIK_X1000)
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR periksaBonusNamaTerbalik(
    IN/OUT hari : DataHarian, IN/OUT daftarKeseluruhan : array of Donatur,
    jumlahDonatur : integer, tampilkanNotif : boolean
)
DEKLARASI
    i              : integer
    namaA, alamatA : string
ALGORITMA
    JIKA TIDAK hari.tanggalKembar MAKA
        KEMBALI
    AKHIR JIKA

    // Cek nama palindrom (nama sama saat dibolak-balik, minimal 2 huruf, misal: ANNA, ANA)
    UNTUK i = 0 SAMPAI hari.jumlahTransaksi - 1 LAKUKAN
        namaA   = keHurufBesar(hari.transaksi[i].nama)
        alamatA = keHurufBesar(hari.transaksi[i].alamat)

        JIKA panjang(namaA) < 2 ATAU balikString(namaA) != namaA MAKA
            LANJUTKAN
        AKHIR JIKA

        JIKA sudahDapatPalindrom(hari, namaA, alamatA) MAKA
            LANJUTKAN
        AKHIR JIKA

        JIKA hari.jumlahPenerimaBonus >= MAX_PENERIMA_BONUS MAKA
            KEMBALI
        AKHIR JIKA

        Catat (namaKey = namaA, alamatKey = alamatA, nama, alamat)
        ke hari.penerimaSudahBonus[hari.jumlahPenerimaBonus]
        hari.jumlahPenerimaBonus = hari.jumlahPenerimaBonus + 1

        PANGGIL tambahBonusNamaTerbalikKeDonatur(daftarKeseluruhan, jumlahDonatur, hari.tanggalStr, nama, alamat)

        hari.totalBonusNamaTerbalikX1000 = hari.totalBonusNamaTerbalikX1000 + BONUS_NAMA_TERBALIK_X1000
        hari.totalPoinX1000              = hari.totalPoinX1000 + BONUS_NAMA_TERBALIK_X1000

        JIKA tampilkanNotif MAKA
            TAMPILKAN pemberitahuan bonus nama terbalik palindrom (+1.000 poin)
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR rekapDonaturHarian(hari : DataHarian, OUT daftarHarian : array of Donatur, OUT jumlahHarian : integer)
DEKLARASI
    i : integer
ALGORITMA
    jumlahHarian = 0
    UNTUK i = 0 SAMPAI hari.jumlahTransaksi - 1 LAKUKAN
        PANGGIL catatKeDaftarDonatur(daftarHarian, jumlahHarian, hari.tanggalStr, data hari.transaksi[i])
    AKHIR UNTUK

    UNTUK i = 0 SAMPAI hari.jumlahPenerimaBonus - 1 LAKUKAN
        PANGGIL tambahBonusNamaTerbalikKeDonatur(daftarHarian, jumlahHarian, hari.tanggalStr, nama, alamat)
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR inputDataDonatur(IN/OUT hari : DataHarian, IN/OUT daftarKeseluruhan : array of Donatur, IN/OUT jumlahDonatur : integer)
DEKLARASI
    nama, alamat                     : string
    nominal                          : integer (long long)
    poinDasarX1000, bonusKembarX1000 : integer (long long)
ALGORITMA
    ULANGI TERUS
        JIKA TIDAK inputYaTidak("Apakah anda ingin menginputkan data donatur? (y/t): ") MAKA
            KELUAR DARI LOOP
        AKHIR JIKA

        JIKA hari.jumlahTransaksi >= MAX_TRANSAKSI_HARI MAKA
            TAMPILKAN "Kapasitas transaksi pada tanggal ini penuh."
            KELUAR DARI LOOP
        AKHIR JIKA

        nama   = inputTeksWajib("Nama    : ")
        JIKA nama kosong MAKA
            KELUAR DARI LOOP
        AKHIR JIKA
        alamat = inputTeksWajib("Alamat  : ")
        JIKA alamat kosong MAKA
            KELUAR DARI LOOP
        AKHIR JIKA

        JIKA cariDonatur(daftarKeseluruhan, jumlahDonatur, nama, alamat) == -1 DAN jumlahDonatur >= MAX_DONATUR MAKA
            TAMPILKAN "Kapasitas data donatur keseluruhan penuh."
            LANJUTKAN
        AKHIR JIKA

        nominal = inputNominal()
        JIKA nominal <= 0 MAKA
            KELUAR DARI LOOP
        AKHIR JIKA

        poinDasarX1000   = hitungPoinDasarX1000(nominal)
        bonusKembarX1000 = hitungBonusKembarX1000(poinDasarX1000, hari.tanggalKembar)

        Simpan transaksi baru ke hari.transaksi[hari.jumlahTransaksi]
        hari.jumlahTransaksi = hari.jumlahTransaksi + 1

        hari.totalNominal          = hari.totalNominal + nominal
        hari.totalPoinDasarX1000   = hari.totalPoinDasarX1000 + poinDasarX1000
        hari.totalBonusKembarX1000 = hari.totalBonusKembarX1000 + bonusKembarX1000
        hari.totalPoinX1000        = hari.totalPoinX1000 + poinDasarX1000 + bonusKembarX1000

        PANGGIL catatKeDaftarDonatur(daftarKeseluruhan, jumlahDonatur, hari.tanggalStr, nama, alamat, nominal, poinDasarX1000, bonusKembarX1000, hari.tanggalKembar)

        TAMPILKAN "Data berhasil disimpan!", poin dasar, bonus tgl kembar (jika ada), total poin transaksi
        PANGGIL periksaBonusNamaTerbalik(hari, daftarKeseluruhan, jumlahDonatur, true)
    AKHIR ULANGI
AKHIR PROSEDUR

// ===================== FUNGSI PENGURUTAN & LAPORAN =====================

PROSEDUR urutkanDonatur(IN/OUT daftar : array of Donatur, jumlah : integer)
DEKLARASI
    i, j : integer
    temp : Donatur
ALGORITMA
    UNTUK i = 0 SAMPAI jumlah - 2 LAKUKAN
        UNTUK j = 0 SAMPAI jumlah - i - 2 LAKUKAN
            JIKA daftar[j].nominal < daftar[j + 1].nominal ATAU
                 (daftar[j].nominal == daftar[j + 1].nominal DAN daftar[j].totalPoinX1000 < daftar[j + 1].totalPoinX1000) MAKA
                temp          = daftar[j]
                daftar[j]     = daftar[j + 1]
                daftar[j + 1] = temp
            AKHIR JIKA
        AKHIR UNTUK
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tulisRingkasanPoin(IN/OUT out : stream, poinDasarX1000, bonusKembarX1000, bonusNamaTerbalikX1000, totalPoinX1000 : integer)
ALGORITMA
    TULIS KE out: total poin dasar, total bonus tanggal kembar, total bonus nama terbalik, total poin seluruh donatur (formatPoin)
AKHIR PROSEDUR

PROSEDUR tulisDaftarPeringkat(IN/OUT out : stream, daftar : array of Donatur, jumlah : integer)
DEKLARASI
    i : integer
ALGORITMA
    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        TULIS KE out: peringkat (i + 1), nama, alamat, formatRupiah(nominal)
        TULIS KE out: total poin beserta rincian dasar, bonus tgl kembar, dan bonus nama terbalik (formatPoin)
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tulisLaporanHarianKeStream(IN/OUT out : stream, hari : DataHarian)
DEKLARASI
    daftarHarian : array[MAX_DONATUR] of Donatur
    jumlahHarian : integer
ALGORITMA
    TULIS KE out: judul laporan harian + tanggal (dan penanda tanggal kembar jika benar)
    JIKA hari.jumlahTransaksi == 0 MAKA
        TULIS KE out: "Tidak ada donatur di tanggal " + hari.tanggalStr
        KEMBALI
    AKHIR JIKA

    PANGGIL rekapDonaturHarian(hari, daftarHarian, jumlahHarian)
    PANGGIL urutkanDonatur(daftarHarian, jumlahHarian)

    TULIS KE out: tanggal infak, donatur terbesar (daftarHarian[0]), total infak harian
    PANGGIL tulisDonasiBencana(out, hari.totalNominal)
    PANGGIL tulisRingkasanPoin(out, hari.totalPoinDasarX1000, hari.totalBonusKembarX1000, hari.totalBonusNamaTerbalikX1000, hari.totalPoinX1000)

    JIKA hari.tanggalKembar MAKA
        TULIS KE out: daftar penerima bonus nama terbalik palindrom (+1.000 poin, atau keterangan tidak ada)
    AKHIR JIKA

    PANGGIL tulisDaftarPeringkat(out, daftarHarian, jumlahHarian)
AKHIR PROSEDUR

PROSEDUR tulisRiwayatDonatur(IN/OUT out : stream, daftar : array of Donatur, jumlah : integer)
DEKLARASI
    i, j : integer
ALGORITMA
    UNTUK i = 0 SAMPAI jumlah - 1 LAKUKAN
        TULIS KE out: nama, alamat, seluruh daftar riwayatTanggal
        UNTUK j = 0 SAMPAI daftar[i].jumlahTransaksi - 1 LAKUKAN
            TULIS KE out: tanggal, nominal, poin dasar, bonus kembar (jika tanggal kembar)
        AKHIR UNTUK
        JIKA daftar[i].jumlahBonus > 0 MAKA
            UNTUK j = 0 SAMPAI daftar[i].jumlahBonus - 1 LAKUKAN
                TULIS KE out: tanggal, keterangan, poin bonus
            AKHIR UNTUK
        LAINNYA
            TULIS KE out: "Bonus diterima : Tidak ada"
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tulisLaporanKeseluruhanKeStream(
    IN/OUT out : stream, semuaHari : array of DataHarian, jumlahHari : integer,
    daftarKeseluruhan : array of Donatur, jumlahDonatur : integer
)
DEKLARASI
    totalNominal, totalPoinDasarX1000, totalBonusKembarX1000 : integer (long long)
    totalBonusNamaTerbalikX1000, totalPoinX1000              : integer (long long)
    daftarUrut                                               : array[MAX_DONATUR] of Donatur
    i                                                        : integer
ALGORITMA
    TULIS KE out: judul laporan keseluruhan dan seluruh tanggal tercatat (tanda * untuk tanggal kembar)
    JIKA jumlahDonatur == 0 MAKA
        TULIS KE out: "Tidak ada data donatur yang tercatat."
        KEMBALI
    AKHIR JIKA

    Inisialisasi semua variabel total ke 0
    UNTUK i = 0 SAMPAI jumlahHari - 1 LAKUKAN
        Jumlahkan totalNominal dan seluruh komponen poin dari semuaHari[i]
    AKHIR UNTUK

    Salin daftarKeseluruhan ke daftarUrut
    PANGGIL urutkanDonatur(daftarUrut, jumlahDonatur)

    TULIS KE out: donatur terbesar (daftarUrut[0]), total infak keseluruhan
    PANGGIL tulisDonasiBencana(out, totalNominal)
    PANGGIL tulisRingkasanPoin(out, totalPoinDasarX1000, totalBonusKembarX1000, totalBonusNamaTerbalikX1000, totalPoinX1000)
    PANGGIL tulisDaftarPeringkat(out, daftarUrut, jumlahDonatur)
    PANGGIL tulisRiwayatDonatur(out, daftarUrut, jumlahDonatur)
AKHIR PROSEDUR

PROSEDUR tulisSemuaLaporanKeStream(IN/OUT out : stream, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
DEKLARASI
    i : integer
ALGORITMA
    UNTUK i = 0 SAMPAI jumlahHari - 1 LAKUKAN
        PANGGIL tulisLaporanHarianKeStream(out, semuaHari[i])
    AKHIR UNTUK
    PANGGIL tulisLaporanKeseluruhanKeStream(out, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
AKHIR PROSEDUR

PROSEDUR simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
DEKLARASI
    file : ofstream
ALGORITMA
    BUKA file "laporan_infaq.txt"
    JIKA file gagal dibuka MAKA
        TAMPILKAN "Gagal menyimpan laporan ke file."
        KEMBALI
    AKHIR JIKA

    PANGGIL tulisSemuaLaporanKeStream(file, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
    TUTUP file
    TAMPILKAN "Laporan berhasil disimpan ke file: laporan_infaq.txt"
AKHIR PROSEDUR

PROSEDUR tampilkanLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
ALGORITMA
    PANGGIL tulisSemuaLaporanKeStream(layar, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
    PANGGIL simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
AKHIR PROSEDUR

PROSEDUR tampilkanMenuLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
DEKLARASI
    pilihan, idx, i : integer
ALGORITMA
    ULANGI TERUS
        TAMPILKAN menu:
            1. Lihat Laporan Per Tanggal
            2. Lihat Laporan Keseluruhan
            3. Lihat Laporan Lengkap (Semua + Keseluruhan)
            4. Simpan Ulang Laporan ke laporan_infaq.txt
            0. Keluar
        pilihan = inputPilihanMenu("Pilih menu (0-4): ", 0, 4)

        JIKA pilihan == 0 MAKA
            TAMPILKAN pesan terima kasih
            KELUAR DARI LOOP
        LAINNYA JIKA pilihan == 1 MAKA
            TAMPILKAN daftar tanggal tercatat beserta jumlah transaksi dan total infak
            idx = inputPilihanMenu("Nomor tanggal: ", 0, jumlahHari)
            JIKA idx > 0 MAKA
                PANGGIL tulisLaporanHarianKeStream(layar, semuaHari[idx - 1])
            AKHIR JIKA
        LAINNYA JIKA pilihan == 2 MAKA
            PANGGIL tulisLaporanKeseluruhanKeStream(layar, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
        LAINNYA JIKA pilihan == 3 MAKA
            PANGGIL tampilkanLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
        LAINNYA JIKA pilihan == 4 MAKA
            PANGGIL simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
        AKHIR JIKA
    AKHIR ULANGI
AKHIR PROSEDUR

// ===================== PROGRAM UTAMA =====================

PROGRAM UTAMA
DEKLARASI
    semuaHari         : array[MAX_HARI] of DataHarian
    jumlahHari        : integer
    daftarKeseluruhan : array[MAX_DONATUR] of Donatur
    jumlahDonatur     : integer
    tanggalSekarang   : Tanggal
    tanggalLama       : Tanggal
ALGORITMA
    JIKA TIDAK login() MAKA
        SELESAI
    AKHIR JIKA

    jumlahHari    = 0
    jumlahDonatur = 0
    tanggalSekarang = inputTanggal()

    SELAMA jumlahHari < MAX_HARI LAKUKAN
        PANGGIL initDataHarian(semuaHari[jumlahHari], tanggalSekarang)
        TAMPILKAN header tanggal (beserta keterangan tanggal kembar jika benar)
        PANGGIL inputDataDonatur(semuaHari[jumlahHari], daftarKeseluruhan, jumlahDonatur)
        TAMPILKAN ringkasan harian (jumlah transaksi, total infak, total poin)

        jumlahHari = jumlahHari + 1

        JIKA jumlahHari >= MAX_HARI MAKA
            TAMPILKAN pesan batas maksimum hari tercapai
            KELUAR DARI LOOP
        AKHIR JIKA

        JIKA TIDAK inputYaTidak("Apakah anda ingin melanjutkan ke tanggal berikutnya? (y/t): ") MAKA
            KELUAR DARI LOOP
        AKHIR JIKA

        tanggalLama     = tanggalSekarang
        tanggalSekarang = tanggalBerikutnya(tanggalSekarang)
        TAMPILKAN "Berpindah tanggal otomatis: " + formatTanggal(tanggalLama) + " -> " + formatTanggal(tanggalSekarang)
    AKHIR SELAMA

    PANGGIL simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
    PANGGIL tampilkanMenuLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur)
AKHIR PROGRAM UTAMA
```
