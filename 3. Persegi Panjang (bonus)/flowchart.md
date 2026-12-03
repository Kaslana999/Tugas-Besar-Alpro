# Flowchart Program Persegi Panjang

```mermaid
flowchart TD
    Start(["Mulai"]) --> InputN["Input jumlah persegi panjang N"]
    InputN --> LoopInput["Untuk i = 0 sampai N - 1: input x1, y1, x2, y2"]
    LoopInput --> Norm["Hitung w = |x2 - x1|, h = |y2 - y1|, lalu a = min(w, h) dan b = max(w, h)"]
    Norm --> Sort["Urutkan daftar berdasarkan a menaik (jika sama, b menaik)"]
    Sort --> Init["Inisialisasi FenwickTree, tidakKomparabel = 0, totalTerpasang = 0, i = 0"]

    Init --> CekLoop{"i < N?"}
    CekLoop -- Tidak --> Output["Tampilkan tidakKomparabel"]
    Output --> End(["Selesai"])

    CekLoop -- Ya --> SetJ["j = i"]
    SetJ --> CekGrup{"j < N dan daftar[j].a == daftar[i].a?"}
    CekGrup -- Ya --> Query["leqB = bit.jumlahPrefix(daftar[j].b + 1)"]
    Query --> Hitung["tidakKomparabel += (totalTerpasang - leqB), lalu j++"]
    Hitung --> CekGrup

    CekGrup -- Tidak --> LoopInsert["Untuk k = i sampai j - 1: bit.tambah(daftar[k].b + 1, 1) dan totalTerpasang++"]
    LoopInsert --> UpdateI["i = j"]
    UpdateI --> CekLoop
```
