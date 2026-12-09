# Flowchart Program Kotak Amal

```mermaid
flowchart TD
    Start(["Mulai"]) --> Login[/"Input username dan password"/]
    Login --> CekLogin{"username == 'masjid' dan password == 'berkahberkah'?"}

    CekLogin -- Tidak --> LoginGagal[/"Tampilkan pesan login gagal"/]
    LoginGagal --> End(["Selesai"])

    CekLogin -- Ya --> LoginSukses[/"Tampilkan pesan login berhasil"/]
    LoginSukses --> Init["Inisialisasi daftar donatur dan jumlah = 0"]
    Init --> InputTgl[/"Input tanggal infaq kotak amal"/]
    InputTgl --> TanyaInput[/"Tanya dan input pilihan (y atau t)"/]

    TanyaInput --> CekPilih{"pilihan == 'y' atau 'Y'?"}
    CekPilih -- Ya --> CekPenuh{"jumlah >= 100?"}
    CekPenuh -- Ya --> Penuh[/"Tampilkan kapasitas penuh"/]
    Penuh --> CekKosong

    CekPenuh -- Tidak --> InputData[/"Input nama, alamat, nominal"/]
    InputData --> Cari["Cari donatur dengan nama dan alamat sama"]
    Cari --> CekAda{"Donatur ditemukan?"}
    CekAda -- Ya --> Gabung["Tambahkan nominal ke data yang ada"]
    CekAda -- Tidak --> Tambah["Simpan sebagai donatur baru, jumlah++"]
    Gabung --> Simpan[/"Tampilkan: Data berhasil disimpan"/]
    Tambah --> Simpan
    Simpan --> TanyaInput

    CekPilih -- Tidak --> CekKosong{"jumlah == 0?"}
    CekKosong -- Ya --> Kosong[/"Tampilkan tidak ada donatur di tanggal tersebut"/]
    Kosong --> SimpanFile["Simpan laporan ke file laporan_infaq.txt"]
    SimpanFile --> InfoFile[/"Tampilkan status simpan laporan ke file"/]
    InfoFile --> End

    CekKosong -- Tidak --> Urut["Urutkan donatur descending berdasarkan nominal"]
    Urut --> Hitung["Hitung total infak dan 25% donasi bencana"]
    Hitung --> Tampil[/"Tampilkan donatur terbesar, total, 25% donasi, dan peringkat (formatRupiah)"/]
    Tampil --> SimpanFile
```
