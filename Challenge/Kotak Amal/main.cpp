#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

const int MAX_HARI = 60;
const int MAX_TRANSAKSI_HARI = 100;
const int MAX_DONATUR = 100;
const int MAX_TRX = MAX_HARI * MAX_TRANSAKSI_HARI;
const long long MAX_NOMINAL = 999999999999999LL;

// Semua poin disimpan dalam skala x1000 (1 poin = 1000 satuan) agar tidak ada galat desimal.
// Poin dasar = 0,1% x nominal = nominal / 1000 poin = sama dengan nominal dalam skala x1000.
// Jadi poin dasar tidak perlu disimpan sendiri: nilainya sama dengan nominal.
const long long BONUS_TERBALIK = 1000LL * 1000LL;  // 1.000 poin

struct Tanggal {
    int hari, bulan, tahun;
};

struct Transaksi {
    int hari;            // indeks tanggal pada array tgl[]
    string nama, alamat;
    long long nominal;   // sekaligus poin dasar (x1000)
    long long kembar;    // bonus tanggal kembar (x1000)
    long long terbalik;  // bonus nama terbalik / palindrom (x1000)
};

struct Donatur {
    string nama, alamat;
    long long nominal, kembar, terbalik;
};

// Data utama dibuat global agar tidak perlu dioper ke setiap fungsi
Transaksi trx[MAX_TRX];
int jumlahTrx = 0;
Tanggal tgl[MAX_HARI];
int jumlahHari = 0;

// ===================== FUNGSI BANTU TEKS & FORMAT =====================

void garis(char simbol = '=', int panjang = 65, ostream& out = cout) {
    out << string(panjang, simbol) << "\n";
}

string trim(const string& s) {
    size_t awal = s.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    return s.substr(awal, s.find_last_not_of(" \t\r\n") - awal + 1);
}

string besar(string s) {
    for (char& c : s) c = toupper((unsigned char)c);
    return s;
}

string padNol(int n, int lebar) {  // 5 -> "05"
    string s = to_string(n);
    while ((int)s.size() < lebar) s = "0" + s;
    return s;
}

string ribuan(long long n) {  // 1234567 -> "1.234.567"
    string s = to_string(n), hasil = "";
    for (int i = 0; i < (int)s.size(); i++) {
        if (i > 0 && ((int)s.size() - i) % 3 == 0) hasil += '.';
        hasil += s[i];
    }
    return hasil;
}

string rupiah(long long n) {
    return "Rp" + ribuan(n);
}

string poin(long long x1000) {  // 1500 -> "1,5"
    string hasil = ribuan(x1000 / 1000);
    if (x1000 % 1000 == 0) return hasil;
    string desimal = to_string(1000 + x1000 % 1000).substr(1);  // 3 digit
    while (desimal.back() == '0') desimal.pop_back();
    return hasil + "," + desimal;
}

long long totalPoin(const Donatur& d) {
    return d.nominal + d.kembar + d.terbalik;
}

void tulisDonasiBencana(ostream& out, long long total) {
    out << "Adapun 25% dari infaq yaitu sebesar " << rupiah(total / 4);
    if (total % 4 != 0) out << "," << (total % 4) * 25;
    out << " akan digunakan sebagai donasi bencana alam\n";
}

// ===================== FUNGSI TANGGAL =====================

int hariDalamBulan(int bulan) {
    return bulan == 2 ? 28 : 30;
}

bool tanggalKembar(const Tanggal& t) {
    return t.hari == t.bulan;
}

string formatTanggal(const Tanggal& t) {
    return padNol(t.hari, 2) + "-" + padNol(t.bulan, 2) + "-" + padNol(t.tahun, 4);
}

bool validasiTanggal(const string& s, Tanggal& hasil, string& pesanError) {
    bool formatBenar = s.size() == 10 && s[2] == '-' && s[5] == '-';
    for (int i = 0; formatBenar && i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) formatBenar = false;
    }
    if (!formatBenar) {
        pesanError = "Format harus DD-MM-YYYY (contoh: 29-01-2027).";
        return false;
    }

    int h = stoi(s.substr(0, 2)), b = stoi(s.substr(3, 2)), th = stoi(s.substr(6, 4));
    if (th < 1) {
        pesanError = "Tahun tidak valid (minimal 0001).";
        return false;
    }
    if (b < 1 || b > 12) {
        pesanError = "Bulan tidak valid (harus 01 sampai 12).";
        return false;
    }
    if (h < 1 || h > hariDalamBulan(b)) {
        pesanError = (b == 2) ? "Bulan Februari hanya memiliki 28 hari (01 sampai 28)."
                            : "Bulan tersebut hanya memiliki 30 hari (01 sampai 30).";
        return false;
    }

    hasil = {h, b, th};
    return true;
}

