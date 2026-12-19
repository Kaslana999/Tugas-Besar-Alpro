# Flowchart Program Manajemen Kotak Amal

```mermaid
flowchart TD
    Start(["Mulai"]) --> Login[/"Input username dan password"/]
    Login --> CekLogin{"username == 'masjid' dan password == 'berkahberkah'?"}

    CekLogin -- Tidak --> LoginGagal[/"Tampilkan pesan login gagal"/]
    LoginGagal --> End(["Selesai"])

    CekLogin -- Ya --> LoginSukses[/"Tampilkan pesan login berhasil"/]
    LoginSukses --> Init["Inisialisasi semuaHari, jumlahHari = 0, daftarKeseluruhan, jumlahDonatur = 0"]

    Init --> InputTgl[/"Input tanggal awal (DD-MM-YYYY)"/]
    InputTgl --> VCekFmt{"Panjang 10, tanda '-' di indeks 2 & 5, selain itu digit?"}
    VCekFmt -- Tidak --> TglSalah[/"Tampilkan pesan tanggal tidak valid"/]
    TglSalah --> InputTgl
    VCekFmt -- Ya --> VParse["Ambil hari, bulan, tahun"]
    VParse --> VCekBT{"tahun >= 1 dan bulan 01..12?"}
    VCekBT -- Tidak --> TglSalah
    VCekBT -- Ya --> VCekFeb{"bulan == 2?"}
    VCekFeb -- Ya --> VBat28["batasHari = 28"]
    VCekFeb -- Tidak --> VBat30["batasHari = 30"]
    VBat28 --> VCekHari{"hari 1..batasHari?"}
    VBat30 --> VCekHari
    VCekHari -- Tidak --> TglSalah
    VCekHari -- Ya --> CekBatasHari{"jumlahHari < MAX_HARI (60)?"}

    CekBatasHari -- Ya --> InitHari["initDataHarian(tanggalSekarang) & cek hari == bulan"]
    InitHari --> TampilHeader[/"Tampilkan header tanggal (dan label tanggal kembar jika berlaku)"/]
    TampilHeader --> TanyaInput[/"Tanya input data donatur? (y/t)"/]
    TanyaInput --> CekPilih{"Pilihan == 'y' atau 'Y'?"}

    CekPilih -- Ya --> CekCapTr{"jumlahTransaksi >= MAX_TRANSAKSI_HARI?"}
    CekCapTr -- Ya --> TrPenuh[/"Tampilkan kapasitas transaksi hari ini penuh"/]
    TrPenuh --> RingkasHari

    CekCapTr -- Tidak --> InputIdent[/"Input nama dan alamat (trim spasi, wajib terisi)"/]
    InputIdent --> CekCapDon{"Donatur baru dan jumlahDonatur >= MAX_DONATUR?"}
    CekCapDon -- Ya --> DonPenuh[/"Tampilkan kapasitas donatur keseluruhan penuh"/]
    DonPenuh --> TanyaInput

    CekCapDon -- Tidak --> InputNom[/"Input nominal (validasi digit bulat > 0)"/]
    InputNom --> HitungPoin["poinDasarX1000 = nominal (0,1% dalam skala x1000)"]
    HitungPoin --> CekKembar{"hari.tanggalKembar (hari == bulan)?"}
    CekKembar -- Ya --> BonusK["bonusKembarX1000 = poinDasarX1000 (poin ganda 2x)"]
    CekKembar -- Tidak --> NolK["bonusKembarX1000 = 0"]

    BonusK --> SimpanTr["Simpan ke hari.transaksi[] & perbarui total harian"]
    NolK --> SimpanTr
    SimpanTr --> CatatDon["catatKeDaftarDonatur(): gabung jika nama & alamat sama, simpan riwayat"]
    CatatDon --> InfoPoin[/"Tampilkan poin dasar, bonus tgl kembar (jika ada), total poin transaksi"/]

    InfoPoin --> CekKembar2{"hari.tanggalKembar?"}
    CekKembar2 -- Tidak --> TanyaInput
    CekKembar2 -- Ya --> CekPalindrom["Cek transaksi i di hari.transaksi[]"]
    CekPalindrom --> IsPalindrom{"panjang(namaA) >= 2 dan balikString(namaA) == namaA?"}
    IsPalindrom -- Tidak --> LanjutTr["Lanjut ke transaksi berikutnya"]
    IsPalindrom -- Ya --> CekSudah{"(namaA, alamatA) sudah ada di penerimaSudahBonus?"}
    CekSudah -- Ya --> LanjutTr
    CekSudah -- Tidak --> BeriPalindrom["Catat penerima & tambah +1.000 poin ke donatur"]
    BeriPalindrom --> InfoPal[/"Tampilkan notifikasi BONUS NAMA TERBALIK (PALINDROM)"/]
    InfoPal --> LanjutTr
    LanjutTr --> CekSelesaiTr{"Semua transaksi selesai diperiksa?"}
    CekSelesaiTr -- Tidak --> CekPalindrom
    CekSelesaiTr -- Ya --> TanyaInput

    CekPilih -- Tidak --> RingkasHari[/"Tampilkan ringkasan transaksi, total infak, dan total poin hari ini"/]
    RingkasHari --> IncHari["jumlahHari++"]
    IncHari --> CekPenuhHari{"jumlahHari >= MAX_HARI?"}

    CekPenuhHari -- Ya --> InfoPenuhHari[/"Tampilkan batas maksimum hari tercapai"/]
    InfoPenuhHari --> SimpanOtomatis["simpanLaporanKeFile() -> laporan_infaq.txt"]

    CekPenuhHari -- Tidak --> TanyaLanjut[/"Tanya lanjut ke tanggal berikutnya? (y/t)"/]
    TanyaLanjut --> CekLanjut{"Pilihan == 'y' atau 'Y'?"}
    CekLanjut -- Tidak --> SimpanOtomatis
    CekBatasHari -- Tidak --> SimpanOtomatis

    CekLanjut -- Ya --> BCekFeb{"bulan == 2?"}
    BCekFeb -- Ya --> BBat28["batasHari = 28"]
    BCekFeb -- Tidak --> BBat30["batasHari = 30"]
    BBat28 --> BInc["hari = hari + 1"]
    BBat30 --> BInc
    BInc --> BCekLewat{"hari > batasHari?"}
    BCekLewat -- Tidak --> InfoPindah[/"Tampilkan perpindahan tanggal otomatis"/]
    BCekLewat -- Ya --> BResetH["hari = 1, bulan = bulan + 1"]
    BResetH --> BCekThn{"bulan > 12?"}
    BCekThn -- Tidak --> InfoPindah
    BCekThn -- Ya --> BResetB["bulan = 1, tahun = tahun + 1"]
    BResetB --> InfoPindah
    InfoPindah --> CekBatasHari

    SimpanOtomatis --> TampilMenu[/"Tampilkan menu laporan (1-4, 0 keluar)"/]
    TampilMenu --> InputMenu[/"Input pilihan menu (validasi 0..4)"/]
    InputMenu --> P0{"Pilihan?"}

    P0 -- "0" --> TerimaKasih[/"Tampilkan pesan terima kasih"/]
    TerimaKasih --> End

    P0 -- "1 (Per Tanggal)" --> ListTgl[/"Tampilkan daftar tanggal tercatat"/]
    ListTgl --> PilihIdx[/"Input nomor tanggal (0 untuk kembali)"/]
    PilihIdx --> CekIdx{"nomor > 0?"}
    CekIdx -- Ya --> LapHari["rekapDonaturHarian() -> urutkanDonatur() -> tampilkan laporan harian"]
    LapHari --> TampilMenu
    CekIdx -- Tidak --> TampilMenu

    P0 -- "2 (Keseluruhan)" --> LapAll["Hitung total semua hari -> urutkanDonatur() -> tampilkan laporan keseluruhan"]
    LapAll --> TampilMenu

    P0 -- "3 (Lengkap)" --> LapFull["Tampilkan laporan semua tanggal + keseluruhan & simpan ke laporan_infaq.txt"]
    LapFull --> TampilMenu

    P0 -- "4 (Simpan File)" --> SaveOnly["simpanLaporanKeFile() -> laporan_infaq.txt"]
    SaveOnly --> TampilMenu
```
