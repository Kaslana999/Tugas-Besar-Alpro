#include <iostream>
using namespace std;

// Tipe data terstruktur
struct Segitiga {
    int tinggi;
    char simbol;
};

// Prosedur: membaca input ke dalam struct
void bacaData(Segitiga &s) {
    cout << "Masukkan bilangan bulat: \n";
    cin >> s.tinggi;

    cout << "Masukkan karakter: \n";
    cin >> s.simbol;
}

// Fungsi: jumlah spasi di depan pada baris ke-i
int hitungSpasi(int n, int baris) {
    return n - baris;
}

// Fungsi: jumlah karakter pada baris ke-i
int hitungKarakter(int baris) {
    return 2 * baris - 1;
}

// Prosedur: mencetak satu baris
void cetakBaris(int spasi, int jumlah, char simbol) {
    for (int j = 1; j <= spasi; j++) {
        cout << " ";
    }
    for (int j = 1; j <= jumlah; j++) {
        cout << simbol;
    }
    cout << "\n";
}

// Prosedur: mencetak seluruh segitiga
void cetakSegitiga(Segitiga s) {
    for (int i = 1; i <= s.tinggi; i++) {
        cetakBaris(hitungSpasi(s.tinggi, i),
                   hitungKarakter(i),
                   s.simbol);
    }
}

int main() {
    Segitiga s;
    bacaData(s);
    cetakSegitiga(s);
    return 0;
}