Tanggal tanggalBerikutnya(Tanggal t) {
    if (++t.hari > hariDalamBulan(t.bulan)) {
        t.hari = 1;
        if (++t.bulan > 12) {
            t.bulan = 1;
            t.tahun++;
        }
    }
    return t;
}

// ===================== FUNGSI INPUT =====================

bool login() {
    string user, pass;
    garis();
    cout << "          LOGIN PENGELOLA KOTAK AMAL\n";
    garis();
    cout << "Username : ";
    cin >> user;
    cout << "Password : ";
    cin >> pass;
    cin.ignore(10000, '\n');

    if (user == "masjid" && pass == "berkahberkah") {
        cout << "\nLogin berhasil!\n\n";
        return true;
    }
    cout << "\nUsername atau password salah. Program berhenti.\n";
    return false;
}

Tanggal inputTanggal() {
    Tanggal t = {1, 1, 2027};
    string s, pesanError;
    while (true) {
        cout << "Input tanggal infaq kotak amal (DD-MM-YYYY): ";
        if (!getline(cin, s)) {
            cout << "\nInput selesai.\n";
            return t;
        }
        if (validasiTanggal(trim(s), t, pesanError)) {
            cout << "\n";
            return t;
        }
        cout << "Tanggal tidak valid! " << pesanError << "\n";
    }
}

string inputTeksWajib(const string& pesan) {
    string s;
    while (true) {
        cout << pesan;
        if (!getline(cin, s)) return "";
        s = trim(s);
        if (!s.empty()) return s;
        cout << "Input tidak boleh kosong. Silakan ulangi.\n";
    }
}

bool inputYaTidak(const string& pesan) {
    string s;
    while (true) {
        cout << pesan;
        if (!getline(cin, s)) return false;
        s = trim(s);
        if (s == "y" || s == "Y") return true;
        if (s == "t" || s == "T") return false;
        cout << "Pilihan tidak valid. Masukkan 'y' atau 't'.\n";
    }
}

// Dipakai untuk nominal dan pilihan menu. Mengembalikan -1 jika input berakhir (EOF).
long long inputAngka(const string& pesan, long long minV, long long maxV) {
    string s;
    while (true) {
        cout << pesan;
        if (!getline(cin, s)) return -1;
        s = trim(s);

        bool semuaDigit = !s.empty() && s.size() <= 15;
        for (char c : s) {
            if (!isdigit((unsigned char)c)) semuaDigit = false;
        }
        if (!semuaDigit) {
            cout << "Input harus berupa angka bulat positif tanpa titik/spasi.\n";
            continue;
        }

        long long nilai = stoll(s);
        if (nilai >= minV && nilai <= maxV) return nilai;
        cout << "Angka harus antara " << minV << " sampai " << maxV << ".\n";
    }
}

// ===================== FUNGSI PENGOLAHAN DATA =====================

bool sama(const string& nama1, const string& alamat1, const string& nama2, const string& alamat2) {
    return besar(nama1) == besar(nama2) && besar(alamat1) == besar(alamat2);
}

int cariDonatur(const Donatur d[], int jml, const string& nama, const string& alamat) {
    for (int i = 0; i < jml; i++) {
        if (sama(d[i].nama, d[i].alamat, nama, alamat)) return i;
    }
    return -1;
}

// Menggabungkan transaksi per donatur. hari = -1 berarti semua tanggal.
int rekap(int hari, Donatur d[]) {
    int jml = 0;
    for (int i = 0; i < jumlahTrx; i++) {
        const Transaksi& t = trx[i];
        if (hari != -1 && t.hari != hari) continue;

        int k = cariDonatur(d, jml, t.nama, t.alamat);
        if (k == -1) {
            k = jml++;
            d[k] = {t.nama, t.alamat, 0, 0, 0};
        }
        d[k].nominal += t.nominal;
        d[k].kembar += t.kembar;
        d[k].terbalik += t.terbalik;
    }
    return jml;
}

// Urut dari nominal terbesar; jika sama, dari total poin terbesar (bubble sort)
void urutkan(Donatur d[], int jml) {
    for (int i = 0; i < jml - 1; i++) {
        for (int j = 0; j < jml - i - 1; j++) {
            if (d[j].nominal < d[j + 1].nominal ||
                (d[j].nominal == d[j + 1].nominal && totalPoin(d[j]) < totalPoin(d[j + 1]))) {
                swap(d[j], d[j + 1]);
            }
        }
    }
}

