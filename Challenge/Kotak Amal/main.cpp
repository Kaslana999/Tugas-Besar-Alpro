#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAX_DONATUR = 100;
const int MAX_HARI = 60;
const int MAX_TRANSAKSI_HARI = 100;
const int MAX_TRANSAKSI_DONATUR = 60;
const int MAX_RIWAYAT_TANGGAL = 60;
const int MAX_BONUS_DONATUR = 50;
const int MAX_PENERIMA_BONUS = 50;

// Poin disimpan dalam skala x1000 (1 poin = 1000 satuan) agar perhitungan 0,1% akurat tanpa galat desimal.
// 0,1% dari nominal = nominal / 1000 poin -> tepat sama dengan nominal dalam skala x1000.
const long long BONUS_NAMA_TERBALIK_X1000 = 1000LL * 1000LL;
const long long MAX_NOMINAL_INPUT = 999999999999999LL;

struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

struct RiwayatTransaksi {
    string tanggal;
    long long nominal;
    long long poinDasarX1000;
    long long bonusKembarX1000;
    bool tanggalKembar;
};

struct RiwayatBonus {
    string tanggal;
    string keterangan;
    long long poinBonusX1000;
};

struct Donatur {
    string nama;
    string alamat;
    long long nominal;
    long long poinDasarX1000;
    long long bonusKembarX1000;
    long long bonusNamaTerbalikX1000;
    long long totalPoinX1000;
    string riwayatTanggal[MAX_RIWAYAT_TANGGAL];
    int jumlahTanggal;
    RiwayatTransaksi riwayatTransaksi[MAX_TRANSAKSI_DONATUR];
    int jumlahTransaksi;
    RiwayatBonus riwayatBonus[MAX_BONUS_DONATUR];
    int jumlahBonus;
};

struct Transaksi {
    string nama;
    string alamat;
    long long nominal;
    long long poinDasarX1000;
    long long bonusKembarX1000;
    bool tanggalKembar;
};

struct PenerimaBonus {
    string namaKey;   // huruf besar
    string alamatKey; // huruf besar
    string nama;
    string alamat;
};

struct DataHarian {
    Tanggal tanggal;
    string tanggalStr;
    bool tanggalKembar;
    Transaksi transaksi[MAX_TRANSAKSI_HARI];
    int jumlahTransaksi;
    PenerimaBonus penerimaSudahBonus[MAX_PENERIMA_BONUS];
    int jumlahPenerimaBonus;
    long long totalNominal;
    long long totalPoinDasarX1000;
    long long totalBonusKembarX1000;
    long long totalBonusNamaTerbalikX1000;
    long long totalPoinX1000;
};

// ===================== FUNGSI BANTU FORMAT & TEKS =====================

void cetakGaris(char simbol = '=', int panjang = 65, ostream& out = cout) {
    out << string(panjang, simbol) << "\n";
}

