# Flowchart Program Segitiga

```mermaid
flowchart TD
    Start(["Mulai"]) --> Input[/"Input s.tinggi dan s.karakter (inputSegitiga)"/]
    
    %% Proses Cetak ke Layar
    Input --> CallLayar["Panggil cetakSegitiga(s)"]
    CallLayar --> InitI1["i = 1"]
    InitI1 --> CekI1{"i <= s.tinggi?"}
    
    CekI1 -- Ya --> InitJ1_1["j = 1"]
    InitJ1_1 --> CekJ1_1{"j <= s.tinggi - i?"}
    CekJ1_1 -- Ya --> Spasi1_1[/"Cetak spasi ke layar"/]
    Spasi1_1 --> IncJ1_1["j++"]
    IncJ1_1 --> CekJ1_1
    
    CekJ1_1 -- Tidak --> InitJ1_2["j = 1"]
    InitJ1_2 --> CekJ1_2{"j <= i?"}
    CekJ1_2 -- Ya --> Kar1[/"Cetak s.karakter ke layar"/]
    Kar1 --> CekSpasi1{"j < i?"}
    CekSpasi1 -- Ya --> Spasi1_2[/"Cetak spasi ke layar"/]
    Spasi1_2 --> IncJ1_2["j++"]
    CekSpasi1 -- Tidak --> IncJ1_2
    IncJ1_2 --> CekJ1_2
    
    CekJ1_2 -- Tidak --> NewLine1[/"Cetak baris baru ke layar"/]
    NewLine1 --> IncI1["i++"]
    IncI1 --> CekI1

    %% Proses Simpan ke File
    CekI1 -- Tidak --> CallFile["Panggil simpanSegitigaKeFile(s)"]
    CallFile --> BukaFile["Buka file 'hasil_segitiga.txt'"]
    BukaFile --> CekFile{"File berhasil dibuka?"}
    
    CekFile -- Tidak --> PesanGagal[/"Tampilkan 'Gagal menyimpan hasil ke file.'"/]
    PesanGagal --> End(["Selesai"])
    
    CekFile -- Ya --> TulisFile["Tulis pola segitiga ke file (cetakSegitigaKeStream)"]
    TulisFile --> TutupFile["Tutup file"]
    TutupFile --> PesanSukses[/"Tampilkan 'Hasil segitiga berhasil disimpan ke file: hasil_segitiga.txt'"/]
    PesanSukses --> End
```
