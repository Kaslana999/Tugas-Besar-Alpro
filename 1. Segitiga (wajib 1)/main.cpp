#include <iostream>
using namespace std;

int main() {
    int i, j, n;
    char m;

    cout << "Masukkan bilangan bulat: \n";
    cin >> n;

    cout << "Masukkan karakter: \n";
    cin >> m;

    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n - i; j++) {
            cout << " ";
        }
        for (j = 1; j <= (2 * i - 1); j++) {
            cout << m;
        }
        cout << "\n";
    }

    return 0;
}