bool isSpasi(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

string trimSpasi(const string& teks) {
    int awal = 0;
    int akhir = (int)teks.size() - 1;
    while (awal <= akhir && isSpasi(teks[awal])) {
        awal++;
    }
    while (akhir >= awal && isSpasi(teks[akhir])) {
        akhir--;
    }
    if (awal > akhir) {
        return "";
    }
    return teks.substr(awal, akhir - awal + 1);
}

string keHurufBesar(const string& teks) {
    string hasil = teks;
    for (int i = 0; i < (int)hasil.size(); i++) {
        if (hasil[i] >= 'a' && hasil[i] <= 'z') {
            hasil[i] = hasil[i] - 'a' + 'A';
        }
    }
    return hasil;
}

string balikString(const string& teks) {
    string hasil = "";
    for (int i = (int)teks.size() - 1; i >= 0; i--) {
        hasil += teks[i];
    }
    return hasil;
}

string duaDigit(int angka) {
    if (angka < 10) {
        return "0" + to_string(angka);
    }
    return to_string(angka);
}

string empatDigit(int angka) {
    string s = to_string(angka);
    while ((int)s.size() < 4) {
        s = "0" + s;
    }
    return s;
}

string formatRibuan(long long angka) {
    ostringstream oss;
    oss << angka;
    string s = oss.str();
    string hasil = "";
    int hitung = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return hasil;
}

string formatRupiah(long long angka) {
    return "Rp" + formatRibuan(angka);
}

string formatPoin(long long poinX1000) {
    long long bagianBulat = poinX1000 / 1000;
    long long bagianDesimal = poinX1000 % 1000;

    if (bagianDesimal == 0) {
        return formatRibuan(bagianBulat);
    }

    string desimal = to_string(bagianDesimal);
    while ((int)desimal.size() < 3) {
        desimal = "0" + desimal;
    }
    while (!desimal.empty() && desimal[desimal.size() - 1] == '0') {
        desimal.pop_back();
    }

    return formatRibuan(bagianBulat) + "," + desimal;
}

void tulisDonasiBencana(ostream& out, long long total) {
    out << "Adapun 25% dari infaq yaitu sebesar " << formatRupiah(total / 4);
    if (total % 4 != 0) {
        out << "," << ((total % 4) * 25);
    }
    out << " akan digunakan sebagai donasi bencana alam\n";
}

// ===================== FUNGSI TANGGAL OTOMATIS =====================

int jumlahHariBulan(int bulan) {
    if (bulan == 2) {
        return 28;
    }
    return 30;
}

string formatTanggal(const Tanggal& t) {
    return duaDigit(t.hari) + "-" + duaDigit(t.bulan) + "-" + empatDigit(t.tahun);
}

bool validasiTanggal(const string& teks, Tanggal& hasil, string& pesanError) {
    if ((int)teks.size() != 10 || teks[2] != '-' || teks[5] != '-') {
        pesanError = "Format harus DD-MM-YYYY (contoh: 29-01-2027).";
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isDigit(teks[i])) {
            pesanError = "Tanggal, bulan, dan tahun harus berupa angka.";
            return false;
        }
    }

    int hari = stoi(teks.substr(0, 2));
    int bulan = stoi(teks.substr(3, 2));
    int tahun = stoi(teks.substr(6, 4));

    if (tahun < 1) {
        pesanError = "Tahun tidak valid (minimal 0001).";
        return false;
    }

    if (bulan < 1 || bulan > 12) {
        pesanError = "Bulan tidak valid (harus 01 sampai 12).";
        return false;
    }

    int batasHari = jumlahHariBulan(bulan);
    if (hari < 1 || hari > batasHari) {
        if (bulan == 2) {
            pesanError = "Bulan Februari hanya memiliki 28 hari (01 sampai 28).";
        } else {
            pesanError = "Bulan tersebut hanya memiliki 30 hari (01 sampai 30).";
        }
        return false;
    }

    hasil.hari = hari;
    hasil.bulan = bulan;
    hasil.tahun = tahun;
    return true;
}

Tanggal tanggalBerikutnya(const Tanggal& t) {
    Tanggal lanjut = t;
    int batasHari = jumlahHariBulan(lanjut.bulan);

    lanjut.hari++;
    if (lanjut.hari > batasHari) {
        lanjut.hari = 1;
        lanjut.bulan++;
        if (lanjut.bulan > 12) {
            lanjut.bulan = 1;
            lanjut.tahun++;
        }
    }

    return lanjut;
}

bool isTanggalKembar(const Tanggal& t) {
    return t.hari == t.bulan;
}

// ===================== FUNGSI VALIDASI & INPUT =====================

bool login() {
    string username, password;

    cetakGaris();
    cout << "          LOGIN PENGELOLA KOTAK AMAL\n";
    cetakGaris();

    cout << "Username : ";
    cin >> username;
    cout << "Password : ";
    cin >> password;
    cin.ignore(10000, '\n');

    if (username == "masjid" && password == "berkahberkah") {
        cout << "\nLogin berhasil!\n\n";
        return true;
    } else {
        cout << "\nUsername atau password salah. Program berhenti.\n";
        return false;
    }
}

Tanggal inputTanggal() {
    Tanggal t = {1, 1, 2027};
    string input, pesanError;

    while (true) {
        cout << "Input tanggal infaq kotak amal (DD-MM-YYYY): ";
        if (!getline(cin, input)) {
            cout << "\nInput selesai.\n";
            return t;
        }

        input = trimSpasi(input);
        if (validasiTanggal(input, t, pesanError)) {
            cout << "\n";
            return t;
        }

        cout << "Tanggal tidak valid! " << pesanError << "\n";
    }
}

string inputTeksWajib(const string& pesan) {
    string teks;
    while (true) {
        cout << pesan;
        if (!getline(cin, teks)) {
            return "";
        }
        teks = trimSpasi(teks);
        if (!teks.empty()) {
            return teks;
        }
        cout << "Input tidak boleh kosong. Silakan ulangi.\n";
    }
}

bool inputYaTidak(const string& pesan) {
    string input;
    while (true) {
        cout << pesan;
        if (!getline(cin, input)) {
            return false;
        }
        input = trimSpasi(input);
        if (input == "y" || input == "Y") {
            return true;
        }
        if (input == "t" || input == "T") {
            return false;
        }
        cout << "Pilihan tidak valid. Masukkan 'y' atau 't'.\n";
    }
}

