import math

# 1. Data 20 Film dengan 7 Genre Utama: [Action, Comedy, Drama, Horror, Romance, Sci-Fi, Thriller]
data_film = {
    "John Wick":          [5, 1, 1, 0, 0, 0, 4],
    "Die Hard":           [5, 2, 1, 0, 0, 0, 3],
    "La La Land":         [0, 3, 4, 0, 5, 0, 0],
    "The Notebook":       [0, 1, 5, 0, 5, 0, 0],
    "The Conjuring":      [0, 0, 1, 5, 0, 0, 4],
    "A Quiet Place":      [2, 0, 2, 4, 0, 3, 5],
    "Interstellar":       [2, 0, 5, 0, 1, 5, 3],
    "Inception":          [4, 0, 3, 0, 0, 5, 5],
    "The Hangover":       [1, 5, 0, 0, 1, 0, 0],
    "Superbad":           [0, 5, 1, 0, 1, 0, 0],
    "Avengers: Endgame":  [5, 2, 2, 0, 0, 4, 2],
    "Matrix":             [5, 0, 2, 0, 0, 5, 4],
    "Titanic":            [1, 0, 5, 0, 5, 0, 2],
    "Get Out":            [1, 1, 2, 4, 0, 2, 5],
    "Crazy Rich Asians":  [0, 4, 3, 0, 5, 0, 0],
    "Mad Max: Fury Road": [5, 0, 1, 0, 0, 3, 4],
    "Blade Runner 2049":  [3, 0, 4, 0, 1, 5, 4],
    "The Dark Knight":    [5, 1, 4, 0, 0, 1, 5],
    "Se7en":              [2, 0, 4, 2, 0, 0, 5],
    "500 Days of Summer": [0, 3, 4, 0, 4, 0, 0]
}

# =====================================================================
# FUNGSI ALJABAR LINEAR MURNI (TANPA NUMPY)
# =====================================================================

def dot_product(v1, v2):
    """Menghitung perkalian titik: sum(u_i * v_i)"""
    return sum(a * b for a, b in zip(v1, v2))

def vector_norm(v):
    """Menghitung panjang/magnitudo vektor (L2-Norm): sqrt(sum(v_i^2))"""
    return math.sqrt(sum(a ** 2 for a in v))

def cosine_similarity(v1, v2):
    """Menghitung keselarasan sudut antara dua vektor"""
    norm1 = vector_norm(v1)
    norm2 = vector_norm(v2)
    if norm1 == 0 or norm2 == 0:
        return 0.0
    return dot_product(v1, v2) / (norm1 * norm2)

def euclidean_distance(v1, v2):
    """Menghitung jarak fisik antara 2 titik koordinat: ||v1 - v2||"""
    selisih = [a - b for a, b in zip(v1, v2)]
    return vector_norm(selisih)

def hitung_skor_hibrid(v1, v2, alpha=0.65):
    """Menggabungkan 65% Cosine Similarity + 35% Euclidean Similarity"""
    cos_sim = cosine_similarity(v1, v2)
    jarak = euclidean_distance(v1, v2)
    euc_sim = 1 / (1 + jarak)
    skor_akhir = (alpha * cos_sim) + ((1 - alpha) * euc_sim)
    return skor_akhir, cos_sim, jarak

# =====================================================================
# FUNGSI PENCARI REKOMENDASI
# =====================================================================

def cari_rekomendasi(judul_target, top_n=3):
    if judul_target not in data_film:
        print(f"Film '{judul_target}' tidak ditemukan dalam dataset.")
        return

    vektor_target = data_film[judul_target]
    hasil_perbandingan = []

    for judul_kandidat, vektor_kandidat in data_film.items():
        if judul_kandidat == judul_target:
            continue  # Lewati perbandingan dengan diri sendiri

        skor, cos_val, jarak_val = hitung_skor_hibrid(vektor_target, vektor_kandidat, alpha=0.65)
        hasil_perbandingan.append((judul_kandidat, skor, cos_val, jarak_val))

    # Urutkan dari skor akhir tertinggi ke terendah
    hasil_perbandingan.sort(key=lambda item: item[1], reverse=True)

    print(f"\n=== Rekomendasi untuk '{judul_target}' (65% Sudut + 35% Jarak) ===")
    for film, skor, cos_val, jarak_val in hasil_perbandingan[:top_n]:
        print(f"-> {film:<20} | Skor Akhir: {skor:.4f} (Cosine: {cos_val:.2f}, Jarak: {jarak_val:.2f})")

if __name__ == "__main__":
    cari_rekomendasi("Interstellar", top_n=3)
    cari_rekomendasi("John Wick", top_n=3)
    cari_rekomendasi("La La Land", top_n=3)