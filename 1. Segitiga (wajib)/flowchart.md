# Flowchart Program Segitiga

```mermaid
flowchart TD
    Start(["Mulai"]) --> Input[/"Input s.tinggi dan s.karakter (inputSegitiga)"/]
    Input --> InitI["i = 1"]

    InitI --> CekI{"i <= s.tinggi?"}
    CekI -- Tidak --> End(["Selesai"])

    CekI -- Ya --> InitJ1["j = 1"]
    InitJ1 --> CekJ1{"j <= s.tinggi - i?"}
    CekJ1 -- Ya --> CetakSpasi1[/"Cetak spasi"/]
    CetakSpasi1 --> IncJ1["j++"]
    IncJ1 --> CekJ1

    CekJ1 -- Tidak --> InitJ2["j = 1"]
    InitJ2 --> CekJ2{"j <= i?"}
    CekJ2 -- Ya --> CetakKarakter[/"Cetak s.karakter"/]
    CetakKarakter --> CekSpasiTengah{"j < i?"}
    CekSpasiTengah -- Ya --> CetakSpasi2[/"Cetak spasi"/]
    CetakSpasi2 --> IncJ2["j++"]
    CekSpasiTengah -- Tidak --> IncJ2
    IncJ2 --> CekJ2

    CekJ2 -- Tidak --> NewLine[/"Cetak baris baru"/]
    NewLine --> IncI["i++"]
    IncI --> CekI
```
