# Flowchart Program Segitiga

```mermaid
flowchart TD
    Start(["Mulai"]) --> InputN["Input bilangan bulat n"]
    InputN --> InputM["Input karakter m"]
    InputM --> InitI["i = 1"]

    InitI --> CekI{"i <= n?"}
    CekI -- Tidak --> End(["Selesai"])

    CekI -- Ya --> InitJ1["j = 1"]
    InitJ1 --> CekJ1{"j <= n - i?"}
    CekJ1 -- Ya --> CetakSpasi["Cetak spasi, lalu j++"]
    CetakSpasi --> CekJ1

    CekJ1 -- Tidak --> InitJ2["j = 1"]
    InitJ2 --> CekJ2{"j <= 2 * i - 1?"}
    CekJ2 -- Ya --> CetakM["Cetak karakter m, lalu j++"]
    CetakM --> CekJ2

    CekJ2 -- Tidak --> NewLine["Cetak baris baru, lalu i++"]
    NewLine --> CekI
```
