# Sistem Rekomendasi Film Berbasis Aljabar Linear (C++)

**Identitas Mahasiswa:**
* **Nama:** Gibraldi Zilal Fachry
* **NPM:** 140810250038
* **Program Studi:** Teknik Informatika

---

## 1. Deskripsi Proyek
Proyek ini merupakan implementasi aplikasi CLI (*Command-Line Interface*) berbasis **C++** untuk merekomendasikan film berdasarkan kemiripan profil genre menggunakan konsep **Ruang Hasil Kali Dalam (RHKD)** pada ruang vektor berdimensi 7 ($\mathbb{R}^7$). 

Seluruh perhitungan matriks dan vektor ditulis secara mandiri (*from scratch*) menggunakan pustaka standar C++ (`<vector>`, `<cmath>`, `<algorithm>`) tanpa bergantung pada pustaka matematika eksternal.

---

## 2. Landasan Teori & Pemodelan Matematis ($\mathbb{R}^7$)

### A. Representasi Vektor Film
Setiap film direpresentasikan sebagai titik/vektor $\mathbf{v} \in \mathbb{R}^7$ dengan bobot penilaian skala $0$ hingga $5$ pada 7 genre utama:

$$\mathbf{v} = [v_1, v_2, v_3, v_4, v_5, v_6, v_7]$$

* $v_1$: **Action** | $v_2$: **Comedy** | $v_3$: **Drama** | $v_4$: **Horror**
* $v_5$: **Romance** | $v_6$: **Sci-Fi** | $v_7$: **Thriller**

### B. Operasi Aljabar Linear yang Digunakan
1. **Hasil Kali Titik (*Dot Product*):**
   $$\mathbf{u} \cdot \mathbf{v} = \langle \mathbf{u}, \mathbf{v} \rangle = \sum_{i=1}^{7} u_i v_i$$
2. **Norma Vektor (*Euclidean Norm / $L_2$-Norm*):**
   Menghitung panjang/magnitudo vektor dari titik asal $\mathbf{0} = (0, 0, \dots, 0)$:
   $$\|\mathbf{v}\| = \sqrt{\langle \mathbf{v}, \mathbf{v} \rangle} = \sqrt{\sum_{i=1}^{7} v_i^2}$$
3. **Keselarasan Sudut (*Cosine Similarity* — Bobot 65%):**
   Mengukur kemiripan proporsi arah genre berdasarkan kosinus sudut ($\theta$) antar dua vektor:
   $$\cos\theta = \frac{\mathbf{u} \cdot \mathbf{v}}{\|\mathbf{u}\| \|\mathbf{v}\|}$$
4. **Jarak Antar Dua Titik (*Euclidean Distance* — Bobot 35%):**
   Mengukur jarak koordinat garis lurus melalui norma selisih dua vektor, lalu dikonversi ke skala kemiripan $[0, 1]$:
   $$d(\mathbf{u}, \mathbf{v}) = \|\mathbf{u} - \mathbf{v}\| = \sqrt{\sum_{i=1}^{7} (u_i - v_i)^2}, \qquad \text{Sim}_{\text{Euclidean}} = \frac{1}{1 + d(\mathbf{u}, \mathbf{v})}$$

### C. Metode Penilaian Proporsional (*Hybrid Scoring*)
Untuk menyeimbangkan kesamaan **komposisi genre** (arah sudut) dan **intensitas bobot rating** (kedekatan jarak titik), digunakan pembobotan $\alpha = 0{,}65$:

$$\text{Skor Akhir} = \left(0{,}65 \times \cos\theta\right) + \left(0{,}35 \times \frac{1}{1 + \|\mathbf{u} - \mathbf{v}\|}\right)$$

---

## 3. Arsitektur & Fitur Program (`Sistem_Rekomendasi_Film.cpp`)

* **Penyimpanan Dinamis (`std::vector<Film>`):** Menyimpan 20 dataset film awal beserta profil vektor 7D-nya yang dapat ditambah atau dihapus saat program berjalan.
* **Mesin Aljabar Linear:** Diimplementasikan melalui fungsi `dotProduct()`, `vectorNorm()`, `cosineSimilarity()`, `euclideanDistance()`, dan `hitungSkorHibrid()`.
* **Menu Interaktif (`while` loop):**
  1. **Daftar Film:** Menampilkan tabel lengkap seluruh film beserta skor 7 genrenya.
  2. **Pencarian Rekomendasi:** Menampilkan daftar judul bernomor urut, detail profil genre film terpilih, validasi konfirmasi `Y/N`, serta pengurutan skor Top-$N$ rekomendasi terbaik.
  3. **Menambah Film:** Input judul baru beserta rating tiap genre dengan validasi ketat rentang angka `0 - 5`.
  4. **Menghapus Film:** Menghapus data film tertentu dari `vector` berdasarkan judul.
  5. **Keluar:** Menghentikan eksekusi program.

---

## 4. Cara Kompilasi & Menjalankan Program

### Kebutuhan Sistem
* Compiler C++ (`g++` / MinGW / Clang) yang mendukung standar **C++11** atau lebih baru.

### Langkah Eksekusi (Terminal / Command Prompt)
1. Clone repositori atau masuk ke direktori proyek:
   ```bash
   git clone [https://github.com/gibral0038/Proyek_ALin_250038.git](https://github.com/gibral0038/Proyek_ALin_250038.git)
   cd Proyek_ALin_250038

### Cara Langsung
Klik file dengan format .exe secara langsung