long long inputNominal() {
    string input;
    while (true) {
        cout << "Nominal : ";
        if (!getline(cin, input)) {
            return -1;
        }
        input = trimSpasi(input);

        if (input.empty()) {
            cout << "Nominal tidak boleh kosong.\n";
            continue;
        }

        bool semuaDigit = true;
        for (int i = 0; i < (int)input.size(); i++) {
            if (!isDigit(input[i])) {
                semuaDigit = false;
                break;
            }
        }

        if (!semuaDigit) {
            cout << "Nominal harus berupa angka bulat positif tanpa titik/spasi (contoh: 100000).\n";
            continue;
        }

        if ((int)input.size() > 15) {
            cout << "Nominal terlalu besar (maksimal Rp999.999.999.999.999).\n";
            continue;
        }

        long long nominal = stoll(input);
        if (nominal <= 0 || nominal > MAX_NOMINAL_INPUT) {
            cout << "Nominal infak harus lebih besar dari Rp0.\n";
            continue;
        }

        return nominal;
    }
}

int inputPilihanMenu(const string& pesan, int minPilihan, int maxPilihan) {
    string input;
    while (true) {
        cout << pesan;
        if (!getline(cin, input)) {
            return 0;
        }
        input = trimSpasi(input);

        if (input.empty()) {
            cout << "Pilihan tidak boleh kosong.\n";
            continue;
        }

        bool semuaDigit = true;
        for (int i = 0; i < (int)input.size(); i++) {
            if (!isDigit(input[i])) {
                semuaDigit = false;
                break;
            }
        }

        if (!semuaDigit || (int)input.size() > 9) {
            cout << "Masukkan angka antara " << minPilihan << " sampai " << maxPilihan << ".\n";
            continue;
        }

        int pilihan = stoi(input);
        if (pilihan >= minPilihan && pilihan <= maxPilihan) {
            return pilihan;
        }

        cout << "Pilihan harus antara " << minPilihan << " sampai " << maxPilihan << ".\n";
    }
}

// ===================== FUNGSI POIN & BONUS NAMA TERBALIK =====================

long long hitungPoinDasarX1000(long long nominal) {
    // 0,1% dari nominal = nominal / 1000 poin = nominal dalam skala x1000
    return nominal;
}

long long hitungBonusKembarX1000(long long poinDasarX1000, bool tanggalKembar) {
    if (tanggalKembar) {
        return poinDasarX1000;
    }
    return 0;
}

bool sudahDapatPalindrom(const DataHarian& hari, const string& namaBesar, const string& alamatBesar) {
    for (int i = 0; i < hari.jumlahPenerimaBonus; i++) {
        if (hari.penerimaSudahBonus[i].namaKey == namaBesar &&
            hari.penerimaSudahBonus[i].alamatKey == alamatBesar) {
            return true;
        }
    }
    return false;
}

// ===================== FUNGSI PENGELOLAAN DATA DONATUR =====================

void initDonatur(Donatur& d, const string& nama, const string& alamat) {
    d.nama = nama;
    d.alamat = alamat;
    d.nominal = 0;
    d.poinDasarX1000 = 0;
    d.bonusKembarX1000 = 0;
    d.bonusNamaTerbalikX1000 = 0;
    d.totalPoinX1000 = 0;
    d.jumlahTanggal = 0;
    d.jumlahTransaksi = 0;
    d.jumlahBonus = 0;
}

void initDataHarian(DataHarian& hari, const Tanggal& t) {
    hari.tanggal = t;
    hari.tanggalStr = formatTanggal(t);
    hari.tanggalKembar = isTanggalKembar(t);
    hari.jumlahTransaksi = 0;
    hari.jumlahPenerimaBonus = 0;
    hari.totalNominal = 0;
    hari.totalPoinDasarX1000 = 0;
    hari.totalBonusKembarX1000 = 0;
    hari.totalBonusNamaTerbalikX1000 = 0;
    hari.totalPoinX1000 = 0;
}

int cariDonatur(const Donatur daftar[], int jumlah, const string& nama, const string& alamat) {
    string namaBesar = keHurufBesar(nama);
    string alamatBesar = keHurufBesar(alamat);
    for (int i = 0; i < jumlah; i++) {
        if (keHurufBesar(daftar[i].nama) == namaBesar &&
            keHurufBesar(daftar[i].alamat) == alamatBesar) {
            return i;
        }
    }
    return -1;
}

bool sudahAdaTanggal(const Donatur& d, const string& tanggalStr) {
    for (int i = 0; i < d.jumlahTanggal; i++) {
        if (d.riwayatTanggal[i] == tanggalStr) {
            return true;
        }
    }
    return false;
}

