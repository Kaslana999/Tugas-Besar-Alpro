# Flowchart Program Segitiga

```mermaid
flowchart TD
    Start(["Mulai"]) --> Input["Panggil fungsi inputSegitiga() untuk mengisi tinggi dan karakter"]
    Input --> Cetak["Panggil prosedur cetakSegitiga(s)"]
    Cetak --> InitI["i = 1"]

    InitI --> CekI{"i <= s.tinggi?"}
    CekI -- Tidak --> End(["Selesai"])

    CekI -- Ya --> InitJ1["j = 1"]
    InitJ1 --> CekJ1{"j <= s.tinggi - i?"}
    CekJ1 -- Ya --> CetakSpasi["Cetak spasi, lalu j++"]
    CetakSpasi --> CekJ1

    CekJ1 -- Tidak --> InitJ2["j = 1"]
    InitJ2 --> CekJ2{"j <= hitungJumlahKarakter(i)?"}
    CekJ2 -- Ya --> CetakM["Cetak s.karakter, lalu j++"]
    CetakM --> CekJ2

    CekJ2 -- Tidak --> NewLine["Cetak baris baru, lalu i++"]
    NewLine --> CekI
```
