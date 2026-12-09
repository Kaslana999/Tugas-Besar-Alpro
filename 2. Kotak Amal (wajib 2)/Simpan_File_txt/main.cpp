#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

const int MAX_DONATUR = 100;

struct Donatur {
    string nama;
    string alamat;
    long long nominal;
};

void cetakGaris(char simbol = '=', int panjang = 65, ostream& out = cout) {
    out << string(panjang, simbol) << "\n";
}

string formatRupiah(long long angka) {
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
    return "Rp" + hasil;
}

// Proses Validasi
bool login() {
    string username, password;

    cetakGaris();
    cout << "          LOGIN PENGELOLA KOTAK AMAL\n";
    cetakGaris();

    cout << "Username : ";
    cin >> username;
    cout << "Password : ";
    cin >> password;

    if (username == "masjid" && password == "berkahberkah") {
        cout << "\nLogin berhasil!\n\n";
        return true;
    } else {
        cout << "\nUsername atau password salah. Program berhenti.\n";
        return false;
    }
}

// Proses Input
string inputTanggal() {
    string tanggal;
    cout << "Input tanggal infaq kotak amal: ";
    getline(cin >> ws, tanggal);
    cout << "\n";
    return tanggal;
}

int cariDonatur(const Donatur daftar[], int jumlah, const string& nama, const string& alamat) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nama == nama && daftar[i].alamat == alamat) {
            return i;
        }
    }
    return -1;
}

void inputDataDonatur(Donatur daftar[], int& jumlah) {
    char pilihan;

    while (true) {
        cout << "Apakah anda ingin menginputkan data donatur? (y/t): ";
        cin >> pilihan;

        if (pilihan != 'y' && pilihan != 'Y') {
            break;
        }

        if (jumlah >= MAX_DONATUR) {
            cout << "Kapasitas data donatur penuh.\n\n";
            break;
        }

        string nama, alamat;
        long long nominal;

        cetakGaris('-', 35);
        cout << "Nama    : ";
        getline(cin >> ws, nama);
        cout << "Alamat  : ";
        getline(cin >> ws, alamat);
        cout << "Nominal : ";
        cin >> nominal;

        int idx = cariDonatur(daftar, jumlah, nama, alamat);
        if (idx != -1) {
            daftar[idx].nominal += nominal;
        } else {
            daftar[jumlah].nama = nama;
            daftar[jumlah].alamat = alamat;
            daftar[jumlah].nominal = nominal;
            jumlah++;
        }

        cout << "Data berhasil disimpan\n";
        cetakGaris('-', 35);
        cout << "\n";
    }
}

// Proses Pengurutan & Output
void urutkanDonatur(Donatur daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (daftar[j].nominal < daftar[j + 1].nominal) {
                Donatur temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

void tulisLaporanKeStream(ostream& out, const Donatur daftar[], int jumlah, const string& tanggal, long long total) {
    cetakGaris('=', 65, out);
    out << "          LAPORAN INFAQ KOTAK AMAL\n";
    cetakGaris('=', 65, out);

    if (jumlah == 0) {
        out << "Tidak ada donatur di tanggal " << tanggal << ".\n";
        cetakGaris('=', 65, out);
        return;
    }

    out << "Donatur dengan sumbangan paling besar adalah " << daftar[0].nama
        << " dari " << daftar[0].alamat
        << " sebesar " << formatRupiah(daftar[0].nominal) << "\n";

    out << "Total keseluruhan uang infak tanggal " << tanggal
        << " adalah sebesar " << formatRupiah(total) << "\n";

    out << "Adapun 25% dari infaq yaitu sebesar " << formatRupiah(total / 4);
    if (total % 4 != 0) {
        out << "," << ((total % 4) * 25);
    }
    out << " akan digunakan sebagai donasi bencana alam\n\n";

    out << "Urutan peringkat donatur:\n";
    for (int i = 0; i < jumlah; i++) {
        out << "  " << (i + 1) << ". " << daftar[i].nama
            << " (" << daftar[i].alamat << ") - " << formatRupiah(daftar[i].nominal) << "\n";
    }
    cetakGaris('=', 65, out);
}

void simpanLaporanKeFile(const Donatur daftar[], int jumlah, const string& tanggal, long long total) {
    ofstream file("laporan_infaq.txt");
    if (!file.is_open()) {
        cout << "Gagal menyimpan laporan ke file.\n";
        return;
    }

    tulisLaporanKeStream(file, daftar, jumlah, tanggal, total);
    file.close();
    cout << "Laporan berhasil disimpan ke file: laporan_infaq.txt\n";
}

void tampilkanLaporan(Donatur daftar[], int jumlah, const string& tanggal) {
    long long total = 0;
    if (jumlah > 0) {
        urutkanDonatur(daftar, jumlah);
        for (int i = 0; i < jumlah; i++) {
            total += daftar[i].nominal;
        }
    }

    cout << "\n";
    tulisLaporanKeStream(cout, daftar, jumlah, tanggal, total);
    simpanLaporanKeFile(daftar, jumlah, tanggal, total);
}

int main() {
    if (!login()) {
        return 0;
    }

    Donatur daftar[MAX_DONATUR];
    int jumlah = 0;
    string tanggal = inputTanggal();

    inputDataDonatur(daftar, jumlah);
    tampilkanLaporan(daftar, jumlah, tanggal);

    return 0;
}
