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

// Prosedur untuk mencetak pola segitiga
void cetakSegitiga(const Segitiga& s) {
    for (int i = 1; i <= s.tinggi; i++) {
        for (int j = 1; j <= s.tinggi - i; j++) {
            cout << " ";
        }
        for (int j = 1; j <= i; j++) {
            cout << s.karakter;
            if (j < i) {
                cout << " ";
            }
        }
        cout << "\n";
    }
}

int main() {
    Segitiga s = inputSegitiga();
    cetakSegitiga(s);

    return 0;
} 