// Jumlah transaksi, total nominal, dan total poin pada satu tanggal
void totalHari(int h, int& jml, long long& nominal, long long& poinTotal) {
    jml = 0;
    nominal = 0;
    poinTotal = 0;
    for (int i = 0; i < jumlahTrx; i++) {
        if (trx[i].hari != h) continue;
        jml++;
        nominal += trx[i].nominal;
        poinTotal += trx[i].nominal + trx[i].kembar + trx[i].terbalik;
    }
}

void inputDataDonatur(int h) {
    bool kembar = tanggalKembar(tgl[h]);
    int transaksiHariIni = 0;

    while (inputYaTidak("Apakah anda ingin menginputkan data donatur? (y/t): ")) {
        if (transaksiHariIni >= MAX_TRANSAKSI_HARI) {
            cout << "Kapasitas transaksi pada tanggal ini penuh.\n\n";
            break;
        }

        garis('-', 45);
        string nama = inputTeksWajib("Nama    : ");
        if (nama.empty()) break;
        string alamat = inputTeksWajib("Alamat  : ");
        if (alamat.empty()) break;

        Donatur semua[MAX_DONATUR];
        int jml = rekap(-1, semua);
        if (jml >= MAX_DONATUR && cariDonatur(semua, jml, nama, alamat) == -1) {
            cout << "Kapasitas data donatur keseluruhan penuh.\n";
            garis('-', 45);
            cout << "\n";
            continue;
        }

        long long nominal = inputAngka("Nominal : ", 1, MAX_NOMINAL);
        if (nominal <= 0) break;

        // Bonus nama terbalik: nama palindrom (min. 2 huruf), hanya sekali per donatur per tanggal kembar
        string namaBesar = besar(nama);
        bool palindrom = namaBesar.size() >= 2 && string(namaBesar.rbegin(), namaBesar.rend()) == namaBesar;
        bool pertamaHariIni = true;
        for (int i = 0; i < jumlahTrx; i++) {
            if (trx[i].hari == h && sama(trx[i].nama, trx[i].alamat, nama, alamat)) pertamaHariIni = false;
        }

        long long bonusKembar = kembar ? nominal : 0;
        long long bonusTerbalik = (kembar && palindrom && pertamaHariIni) ? BONUS_TERBALIK : 0;
        trx[jumlahTrx++] = {h, nama, alamat, nominal, bonusKembar, bonusTerbalik};
        transaksiHariIni++;

        cout << "Data berhasil disimpan!\n";
        cout << "  Poin dasar (0,1%)   : " << poin(nominal) << " poin\n";
        if (kembar) cout << "  Bonus tgl kembar 2x : +" << poin(bonusKembar) << " poin\n";
        cout << "  Total poin transaksi: " << poin(nominal + bonusKembar) << " poin\n";
        if (bonusTerbalik > 0) {
            cout << "  *** BONUS NAMA TERBALIK (PALINDROM)! ***\n";
            cout << "  " << nama << " (" << alamat << ") mendapat +1.000 poin!\n";
        }
        garis('-', 45);
        cout << "\n";
    }
}

// ===================== FUNGSI LAPORAN =====================

// d harus sudah diurutkan; ket dipakai pada kalimat "Total keseluruhan uang infak ..."
void tulisRingkasan(ostream& out, const Donatur d[], int jml, const string& ket) {
    long long nominal = 0, kembar = 0, terbalik = 0;
    for (int i = 0; i < jml; i++) {
        nominal += d[i].nominal;
        kembar += d[i].kembar;
        terbalik += d[i].terbalik;
    }

    out << "Donatur dengan sumbangan paling besar adalah " << d[0].nama
        << " dari " << d[0].alamat << " sebesar " << rupiah(d[0].nominal) << "\n";
    out << "Total keseluruhan uang infak " << ket << " adalah sebesar " << rupiah(nominal) << "\n";
    tulisDonasiBencana(out, nominal);
    out << "\nRingkasan Poin:\n";
    out << "  - Total poin dasar (0,1%)      : " << poin(nominal) << " poin\n";
    out << "  - Total bonus tanggal kembar   : " << poin(kembar) << " poin\n";
    out << "  - Total bonus nama terbalik    : " << poin(terbalik) << " poin\n";
    out << "  - Total poin seluruh donatur   : " << poin(nominal + kembar + terbalik) << " poin\n";
}