void tambahRiwayatBonus(Donatur& d, const string& tanggalStr, const string& keterangan, long long poinBonusX1000) {
    if (d.jumlahBonus < MAX_BONUS_DONATUR) {
        d.riwayatBonus[d.jumlahBonus].tanggal = tanggalStr;
        d.riwayatBonus[d.jumlahBonus].keterangan = keterangan;
        d.riwayatBonus[d.jumlahBonus].poinBonusX1000 = poinBonusX1000;
        d.jumlahBonus++;
    }
}

bool catatKeDaftarDonatur(
    Donatur daftar[],
    int& jumlah,
    const string& tanggalStr,
    const string& nama,
    const string& alamat,
    long long nominal,
    long long poinDasarX1000,
    long long bonusKembarX1000,
    bool tanggalKembar
) {
    int idx = cariDonatur(daftar, jumlah, nama, alamat);
    if (idx == -1) {
        if (jumlah >= MAX_DONATUR) {
            return false;
        }
        idx = jumlah;
        initDonatur(daftar[idx], nama, alamat);
        jumlah++;
    }

    daftar[idx].nominal += nominal;
    daftar[idx].poinDasarX1000 += poinDasarX1000;
    daftar[idx].bonusKembarX1000 += bonusKembarX1000;
    daftar[idx].totalPoinX1000 += (poinDasarX1000 + bonusKembarX1000);

    if (!sudahAdaTanggal(daftar[idx], tanggalStr) && daftar[idx].jumlahTanggal < MAX_RIWAYAT_TANGGAL) {
        daftar[idx].riwayatTanggal[daftar[idx].jumlahTanggal] = tanggalStr;
        daftar[idx].jumlahTanggal++;
    }

    if (daftar[idx].jumlahTransaksi < MAX_TRANSAKSI_DONATUR) {
        RiwayatTransaksi& rt = daftar[idx].riwayatTransaksi[daftar[idx].jumlahTransaksi];
        rt.tanggal = tanggalStr;
        rt.nominal = nominal;
        rt.poinDasarX1000 = poinDasarX1000;
        rt.bonusKembarX1000 = bonusKembarX1000;
        rt.tanggalKembar = tanggalKembar;
        daftar[idx].jumlahTransaksi++;
    }

    if (bonusKembarX1000 > 0) {
        tambahRiwayatBonus(
            daftar[idx],
            tanggalStr,
            "Bonus poin ganda tanggal kembar",
            bonusKembarX1000
        );
    }

    return true;
}

void tambahBonusNamaTerbalikKeDonatur(
    Donatur daftar[],
    int jumlah,
    const string& tanggalStr,
    const string& nama,
    const string& alamat
) {
    int idx = cariDonatur(daftar, jumlah, nama, alamat);
    if (idx != -1) {
        daftar[idx].bonusNamaTerbalikX1000 += BONUS_NAMA_TERBALIK_X1000;
        daftar[idx].totalPoinX1000 += BONUS_NAMA_TERBALIK_X1000;
        tambahRiwayatBonus(
            daftar[idx],
            tanggalStr,
            "Bonus nama terbalik (palindrom)",
            BONUS_NAMA_TERBALIK_X1000
        );
    }
}

void periksaBonusNamaTerbalik(DataHarian& hari, Donatur daftarKeseluruhan[], int jumlahDonatur, bool tampilkanNotif) {
    if (!hari.tanggalKembar) {
        return;
    }

    // Cek nama palindrom (nama sama saat dibolak-balik, minimal 2 huruf, misal: ANNA, ANA)
    for (int i = 0; i < hari.jumlahTransaksi; i++) {
        string namaA = keHurufBesar(hari.transaksi[i].nama);
        string alamatA = keHurufBesar(hari.transaksi[i].alamat);
        if ((int)namaA.size() < 2 || balikString(namaA) != namaA) {
            continue;
        }

        if (sudahDapatPalindrom(hari, namaA, alamatA)) {
            continue;
        }

        if (hari.jumlahPenerimaBonus >= MAX_PENERIMA_BONUS) {
            return;
        }

        PenerimaBonus& p = hari.penerimaSudahBonus[hari.jumlahPenerimaBonus];
        p.namaKey = namaA;
        p.alamatKey = alamatA;
        p.nama = hari.transaksi[i].nama;
        p.alamat = hari.transaksi[i].alamat;
        hari.jumlahPenerimaBonus++;

        tambahBonusNamaTerbalikKeDonatur(
            daftarKeseluruhan,
            jumlahDonatur,
            hari.tanggalStr,
            p.nama,
            p.alamat
        );

        hari.totalBonusNamaTerbalikX1000 += BONUS_NAMA_TERBALIK_X1000;
        hari.totalPoinX1000 += BONUS_NAMA_TERBALIK_X1000;

        if (tampilkanNotif) {
            cout << "  *** BONUS NAMA TERBALIK (PALINDROM)! ***\n";
            cout << "  " << p.nama << " (" << p.alamat << ") "
                 << "mendapat +1.000 poin!\n";
        }
    }
}

