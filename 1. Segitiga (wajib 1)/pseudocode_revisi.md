KAMUS GLOBAL
  type Segitiga : < tinggi : integer,
                    simbol : character >

FUNGSI hitungSpasi (input n, baris : integer) -> integer
ALGORITMA
  -> n - baris

FUNGSI hitungKarakter (input baris : integer) -> integer
ALGORITMA
  -> 2 * baris - 1

PROSEDUR bacaData (output s : Segitiga)
ALGORITMA
  output("Masukkan bilangan bulat:")
  input(s.tinggi)
  output("Masukkan karakter:")
  input(s.simbol)

PROSEDUR cetakBaris (input spasi, jumlah : integer,
                     input simbol : character)
KAMUS LOKAL
  j : integer
ALGORITMA
  for j <- 1 to spasi do
    output(" ")
  for j <- 1 to jumlah do
    output(simbol)
  output(newline)

PROSEDUR cetakSegitiga (input s : Segitiga)
KAMUS LOKAL
  i : integer
ALGORITMA
  for i <- 1 to s.tinggi do
    cetakBaris(hitungSpasi(s.tinggi, i),
               hitungKarakter(i),
               s.simbol)

PROGRAM Utama
KAMUS
  s : Segitiga
ALGORITMA
  bacaData(s)
  cetakSegitiga(s)