void tulisPeringkat(ostream& out, const Donatur d[], int jml) {
    out << "\nUrutan peringkat donatur:\n";
    for (int i = 0; i < jml; i++) {
        out << "  " << (i + 1) << ". " << d[i].nama << " (" << d[i].alamat << ") - "
            << rupiah(d[i].nominal) << "\n";
        out << "     Poin: " << poin(totalPoin(d[i]))
            << " [Dasar: " << poin(d[i].nominal)
            << " | Bonus Tgl Kembar: " << poin(d[i].kembar)
            << " | Bonus Nama Terbalik: " << poin(d[i].terbalik) << "]\n";
    }
}

void tulisRiwayat(ostream& out, const Donatur d[], int jml) {
    out << "\nRiwayat Transaksi & Bonus Masing-Masing Donatur:\n";
    for (int i = 0; i < jml; i++) {
        out << "  " << (i + 1) << ". " << d[i].nama << " (" << d[i].alamat << ")\n";

        // Transaksi milik donatur ini diambil dengan menyaring array trx[]
        int jumlahTransaksi = 0, jumlahBonus = 0, hariLalu = -1;
        out << "     Riwayat tanggal : ";
        for (int j = 0; j < jumlahTrx; j++) {
            const Transaksi& t = trx[j];
            if (!sama(t.nama, t.alamat, d[i].nama, d[i].alamat)) continue;
            if (t.hari != hariLalu) {
                out << (hariLalu == -1 ? "" : ", ") << formatTanggal(tgl[t.hari]);
                hariLalu = t.hari;
            }
            jumlahTransaksi++;
            jumlahBonus += (t.kembar > 0) + (t.terbalik > 0);
        }

        out << "\n     Transaksi (" << jumlahTransaksi << "):\n";
        for (int j = 0; j < jumlahTrx; j++) {
            const Transaksi& t = trx[j];
            if (!sama(t.nama, t.alamat, d[i].nama, d[i].alamat)) continue;
            out << "       - " << formatTanggal(tgl[t.hari]) << " : " << rupiah(t.nominal)
                << " | Dasar: " << poin(t.nominal) << " poin";
            if (t.kembar > 0) out << " | Bonus Kembar: +" << poin(t.kembar) << " poin";
            out << "\n";
        }

        if (jumlahBonus == 0) {
            out << "     Bonus diterima : Tidak ada\n";
            continue;
        }
        out << "     Bonus diterima (" << jumlahBonus << "):\n";
        for (int j = 0; j < jumlahTrx; j++) {
            const Transaksi& t = trx[j];
            if (!sama(t.nama, t.alamat, d[i].nama, d[i].alamat)) continue;
            string tanggal = formatTanggal(tgl[t.hari]);
            if (t.kembar > 0) {
                out << "       - " << tanggal << " : Bonus poin ganda tanggal kembar (+" << poin(t.kembar) << " poin)\n";
            }
            if (t.terbalik > 0) {
                out << "       - " << tanggal << " : Bonus nama terbalik (palindrom) (+" << poin(t.terbalik) << " poin)\n";
            }
        }
    }
}

void laporanHarian(ostream& out, int h) {
    string tanggal = formatTanggal(tgl[h]);
    bool kembar = tanggalKembar(tgl[h]);

    garis('=', 65, out);
    out << "          LAPORAN INFAQ KOTAK AMAL - TANGGAL " << tanggal << "\n";
    if (kembar) out << "          [TANGGAL KEMBAR - BONUS POIN GANDA 2X]\n";
    garis('=', 65, out);

    Donatur d[MAX_DONATUR];
    int jml = rekap(h, d);
    if (jml == 0) {
        out << "Tidak ada donatur di tanggal " << tanggal << ".\n";
        garis('=', 65, out);
        return;
    }
    urutkan(d, jml);

    out << "Tanggal infak: " << tanggal << "\n";
    tulisRingkasan(out, d, jml, "tanggal " + tanggal);

    if (kembar) {
        out << "\nBonus nama terbalik (palindrom) pada tanggal kembar ini:\n";
        bool ada = false;
        for (int i = 0; i < jumlahTrx; i++) {
            if (trx[i].hari == h && trx[i].terbalik > 0) {
                out << "  - " << trx[i].nama << " (" << trx[i].alamat << ") - palindrom (+1.000 poin)\n";
                ada = true;
            }
        }
        if (!ada) out << "  - Tidak ada bonus nama terbalik.\n";
    }

    tulisPeringkat(out, d, jml);
    garis('=', 65, out);
}