void rekapDonaturHarian(const DataHarian& hari, Donatur daftarHarian[], int& jumlahHarian) {
    jumlahHarian = 0;

    for (int i = 0; i < hari.jumlahTransaksi; i++) {
        const Transaksi& tr = hari.transaksi[i];
        catatKeDaftarDonatur(
            daftarHarian,
            jumlahHarian,
            hari.tanggalStr,
            tr.nama,
            tr.alamat,
            tr.nominal,
            tr.poinDasarX1000,
            tr.bonusKembarX1000,
            tr.tanggalKembar
        );
    }

    for (int i = 0; i < hari.jumlahPenerimaBonus; i++) {
        const PenerimaBonus& p = hari.penerimaSudahBonus[i];
        tambahBonusNamaTerbalikKeDonatur(
            daftarHarian,
            jumlahHarian,
            hari.tanggalStr,
            p.nama,
            p.alamat
        );
    }
}

void inputDataDonatur(DataHarian& hari, Donatur daftarKeseluruhan[], int& jumlahDonatur) {
    while (true) {
        if (!inputYaTidak("Apakah anda ingin menginputkan data donatur? (y/t): ")) {
            break;
        }

        if (hari.jumlahTransaksi >= MAX_TRANSAKSI_HARI) {
            cout << "Kapasitas transaksi pada tanggal ini penuh.\n\n";
            break;
        }

        cetakGaris('-', 45);
        string nama = inputTeksWajib("Nama    : ");
        if (nama.empty()) {
            break;
        }
        string alamat = inputTeksWajib("Alamat  : ");
        if (alamat.empty()) {
            break;
        }

        if (cariDonatur(daftarKeseluruhan, jumlahDonatur, nama, alamat) == -1 &&
            jumlahDonatur >= MAX_DONATUR) {
            cout << "Kapasitas data donatur keseluruhan penuh.\n";
            cetakGaris('-', 45);
            cout << "\n";
            continue;
        }

        long long nominal = inputNominal();
        if (nominal <= 0) {
            break;
        }

        long long poinDasarX1000 = hitungPoinDasarX1000(nominal);
        long long bonusKembarX1000 = hitungBonusKembarX1000(poinDasarX1000, hari.tanggalKembar);

        Transaksi& tr = hari.transaksi[hari.jumlahTransaksi];
        tr.nama = nama;
        tr.alamat = alamat;
        tr.nominal = nominal;
        tr.poinDasarX1000 = poinDasarX1000;
        tr.bonusKembarX1000 = bonusKembarX1000;
        tr.tanggalKembar = hari.tanggalKembar;
        hari.jumlahTransaksi++;

        hari.totalNominal += nominal;
        hari.totalPoinDasarX1000 += poinDasarX1000;
        hari.totalBonusKembarX1000 += bonusKembarX1000;
        hari.totalPoinX1000 += (poinDasarX1000 + bonusKembarX1000);

        catatKeDaftarDonatur(
            daftarKeseluruhan,
            jumlahDonatur,
            hari.tanggalStr,
            nama,
            alamat,
            nominal,
            poinDasarX1000,
            bonusKembarX1000,
            hari.tanggalKembar
        );

        cout << "Data berhasil disimpan!\n";
        cout << "  Poin dasar (0,1%)   : " << formatPoin(poinDasarX1000) << " poin\n";
        if (hari.tanggalKembar) {
            cout << "  Bonus tgl kembar 2x : +" << formatPoin(bonusKembarX1000) << " poin\n";
        }
        cout << "  Total poin transaksi: " << formatPoin(poinDasarX1000 + bonusKembarX1000) << " poin\n";

        periksaBonusNamaTerbalik(hari, daftarKeseluruhan, jumlahDonatur, true);

        cetakGaris('-', 45);
        cout << "\n";
    }
}

// ===================== FUNGSI PENGURUTAN & LAPORAN =====================

