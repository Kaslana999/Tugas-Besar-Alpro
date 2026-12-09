#include <fstream>
#include <iostream>

using namespace std;

const int MAX_N = 10000;

struct PersegiPanjang {
    int id; // nomor urut input (1..N)
    int a;  // sisi terpendek
    int b;  // sisi terpanjang
};

// Prosedur untuk membaca input dan menormalisasi ukuran (rotasi/translasi)
void inputPersegiPanjang(PersegiPanjang daftar[], int n) {
    cout << "\n--- Proses Input & Normalisasi Ukuran (Rotasi/Translasi) ---\n";
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cout << "Persegi panjang ke-" << (i + 1) << " (x1 y1 x2 y2): ";
        cin >> x1 >> y1 >> x2 >> y2;

        int w = x2 - x1;
        int h = y2 - y1;
        if (w < 0) w = -w;
        if (h < 0) h = -h;

        daftar[i].id = i + 1;
        daftar[i].a = (w < h) ? w : h;
        daftar[i].b = (w > h) ? w : h;

        if (n <= 50) {
            cout << "  -> R" << daftar[i].id
                << ": lebar = " << w << ", tinggi = " << h
                << " => ukuran (a, b) = (" << daftar[i].a << ", " << daftar[i].b << ")\n";
        }
    }
}

// Fungsi untuk mengecek apakah dua persegi panjang komparabel
bool apakahKomparabel(const PersegiPanjang& p, const PersegiPanjang& q) {
    return (p.a <= q.a && p.b <= q.b) || (q.a <= p.a && q.b <= p.b);
}

// Fungsi helper untuk memproses pasangan dan menulis detailnya ke stream
long long prosesPasanganKeStream(ostream& out, const PersegiPanjang daftar[], int n, bool tampilDetail) {
    long long tidakKomparabel = 0;

    if (tampilDetail) {
        out << "\n--- Proses Pengecekan Setiap Pasangan ---\n";
    }

    for (int i = 0; i <= n - 2; i++) {
        for (int j = i + 1; j < n; j++) {
            bool komparabel = apakahKomparabel(daftar[i], daftar[j]);
            if (!komparabel) {
                tidakKomparabel++;
            }

            if (tampilDetail) {
                out << "  R" << daftar[i].id << " (" << daftar[i].a << ", " << daftar[i].b << ") vs "
                    << "R" << daftar[j].id << " (" << daftar[j].a << ", " << daftar[j].b << ") -> ";
                if (komparabel) {
                    out << "Komparabel\n";
                } else {
                    out << "TIDAK komparabel (Total sementara: " << tidakKomparabel << ")\n";
                }
            }
        }
    }

    return tidakKomparabel;
}

// Fungsi untuk menghitung jumlah pasangan yang tidak komparabel
long long hitungTidakKomparabel(const PersegiPanjang daftar[], int n) {
    return prosesPasanganKeStream(cout, daftar, n, n <= 50);
}

// Prosedur untuk menyimpan hasil perhitungan ke file .txt
void simpanHasilKeFile(const PersegiPanjang daftar[], int n, long long hasil) {
    ofstream file("hasil_persegi_panjang.txt");
    if (!file.is_open()) {
        cout << "Gagal menyimpan hasil ke file.\n";
        return;
    }

    file << "=== HASIL PERHITUNGAN PERSEGI PANJANG ===\n";
    if (n <= 50) {
        file << "\n--- Ukuran Setelah Normalisasi ---\n";
        for (int i = 0; i < n; i++) {
            file << "  R" << daftar[i].id << " => ukuran (a, b) = ("
                << daftar[i].a << ", " << daftar[i].b << ")\n";
        }
        prosesPasanganKeStream(file, daftar, n, true);
    }

    file << "\nJumlah pasangan persegi panjang yang tidak komparabel: "
        << hasil << "\n";
    file.close();
    cout << "Hasil berhasil disimpan ke file: hasil_persegi_panjang.txt\n";
}

int main() {
    int n;
    cout << "Masukkan jumlah persegi panjang (N): ";
    if (!(cin >> n) || n < 1 || n > MAX_N) {
        return 0;
    }

    PersegiPanjang daftar[MAX_N];
    inputPersegiPanjang(daftar, n);

    long long hasil = hitungTidakKomparabel(daftar, n);

    cout << "\nJumlah pasangan persegi panjang yang tidak komparabel: "
        << hasil << "\n";

    simpanHasilKeFile(daftar, n, hasil);

    return 0;
}
