# Flowchart Program Segitiga

```mermaid
flowchart TD
    Start(["Mulai"]) --> Input[/"Input s.tinggi dan s.karakter (inputSegitiga)"/]
    Input --> InitI["i = 1"]

    InitI --> CekI{"i <= s.tinggi?"}
    CekI -- Tidak --> SimpanFile["Simpan pola segitiga ke file hasil_segitiga.txt"]
    SimpanFile --> InfoFile[/"Tampilkan status simpan hasil ke file"/]
    InfoFile --> End(["Selesai"])

    CekI -- Ya --> InitJ1["j = 1"]
    InitJ1 --> CekJ1{"j <= s.tinggi - i?"}
    CekJ1 -- Ya --> CetakSpasi[/"Cetak spasi"/]
    CetakSpasi --> IncJ1["j++"]
    IncJ1 --> CekJ1

    CekJ1 -- Tidak --> InitJ2["j = 1"]
    InitJ2 --> CekJ2{"j <= hitungJumlahKarakter(i)?"}
    CekJ2 -- Ya --> CetakM[/"Cetak s.karakter"/]
    CetakM --> IncJ2["j++"]
    IncJ2 --> CekJ2

    CekJ2 -- Tidak --> NewLine[/"Cetak baris baru"/]
    NewLine --> IncI["i++"]
    IncI --> CekI
```
