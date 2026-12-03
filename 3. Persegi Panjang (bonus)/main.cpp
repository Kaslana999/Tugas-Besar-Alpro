#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAX_COORD = 10001;

struct PersegiPanjang {
    int a; // sisi terpendek
    int b; // sisi terpanjang
};

bool bandingkan(const PersegiPanjang& p, const PersegiPanjang& q) {
    if (p.a != q.a) {
        return p.a < q.a;
    }
    return p.b < q.b;
}

class FenwickTree {
private:
    vector<int> bit;
    int n;

public:
    FenwickTree(int size) : bit(size + 1, 0), n(size) {}

    void tambah(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] += val;
        }
    }

    int jumlahPrefix(int idx) const {
        int sum = 0;
        for (; idx > 0; idx -= idx & -idx) {
            sum += bit[idx];
        }
        return sum;
    }
};

int main() {
    int n;
    cout << "Masukkan jumlah persegi panjang (N): ";
    if (!(cin >> n)) {
        return 0;
    }

    vector<PersegiPanjang> daftar(n);
    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        cout << "Persegi panjang ke-" << (i + 1) << " (x1 y1 x2 y2): ";
        cin >> x1 >> y1 >> x2 >> y2;
        int w = x2 - x1;
        int h = y2 - y1;
        if (w < 0) w = -w;
        if (h < 0) h = -h;
        daftar[i].a = (w < h) ? w : h;
        daftar[i].b = (w > h) ? w : h;
    }

    sort(daftar.begin(), daftar.end(), bandingkan);

    FenwickTree bit(MAX_COORD);
    long long tidakKomparabel = 0;
    int totalTerpasang = 0;

    int i = 0;
    while (i < n) {
        int j = i;
        while (j < n && daftar[j].a == daftar[i].a) {
            // Hitung persegi panjang sebelumnya (a_prev < a) yang memiliki b_prev > b
            int leqB = bit.jumlahPrefix(daftar[j].b + 1);
            tidakKomparabel += (totalTerpasang - leqB);
            j++;
        }

        // Masukkan seluruh grup dengan nilai a yang sama ke Fenwick Tree
        for (int k = i; k < j; k++) {
            bit.tambah(daftar[k].b + 1, 1);
            totalTerpasang++;
        }

        i = j;
    }

    cout << "Jumlah pasangan persegi panjang yang tidak komparabel: "
         << tidakKomparabel << "\n";

    return 0;
}
