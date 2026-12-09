#include <fstream>
#include <iostream>
using namespace std;

// Tipe data terstruktur
struct Segitiga {
    int tinggi;
    char karakter;
};

// Fungsi untuk membaca input data segitiga
Segitiga inputSegitiga() {
    Segitiga s;
    cout << "Masukkan bilangan bulat: ";
    cin >> s.tinggi;
    cout << "Masukkan karakter: ";
    cin >> s.karakter;
    return s;
}

// Fungsi untuk menghitung jumlah karakter pada baris tertentu
int hitungJumlahKarakter(int baris) {
    return 2 * baris - 1;
}

// Prosedur helper untuk menulis pola segitiga ke stream (layar atau file)
void cetakSegitigaKeStream(ostream& out, const Segitiga& s) {
    for (int i = 1; i <= s.tinggi; i++) {
        for (int j = 1; j <= s.tinggi - i; j++) {
            out << " ";
        }
        for (int j = 1; j <= hitungJumlahKarakter(i); j++) {
            out << s.karakter;
        }
        out << "\n";
    }
}

// Prosedur untuk mencetak pola segitiga ke layar
void cetakSegitiga(const Segitiga& s) {
    cetakSegitigaKeStream(cout, s);
}

// Prosedur untuk menyimpan pola segitiga ke file .txt
void simpanSegitigaKeFile(const Segitiga& s) {
    ofstream file("hasil_segitiga.txt");
    if (!file.is_open()) {
        cout << "Gagal menyimpan hasil ke file.\n";
        return;
    }

    cetakSegitigaKeStream(file, s);
    file.close();
    cout << "Hasil segitiga berhasil disimpan ke file: hasil_segitiga.txt\n";
}

int main() {
    Segitiga s = inputSegitiga();
    cetakSegitiga(s);
    simpanSegitigaKeFile(s);

    return 0;
}
