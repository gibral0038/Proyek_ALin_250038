# Sistem Rekomendasi Film Berbasis Aljabar Linear

<!-- Source, executable, dataset, dan README berada bersama di direktori utama proyek. -->

**Identitas Mahasiswa**
- Nama: Gibraldi Zilal Fachry
- NPM: 140810250038
- Program Studi: Teknik Informatika

## Deskripsi

Aplikasi CLI C++ ini merekomendasikan film berdasarkan kemiripan profil tujuh genre. Data film disimpan terpisah dari kode dalam `DaftarFilm.txt`, sehingga daftar dapat diperiksa dan diedit tanpa mengubah source code.

Setiap vektor genre berurutan: **Action, Comedy, Drama, Horror, Romance, Sci-Fi, Thriller**. Nilai masing-masing genre berada pada rentang 0 sampai 5.

## Dataset

`DaftarFilm.txt` berisi satu film per baris dengan format:

```text
judul;Action;Comedy;Drama;Horror;Romance;Sci-Fi;Thriller
```

Contoh:

```text
Interstellar;2;0;5;0;1;5;3
```

Baris yang diawali `#` dianggap komentar dan diabaikan. Untuk mengedit data, pertahankan delapan kolom, gunakan titik koma sebagai pemisah, rating 0–5, serta judul yang unik. Program menyimpan penambahan dan penghapusan film kembali ke file dataset.

## Fitur

1. Menampilkan daftar film beserta rating genre.
2. Merekomendasikan film yang paling mirip.
3. Menambah film baru dan menyimpannya ke dataset.
4. Menghapus film berdasarkan nomor urut dan menyimpan perubahan ke dataset.

Perhitungan rekomendasi menggabungkan cosine similarity (65%) dan similarity berdasarkan jarak Euclidean (35%):

```text
Skor = 0.65 * cosine_similarity + 0.35 / (1 + euclidean_distance)
```

## Kompilasi dan menjalankan

Gunakan compiler C++ yang mendukung C++11 atau lebih baru, misalnya g++:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic Final_Sistem_Rekomendasi_Film.cpp -o Final_Sistem_Rekomendasi_Film.exe
```

Dari folder proyek, jalankan:

```powershell
.\Final_Sistem_Rekomendasi_Film.exe
```

Letakkan `DaftarFilm.txt` di direktori yang sama dengan executable. Program juga mencari dataset berdasarkan folder kerja dan folder induk executable. Pastikan dataset tersedia sebelum menjalankan aplikasi.

## Komentar kode

Komentar di source code menandai bagian pencarian lokasi dataset, pemuatan/validasi format data, penyimpanan perubahan, dan perhitungan aljabar linear. Baca komentar tersebut bersama implementasi di `Final_Sistem_Rekomendasi_Film.cpp` bila ingin memodifikasi program.