void laporanKeseluruhan(ostream& out) {
    garis('=', 65, out);
    out << "          LAPORAN KESELURUHAN INFAQ KOTAK AMAL\n";
    garis('=', 65, out);

    out << "Daftar tanggal tercatat (" << jumlahHari << " hari): ";
    for (int i = 0; i < jumlahHari; i++) {
        if (i > 0) out << ", ";
        out << formatTanggal(tgl[i]) << (tanggalKembar(tgl[i]) ? "*" : "");
    }
    out << "\n(* = tanggal kembar)\n\n";

    Donatur d[MAX_DONATUR];
    int jml = rekap(-1, d);
    if (jml == 0) {
        out << "Tidak ada data donatur yang tercatat.\n";
        garis('=', 65, out);
        return;
    }
    urutkan(d, jml);

    tulisRingkasan(out, d, jml, "(" + to_string(jumlahHari) + " hari)");
    tulisPeringkat(out, d, jml);
    tulisRiwayat(out, d, jml);
    garis('=', 65, out);
}

void tulisSemuaLaporan(ostream& out) {
    for (int i = 0; i < jumlahHari; i++) {
        laporanHarian(out, i);
        out << "\n";
    }
    laporanKeseluruhan(out);
}

void simpanLaporan() {
    ofstream file("laporan_infaq.txt");
    if (!file.is_open()) {
        cout << "Gagal menyimpan laporan ke file.\n";
        return;
    }
    tulisSemuaLaporan(file);
    cout << "Laporan berhasil disimpan ke file: laporan_infaq.txt\n";
}

void menuLaporan() {
    while (true) {
        cout << "\n";
        garis('=', 45);
        cout << "          MENU LAPORAN KOTAK AMAL\n";
        garis('=', 45);
        cout << "1. Lihat Laporan Per Tanggal\n";
        cout << "2. Lihat Laporan Keseluruhan\n";
        cout << "3. Lihat Laporan Lengkap (Semua + Keseluruhan)\n";
        cout << "4. Simpan Ulang Laporan ke laporan_infaq.txt\n";
        cout << "0. Keluar\n";
        garis('=', 45);

        int pilihan = (int)inputAngka("Pilih menu (0-4): ", 0, 4);
        if (pilihan <= 0) {
            cout << "Terima kasih telah menggunakan Manajemen Kotak Amal.\n";
            break;
        }

        if (pilihan == 1) {
            cout << "\nPilih tanggal yang ingin ditampilkan:\n";
            for (int i = 0; i < jumlahHari; i++) {
                int jml;
                long long nominal, poinTotal;
                totalHari(i, jml, nominal, poinTotal);
                cout << "  " << (i + 1) << ". " << formatTanggal(tgl[i])
                    << (tanggalKembar(tgl[i]) ? " [Tanggal Kembar]" : "")
                    << " (" << jml << " transaksi, " << rupiah(nominal) << ")\n";
            }
            cout << "  0. Kembali\n";

            int idx = (int)inputAngka("Nomor tanggal: ", 0, jumlahHari);
            if (idx > 0) {
                cout << "\n";
                laporanHarian(cout, idx - 1);
            }
        } else if (pilihan == 2) {
            cout << "\n";
            laporanKeseluruhan(cout);
        } else if (pilihan == 3) {
            cout << "\n";
            tulisSemuaLaporan(cout);
            simpanLaporan();
        } else {
            simpanLaporan();
        }
    }
}

int main() {
    if (!login()) return 0;

    Tanggal sekarang = inputTanggal();

    while (jumlahHari < MAX_HARI) {
        int h = jumlahHari++;
        tgl[h] = sekarang;
        string tanggal = formatTanggal(sekarang);

        garis();
        cout << "INPUT INFAQ TANGGAL " << tanggal;
        if (tanggalKembar(sekarang)) cout << " [TANGGAL KEMBAR - BONUS POIN 2X!]";
        cout << "\n";
        garis();

        inputDataDonatur(h);

        int jml;
        long long nominal, poinTotal;
        totalHari(h, jml, nominal, poinTotal);
        cout << "Ringkasan tanggal " << tanggal << ": " << jml << " transaksi | Total infak "
            << rupiah(nominal) << " | Total poin " << poin(poinTotal) << " poin\n\n";

        if (jumlahHari >= MAX_HARI) {
            cout << "Batas maksimum " << MAX_HARI << " hari telah tercapai.\n";
            break;
        }
        if (!inputYaTidak("Apakah anda ingin melanjutkan ke tanggal berikutnya? (y/t): ")) break;

        Tanggal lama = sekarang;
        sekarang = tanggalBerikutnya(sekarang);
        cout << "Berpindah tanggal otomatis: " << formatTanggal(lama)
            << " -> " << formatTanggal(sekarang) << "\n\n";
    }

    // Simpan laporan lengkap otomatis setelah selesai input, lalu tampilkan menu laporan
    cout << "\n";
    simpanLaporan();
    menuLaporan();

    return 0;
}