void urutkanDonatur(Donatur daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (daftar[j].nominal < daftar[j + 1].nominal ||
                (daftar[j].nominal == daftar[j + 1].nominal &&
                daftar[j].totalPoinX1000 < daftar[j + 1].totalPoinX1000)) {
                Donatur temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

void tulisRingkasanPoin(
    ostream& out,
    long long poinDasarX1000,
    long long bonusKembarX1000,
    long long bonusNamaTerbalikX1000,
    long long totalPoinX1000
) {
    out << "Ringkasan Poin:\n";
    out << "  - Total poin dasar (0,1%)      : " << formatPoin(poinDasarX1000) << " poin\n";
    out << "  - Total bonus tanggal kembar   : " << formatPoin(bonusKembarX1000) << " poin\n";
    out << "  - Total bonus nama terbalik    : " << formatPoin(bonusNamaTerbalikX1000) << " poin\n";
    out << "  - Total poin seluruh donatur   : " << formatPoin(totalPoinX1000) << " poin\n";
}

void tulisDaftarPeringkat(ostream& out, const Donatur daftar[], int jumlah) {
    out << "Urutan peringkat donatur:\n";
    for (int i = 0; i < jumlah; i++) {
        out << "  " << (i + 1) << ". " << daftar[i].nama
            << " (" << daftar[i].alamat << ") - " << formatRupiah(daftar[i].nominal) << "\n";
        out << "     Poin: " << formatPoin(daftar[i].totalPoinX1000)
            << " [Dasar: " << formatPoin(daftar[i].poinDasarX1000)
            << " | Bonus Tgl Kembar: " << formatPoin(daftar[i].bonusKembarX1000)
            << " | Bonus Nama Terbalik: " << formatPoin(daftar[i].bonusNamaTerbalikX1000) << "]\n";
    }
}

void tulisLaporanHarianKeStream(ostream& out, const DataHarian& hari) {
    cetakGaris('=', 65, out);
    out << "          LAPORAN INFAQ KOTAK AMAL - TANGGAL " << hari.tanggalStr << "\n";
    if (hari.tanggalKembar) {
        out << "          [TANGGAL KEMBAR - BONUS POIN GANDA 2X]\n";
    }
    cetakGaris('=', 65, out);

    if (hari.jumlahTransaksi == 0) {
        out << "Tidak ada donatur di tanggal " << hari.tanggalStr << ".\n";
        cetakGaris('=', 65, out);
        return;
    }

    Donatur daftarHarian[MAX_DONATUR];
    int jumlahHarian = 0;
    rekapDonaturHarian(hari, daftarHarian, jumlahHarian);
    urutkanDonatur(daftarHarian, jumlahHarian);

    out << "Tanggal infak: " << hari.tanggalStr << "\n";
    out << "Donatur dengan sumbangan paling besar adalah " << daftarHarian[0].nama
        << " dari " << daftarHarian[0].alamat
        << " sebesar " << formatRupiah(daftarHarian[0].nominal) << "\n";
    out << "Total keseluruhan uang infak tanggal " << hari.tanggalStr
        << " adalah sebesar " << formatRupiah(hari.totalNominal) << "\n";
    tulisDonasiBencana(out, hari.totalNominal);
    out << "\n";

    tulisRingkasanPoin(
        out,
        hari.totalPoinDasarX1000,
        hari.totalBonusKembarX1000,
        hari.totalBonusNamaTerbalikX1000,
        hari.totalPoinX1000
    );

    if (hari.tanggalKembar) {
        out << "\nBonus nama terbalik (palindrom) pada tanggal kembar ini:\n";
        if (hari.jumlahPenerimaBonus == 0) {
            out << "  - Tidak ada bonus nama terbalik.\n";
        } else {
            for (int i = 0; i < hari.jumlahPenerimaBonus; i++) {
                const PenerimaBonus& p = hari.penerimaSudahBonus[i];
                out << "  - " << p.nama << " (" << p.alamat << ") - palindrom (+1.000 poin)\n";
            }
        }
    }

    out << "\n";
    tulisDaftarPeringkat(out, daftarHarian, jumlahHarian);
    cetakGaris('=', 65, out);
}

void tulisRiwayatDonatur(ostream& out, const Donatur daftar[], int jumlah) {
    out << "\nRiwayat Transaksi & Bonus Masing-Masing Donatur:\n";
    for (int i = 0; i < jumlah; i++) {
        const Donatur& d = daftar[i];
        out << "  " << (i + 1) << ". " << d.nama << " (" << d.alamat << ")\n";
        out << "     Riwayat tanggal : ";
        for (int j = 0; j < d.jumlahTanggal; j++) {
            if (j > 0) {
                out << ", ";
            }
            out << d.riwayatTanggal[j];
        }
        out << "\n";

        out << "     Transaksi (" << d.jumlahTransaksi << "):\n";
        for (int j = 0; j < d.jumlahTransaksi; j++) {
            const RiwayatTransaksi& rt = d.riwayatTransaksi[j];
            out << "       - " << rt.tanggal << " : " << formatRupiah(rt.nominal)
                << " | Dasar: " << formatPoin(rt.poinDasarX1000) << " poin";
            if (rt.tanggalKembar) {
                out << " | Bonus Kembar: +" << formatPoin(rt.bonusKembarX1000) << " poin";
            }
            out << "\n";
        }

        if (d.jumlahBonus > 0) {
            out << "     Bonus diterima (" << d.jumlahBonus << "):\n";
            for (int j = 0; j < d.jumlahBonus; j++) {
                const RiwayatBonus& rb = d.riwayatBonus[j];
                out << "       - " << rb.tanggal << " : " << rb.keterangan
                    << " (+" << formatPoin(rb.poinBonusX1000) << " poin)\n";
            }
        } else {
            out << "     Bonus diterima : Tidak ada\n";
        }
    }
}

void tulisLaporanKeseluruhanKeStream(
    ostream& out,
    const DataHarian semuaHari[],
    int jumlahHari,
    const Donatur daftarKeseluruhan[],
    int jumlahDonatur
) {
    cetakGaris('=', 65, out);
    out << "          LAPORAN KESELURUHAN INFAQ KOTAK AMAL\n";
    cetakGaris('=', 65, out);

    out << "Daftar tanggal tercatat (" << jumlahHari << " hari): ";
    for (int i = 0; i < jumlahHari; i++) {
        if (i > 0) {
            out << ", ";
        }
        out << semuaHari[i].tanggalStr;
        if (semuaHari[i].tanggalKembar) {
            out << "*";
        }
    }
    out << "\n(* = tanggal kembar)\n\n";

    if (jumlahDonatur == 0) {
        out << "Tidak ada data donatur yang tercatat.\n";
        cetakGaris('=', 65, out);
        return;
    }

    long long totalNominal = 0;
    long long totalPoinDasarX1000 = 0;
    long long totalBonusKembarX1000 = 0;
    long long totalBonusNamaTerbalikX1000 = 0;
    long long totalPoinX1000 = 0;

    for (int i = 0; i < jumlahHari; i++) {
        totalNominal += semuaHari[i].totalNominal;
        totalPoinDasarX1000 += semuaHari[i].totalPoinDasarX1000;
        totalBonusKembarX1000 += semuaHari[i].totalBonusKembarX1000;
        totalBonusNamaTerbalikX1000 += semuaHari[i].totalBonusNamaTerbalikX1000;
        totalPoinX1000 += semuaHari[i].totalPoinX1000;
    }

    Donatur daftarUrut[MAX_DONATUR];
    for (int i = 0; i < jumlahDonatur; i++) {
        daftarUrut[i] = daftarKeseluruhan[i];
    }
    urutkanDonatur(daftarUrut, jumlahDonatur);

    out << "Donatur dengan sumbangan paling besar adalah " << daftarUrut[0].nama
        << " dari " << daftarUrut[0].alamat
        << " sebesar " << formatRupiah(daftarUrut[0].nominal) << "\n";
    out << "Total keseluruhan uang infak (" << jumlahHari << " hari) adalah sebesar "
        << formatRupiah(totalNominal) << "\n";
    tulisDonasiBencana(out, totalNominal);
    out << "\n";

    tulisRingkasanPoin(
        out,
        totalPoinDasarX1000,
        totalBonusKembarX1000,
        totalBonusNamaTerbalikX1000,
        totalPoinX1000
    );

    out << "\n";
    tulisDaftarPeringkat(out, daftarUrut, jumlahDonatur);
    tulisRiwayatDonatur(out, daftarUrut, jumlahDonatur);
    cetakGaris('=', 65, out);
}

void tulisSemuaLaporanKeStream(
    ostream& out,
    const DataHarian semuaHari[],
    int jumlahHari,
    const Donatur daftarKeseluruhan[],
    int jumlahDonatur
) {
    for (int i = 0; i < jumlahHari; i++) {
        tulisLaporanHarianKeStream(out, semuaHari[i]);
        out << "\n";
    }
    tulisLaporanKeseluruhanKeStream(out, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
}

void simpanLaporanKeFile(
    const DataHarian semuaHari[],
    int jumlahHari,
    const Donatur daftarKeseluruhan[],
    int jumlahDonatur
) {
    ofstream file("laporan_infaq.txt");
    if (!file.is_open()) {
        cout << "Gagal menyimpan laporan ke file.\n";
        return;
    }

    tulisSemuaLaporanKeStream(file, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
    file.close();
    cout << "Laporan berhasil disimpan ke file: laporan_infaq.txt\n";
}

void tampilkanLaporan(
    const DataHarian semuaHari[],
    int jumlahHari,
    const Donatur daftarKeseluruhan[],
    int jumlahDonatur
) {
    cout << "\n";
    tulisSemuaLaporanKeStream(cout, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
    simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
}

void tampilkanMenuLaporan(
    const DataHarian semuaHari[],
    int jumlahHari,
    const Donatur daftarKeseluruhan[],
    int jumlahDonatur
) {
    while (true) {
        cout << "\n";
        cetakGaris('=', 45);
        cout << "          MENU LAPORAN KOTAK AMAL\n";
        cetakGaris('=', 45);
        cout << "1. Lihat Laporan Per Tanggal\n";
        cout << "2. Lihat Laporan Keseluruhan\n";
        cout << "3. Lihat Laporan Lengkap (Semua + Keseluruhan)\n";
        cout << "4. Simpan Ulang Laporan ke laporan_infaq.txt\n";
        cout << "0. Keluar\n";
        cetakGaris('=', 45);

        int pilihan = inputPilihanMenu("Pilih menu (0-4): ", 0, 4);
        if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan Manajemen Kotak Amal.\n";
            break;
        } else if (pilihan == 1) {
            cout << "\nPilih tanggal yang ingin ditampilkan:\n";
            for (int i = 0; i < jumlahHari; i++) {
                cout << "  " << (i + 1) << ". " << semuaHari[i].tanggalStr;
                if (semuaHari[i].tanggalKembar) {
                    cout << " [Tanggal Kembar]";
                }
                cout << " (" << semuaHari[i].jumlahTransaksi << " transaksi, "
                    << formatRupiah(semuaHari[i].totalNominal) << ")\n";
            }
            cout << "  0. Kembali\n";

            int idx = inputPilihanMenu("Nomor tanggal: ", 0, jumlahHari);
            if (idx > 0) {
                cout << "\n";
                tulisLaporanHarianKeStream(cout, semuaHari[idx - 1]);
            }
        } else if (pilihan == 2) {
            cout << "\n";
            tulisLaporanKeseluruhanKeStream(cout, semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
        } else if (pilihan == 3) {
            tampilkanLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
        } else if (pilihan == 4) {
            simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);
        }
    }
}

int main() {
    if (!login()) {
        return 0;
    }

    DataHarian semuaHari[MAX_HARI];
    int jumlahHari = 0;

    Donatur daftarKeseluruhan[MAX_DONATUR];
    int jumlahDonatur = 0;

    Tanggal tanggalSekarang = inputTanggal();

    while (jumlahHari < MAX_HARI) {
        initDataHarian(semuaHari[jumlahHari], tanggalSekarang);

        cetakGaris('=', 65);
        cout << "INPUT INFAQ TANGGAL " << semuaHari[jumlahHari].tanggalStr;
        if (semuaHari[jumlahHari].tanggalKembar) {
            cout << " [TANGGAL KEMBAR - BONUS POIN 2X!]";
        }
        cout << "\n";
        cetakGaris('=', 65);

        inputDataDonatur(semuaHari[jumlahHari], daftarKeseluruhan, jumlahDonatur);

        cout << "Ringkasan tanggal " << semuaHari[jumlahHari].tanggalStr << ": "
            << semuaHari[jumlahHari].jumlahTransaksi << " transaksi | Total infak "
            << formatRupiah(semuaHari[jumlahHari].totalNominal) << " | Total poin "
            << formatPoin(semuaHari[jumlahHari].totalPoinX1000) << " poin\n\n";

        jumlahHari++;

        if (jumlahHari >= MAX_HARI) {
            cout << "Batas maksimum " << MAX_HARI << " hari telah tercapai.\n";
            break;
        }

        if (!inputYaTidak("Apakah anda ingin melanjutkan ke tanggal berikutnya? (y/t): ")) {
            break;
        }

        Tanggal tanggalLama = tanggalSekarang;
        tanggalSekarang = tanggalBerikutnya(tanggalSekarang);
        cout << "Berpindah tanggal otomatis: " << formatTanggal(tanggalLama)
            << " -> " << formatTanggal(tanggalSekarang) << "\n\n";
    }

    // Simpan laporan lengkap secara otomatis setelah selesai input
    cout << "\n";
    simpanLaporanKeFile(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);

    // Tampilkan menu laporan per tanggal, keseluruhan, dan lengkap
    tampilkanMenuLaporan(semuaHari, jumlahHari, daftarKeseluruhan, jumlahDonatur);

    return 0;
}
