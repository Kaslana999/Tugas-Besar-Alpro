# Pseudocode Program Segitiga

```text
// Definisi Tipe Data Terstruktur
TIPE Segitiga : RECORD
    tinggi   : INTEGER
    karakter : CHAR
END RECORD

// Fungsi untuk membaca input pengguna
FUNGSI inputSegitiga() -> Segitiga
DEKLARASI
    s : Segitiga
ALGORITMA
    TAMPILKAN "Masukkan bilangan bulat: "
    BACA s.tinggi
    TAMPILKAN "Masukkan karakter: "
    BACA s.karakter
    KEMBALIKAN s
END FUNGSI

// Prosedur helper untuk mencetak pola ke stream (layar atau file)
PROSEDUR cetakSegitigaKeStream(out : OUTPUT_STREAM, s : Segitiga)
DEKLARASI
    i, j : INTEGER
ALGORITMA
    UNTUK i <- 1 SAMPAI s.tinggi LAKUKAN
        // Cetak spasi sebelah kiri
        UNTUK j <- 1 SAMPAI (s.tinggi - i) LAKUKAN
            TULIS " " KE out
        END UNTUK
        
        // Cetak karakter beserta spasi pemisah di tengah
        UNTUK j <- 1 SAMPAI i LAKUKAN
            TULIS s.karakter KE out
            JIKA j < i MAKA
                TULIS " " KE out
            END JIKA
        END UNTUK
        
        TULIS BARIS_BARU KE out
    END UNTUK
END PROSEDUR

// Prosedur untuk menampilkan segitiga ke konsol/layar
PROSEDUR cetakSegitiga(s : Segitiga)
ALGORITMA
    PANGGIL cetakSegitigaKeStream(LAYAR_KONSOL, s)
END PROSEDUR

// Prosedur untuk menyimpan segitiga ke file eksternal
PROSEDUR simpanSegitigaKeFile(s : Segitiga)
DEKLARASI
    file : FILE_KELUARAN
ALGORITMA
    BUKA file DENGAN NAMA "hasil_segitiga.txt"
    
    JIKA file TIDAK_TERBUKA MAKA
        TAMPILKAN "Gagal menyimpan hasil ke file."
        KELUAR PROSEDUR
    END JIKA
    
    PANGGIL cetakSegitigaKeStream(file, s)
    TUTUP file
    TAMPILKAN "Hasil segitiga berhasil disimpan ke file: hasil_segitiga.txt"
END PROSEDUR

// Program Utama
ALGORITMA UTAMA
DEKLARASI
    s : Segitiga
ALGORITMA
    s <- PANGGIL inputSegitiga()
    PANGGIL cetakSegitiga(s)
    PANGGIL simpanSegitigaKeFile(s)
END PROGRAM
```
