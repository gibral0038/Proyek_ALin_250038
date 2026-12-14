# SISTEM REKOMENDASI FILM

merupakan rancangan sistem rekomendasi film menggunakan konsep aljabar linear.

- `data_film` merupakan penyimpanan data film dalam bentuk vektor berdimensi tujuh untuk genre Action, Comedy, Drama, Horror, Romance, Sci-Fi, dan Thriller.
- `dot_product(v1, v2)` menghitung perkalian titik dua vektor.
- `vector_norm(v)` menghitung panjang atau norm suatu vektor dengan rumus akar jumlah kuadrat komponennya.
- `cosine_similarity(v1, v2)` menghitung tingkat kesamaan dua film berdasarkan sudut antar-vektor, serta mengembalikan `0.0` jika salah satu vektor memiliki panjang nol.
- `cari_rekomendasi(judul_target, top_n=3)` memeriksa ketersediaan judul target dan menyiapkan hasil perbandingan dengan film lain.

Catatan versi: berkas `24_Nov/Sistem_Rekomendasi_Film.py` belum berisi data film maupun perhitungan dan pencetakan rekomendasi yang lengkap. Implementasi pada `14_Des/Sistem_Rekomendasi_Film.py` telah melengkapi bagian-bagian tersebut dengan metode skor hibrida yang dijelaskan di bawah ini.

# Dokumentasi Teknis: Sistem Rekomendasi Film Berbasis Aljabar Linear

Proyek ini mengimplementasikan sistem rekomendasi film berbasis konten (*Content-Based Recommender System*) menggunakan konsep **Ruang Hasil Kali Dalam (RHKD)** pada ruang vektor berdimensi 7 ($\mathbb{R}^7$). Perhitungan aljabar linearnya menggunakan Python tanpa pustaka eksternal; implementasi menggunakan modul standar `math` untuk menghitung akar kuadrat.

---

## 1. Representasi Data dalam Ruang Vektor ($\mathbb{R}^7$)

Setiap film direpresentasikan sebagai vektor $\mathbf{v} \in \mathbb{R}^7$ yang komponennya memuat bobot penilaian (skala $0$ hingga $5$) dari 7 genre utama:

$$\mathbf{v} = [v_1, v_2, v_3, v_4, v_5, v_6, v_7]$$

Keterangan indeks komponen:
1. $v_1$: **Action**
2. $v_2$: **Comedy**
3. $v_3$: **Drama**
4. $v_4$: **Horror**
5. $v_5$: **Romance**
6. $v_6$: **Sci-Fi**
7. $v_7$: **Thriller**

---

## 2. Landasan Teori Aljabar Linear yang Digunakan

### A. Hasil Kali Titik (*Dot Product*)

Digunakan untuk mengukur keselarasan komponen antar dua vektor film $\mathbf{u}$ dan $\mathbf{v}$:

$$\mathbf{u} \cdot \mathbf{v} = \langle \mathbf{u}, \mathbf{v} \rangle = \sum_{i=1}^{7} u_i v_i = u_1v_1 + u_2v_2 + \dots + u_7v_7$$

### B. Norma Vektor (*Euclidean Norm / $L_2$-Norm*)

Digunakan untuk menghitung panjang atau magnitudo sebuah vektor dari titik asal $\mathbf{0} = (0, 0, \dots, 0)$:

$$\|\mathbf{v}\| = \sqrt{\langle \mathbf{v}, \mathbf{v} \rangle} = \sqrt{\sum_{i=1}^{7} v_i^2}$$

### C. Keselarasan Sudut (*Cosine Similarity*)

Mengukur kemiripan proporsi genre berdasarkan kosinus sudut ($\theta$) yang terbentuk di antara dua vektor:

$$\text{Cosine Similarity} = \cos\theta = \frac{\mathbf{u} \cdot \mathbf{v}}{\|\mathbf{u}\| \|\mathbf{v}\|}$$

* **$\cos\theta = 1$ ($\theta = 0^\circ$):** Kedua film memiliki arah/proporsi genre yang identik.
* **$\cos\theta = 0$ ($\theta = 90^\circ$):** Kedua vektor saling ortogonal (tidak memiliki kesamaan genre).
* Jika salah satu vektor bernorma nol, fungsi mengembalikan nilai $0.0$ agar tidak terjadi pembagian dengan nol.

### D. Jarak Antar Dua Titik (*Euclidean Distance*)

Memandang setiap vektor film sebagai titik koordinat di ruang $\mathbb{R}^7$ dan mengukur jarak garis lurusnya melalui norma selisih dua vektor:

$$d(\mathbf{u}, \mathbf{v}) = \|\mathbf{u} - \mathbf{v}\| = \sqrt{\sum_{i=1}^{7} (u_i - v_i)^2}$$

Agar selaras dengan skala kemiripan $[0, 1]$, nilai jarak dikonversi menggunakan transformasi invers:

$$\text{Sim}_{\text{Euclidean}} = \frac{1}{1 + d(\mathbf{u}, \mathbf{v})}$$

---

## 3. Metode Penilaian Proporsional (*Hybrid Scoring*)

Untuk menyeimbangkan antara **kesamaan arah/pola genre** dan **kedekatan intensitas bobot nilai**, sistem menggunakan pembobotan proporsional dengan parameter $\alpha = 0{,}65$:

$$\text{Skor Akhir} = \left(0{,}65 \times \cos\theta\right) + \left(0{,}35 \times \frac{1}{1 + \|\mathbf{u} - \mathbf{v}\|}\right)$$

* **65% Keselarasan Sudut (*Cosine Similarity*):** Menjamin film yang direkomendasikan memiliki komposisi genre utama yang sejalan dengan film acuan.
* **35% Kedekatan Jarak (*Euclidean Similarity*):** Mempertimbangkan tingkat intensitas bobot penilaian yang dekat secara koordinat.

Sistem menghitung skor terhadap film lain (tidak termasuk film acuan), mengurutkan kandidat dari skor tertinggi, lalu menampilkan hingga `top_n` rekomendasi.