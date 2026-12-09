# Flowchart Program Persegi Panjang

```mermaid
flowchart TD
    Start(["Mulai"]) --> InputN[/"Input jumlah persegi panjang N"/]
    InputN --> CekN{"N < 1 atau N > MAX_N?"}
    CekN -- Ya --> End(["Selesai"])
    CekN -- Tidak --> InitInput["i = 0"]

    InitInput --> CekInput{"i < N?"}
    CekInput -- Ya --> InputKoord[/"Input x1, y1, x2, y2"/]
    InputKoord --> Norm["Hitung w = |x2 - x1|, h = |y2 - y1|, a = min(w, h), b = max(w, h), id = i + 1"]
    Norm --> TampilNorm[/"Tampilkan hasil normalisasi ukuran (a, b)"/]
    TampilNorm --> IncInput["i++"]
    IncInput --> CekInput

    CekInput -- Tidak --> InitHasil["tidakKomparabel = 0, i = 0"]
    InitHasil --> CekI{"i <= N - 2?"}
    CekI -- Tidak --> Output[/"Tampilkan jumlah pasangan tidak komparabel"/]
    Output --> SimpanFile["Simpan hasil ke file hasil_persegi_panjang.txt"]
    SimpanFile --> InfoFile[/"Tampilkan status simpan hasil ke file"/]
    InfoFile --> End

    CekI -- Ya --> InitJ["j = i + 1"]
    InitJ --> CekJ{"j < N?"}
    CekJ -- Tidak --> IncI["i++"]
    IncI --> CekI

    CekJ -- Ya --> CekKomp{"apakahKomparabel(daftar[i], daftar[j])?"}
    CekKomp -- Ya --> TampilKomp[/"Tampilkan pasangan Komparabel"/]
    CekKomp -- Tidak --> Tambah["tidakKomparabel++"]
    Tambah --> TampilTidak[/"Tampilkan pasangan TIDAK komparabel"/]

    TampilKomp --> IncJ["j++"]
    TampilTidak --> IncJ
    IncJ --> CekJ
```
