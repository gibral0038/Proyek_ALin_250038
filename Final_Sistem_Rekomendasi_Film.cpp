#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <cctype>
#include <sstream>

using namespace std;

struct Film {
    string judul;
    vector<double> genre; // [Action, Comedy, Drama, Horror, Romance, Sci-Fi, Thriller]
};

struct HasilRekomendasi {
    string judul;
    double skorAkhir;
    double cosine;
    double jarak;
};

const vector<string> NAMA_GENRE = {
    "Action", "Comedy", "Drama", "Horror", "Romance", "Sci-Fi", "Thriller"
};

string keHurufKecil(string teks);

// Cari dataset di folder kerja, folder executable, lalu folder induknya.
string cariPathDataFilm(const string& pathProgram) {
    vector<string> kandidat = {
        "DaftarFilm.txt",
        "..\\DaftarFilm.txt",
        "../DaftarFilm.txt"
    };

    size_t posisiPemisah = pathProgram.find_last_of("/\\");
    if (posisiPemisah != string::npos) {
        string direktoriProgram = pathProgram.substr(0, posisiPemisah);
        char pemisah = pathProgram[posisiPemisah];
        kandidat.push_back(direktoriProgram + pemisah + "DaftarFilm.txt");
        kandidat.push_back(direktoriProgram + pemisah + ".." + pemisah + "DaftarFilm.txt");
    }

    for (const string& path : kandidat) {
        ifstream file(path.c_str());
        if (file.good()) {
            return path;
        }
    }
    return "";
}

vector<string> pisahkanBaris(const string& baris, char pemisah) {
    vector<string> bagian;
    string bagianSaatIni;
    istringstream input(baris);
    while (getline(input, bagianSaatIni, pemisah)) {
        bagian.push_back(bagianSaatIni);
    }
    if (!baris.empty() && baris[baris.size() - 1] == pemisah) {
        bagian.push_back("");
    }
    return bagian;
}

bool bacaRating(const string& teks, double& rating) {
    istringstream input(teks);
    char karakterEkstra;
    return (input >> rating) && !(input >> karakterEkstra) &&
           rating >= 0.0 && rating <= 5.0;
}

bool muatDataFilm(const string& path, vector<Film>& daftarFilm, string& pesanError) {
    ifstream file(path.c_str());
    if (!file) {
        pesanError = "Tidak dapat membuka file data: " + path;
        return false;
    }

    vector<Film> dataTerbaca;
    string baris;
    int nomorBaris = 0;
    while (getline(file, baris)) {
        ++nomorBaris;
        if (baris.empty() || baris[0] == '#') {
            continue;
        }

        vector<string> bagian = pisahkanBaris(baris, ';');
        if (bagian.size() != NAMA_GENRE.size() + 1 || bagian[0].empty()) {
            pesanError = "Format data tidak valid pada baris " + to_string(nomorBaris) +
                         ". Gunakan format judul;rating1;...;rating7.";
            return false;
        }

        Film film;
        film.judul = bagian[0];
        for (size_t i = 0; i < dataTerbaca.size(); ++i) {
            if (keHurufKecil(dataTerbaca[i].judul) == keHurufKecil(film.judul)) {
                pesanError = "Judul film duplikat pada baris " + to_string(nomorBaris) +
                             ": " + film.judul;
                return false;
            }
        }

        for (size_t i = 1; i < bagian.size(); ++i) {
            double rating;
            if (!bacaRating(bagian[i], rating)) {
                pesanError = "Rating pada baris " + to_string(nomorBaris) +
                             " harus berupa angka antara 0 sampai 5.";
                return false;
            }
            film.genre.push_back(rating);
        }
        dataTerbaca.push_back(film);
    }

    if (file.bad()) {
        pesanError = "Terjadi kesalahan saat membaca file data: " + path;
        return false;
    }

    daftarFilm.swap(dataTerbaca);
    return true;
}

bool simpanDataFilm(const string& path, const vector<Film>& daftarFilm) {
    ofstream file(path.c_str(), ios::out | ios::trunc);
    if (!file) {
        cerr << "[Error] Tidak dapat menyimpan data ke " << path << ".\n";
        return false;
    }

    // Simpan skema di header agar file mudah diperiksa dan diedit manual.
    file << "# Data film; satu baris per film.\n";
    file << "# Format: judul;Action;Comedy;Drama;Horror;Romance;Sci-Fi;Thriller\n";
    file << setprecision(10);
    for (const Film& film : daftarFilm) {
        file << film.judul;
        for (double rating : film.genre) {
            file << ';' << rating;
        }
        file << '\n';
    }
    if (!file) {
        cerr << "[Error] Gagal menulis seluruh data ke " << path << ".\n";
        return false;
    }
    return true;
}

// =====================================================================
// FUNGSI VALIDASI INPUT & HELPER
// =====================================================================

void bersihkanBufferInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string keHurufKecil(string teks) {
    transform(teks.begin(), teks.end(), teks.begin(),
              [](unsigned char c) { return tolower(c); });
    return teks;
}

int bacaAngkaRentang(const string& pesan, int minNilai, int maxNilai) {
    int nilai;
    while (true) {
        cout << pesan << " (" << minNilai << "-" << maxNilai << "): ";
        if (cin >> nilai && nilai >= minNilai && nilai <= maxNilai) {
            bersihkanBufferInput();
            return nilai;
        }
        cout << "[Error] Input tidak valid! Masukkan angka antara "
             << minNilai << " sampai " << maxNilai << ".\n";
        bersihkanBufferInput();
    }
}

double bacaRatingGenre(const string& namaGenre) {
    double nilai;
    while (true) {
        cout << "  - Rating " << left << setw(10) << namaGenre << " (0 - 5): ";
        if (cin >> nilai && nilai >= 0.0 && nilai <= 5.0) {
            bersihkanBufferInput();
            return nilai;
        }
        cout << "    [Error] Nilai harus berupa angka antara 0 sampai 5!\n";
        bersihkanBufferInput();
    }
}

char bacaKonfirmasiYN(const string& pesan) {
    string input;
    while (true) {
        cout << pesan << " (Y/N): ";
        getline(cin, input);
        if (input.length() == 1) {
            char c = toupper(static_cast<unsigned char>(input[0]));
            if (c == 'Y' || c == 'N') {
                return c;
            }
        }
        cout << "[Error] Input tidak valid! Ketik 'Y' untuk Ya atau 'N' untuk Tidak.\n";
    }
}

int cariIndeksFilm(const vector<Film>& daftarFilm, const string& judulDicari) {
    string targetLower = keHurufKecil(judulDicari);
    for (size_t i = 0; i < daftarFilm.size(); ++i) {
        if (keHurufKecil(daftarFilm[i].judul) == targetLower) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void tampilkanDetailFilm(const Film& film, int nomorUrut) {
    cout << "\n---------------------------------------------\n";
    cout << "           DETAIL FILM TERPILIH              \n";
    cout << "---------------------------------------------\n";
    cout << "Nomor Urut : " << nomorUrut << "\n";
    cout << "Judul Film : " << film.judul << "\n";
    cout << "Profil Genre:\n";
    cout << fixed << setprecision(1);
    for (size_t i = 0; i < NAMA_GENRE.size(); ++i) {
        cout << "  - " << left << setw(10) << NAMA_GENRE[i] << ": " << film.genre[i] << " / 5.0\n";
    }
    cout << "---------------------------------------------\n";
}

// =====================================================================
// FUNGSI ALJABAR LINEAR (RHKD: DOT PRODUCT, NORM, COSINE, EUCLIDEAN)
// =====================================================================

double dotProduct(const vector<double>& v1, const vector<double>& v2) {
    double total = 0.0;
    for (size_t i = 0; i < v1.size(); ++i) {
        total += v1[i] * v2[i];
    }
    return total;
}

double vectorNorm(const vector<double>& v) {
    double jumlahKuadrat = 0.0;
    for (double val : v) {
        jumlahKuadrat += val * val;
    }
    return sqrt(jumlahKuadrat);
}

double cosineSimilarity(const vector<double>& v1, const vector<double>& v2) {
    double norm1 = vectorNorm(v1);
    double norm2 = vectorNorm(v2);
    if (norm1 == 0.0 || norm2 == 0.0) {
        return 0.0;
    }
    return dotProduct(v1, v2) / (norm1 * norm2);
}

double euclideanDistance(const vector<double>& v1, const vector<double>& v2) {
    vector<double> selisih(v1.size());
    for (size_t i = 0; i < v1.size(); ++i) {
        selisih[i] = v1[i] - v2[i];
    }
    return vectorNorm(selisih);
}

HasilRekomendasi hitungSkorHibrid(const Film& target, const Film& kandidat, double alpha = 0.65) {
    double cosSim = cosineSimilarity(target.genre, kandidat.genre);
    double jarak = euclideanDistance(target.genre, kandidat.genre);
    double eucSim = 1.0 / (1.0 + jarak);
    double skorAkhir = (alpha * cosSim) + ((1.0 - alpha) * eucSim);

    return {kandidat.judul, skorAkhir, cosSim, jarak};
}

// =====================================================================
// FUNGSI FITUR MENU UTAMA
// =====================================================================

void tampilkanDaftarFilm(const vector<Film>& daftarFilm) {
    cout << "\n=========================================================================================\n";
    cout << "                                   DAFTAR FILM (" << daftarFilm.size() << " FILM)\n";
    cout << "=========================================================================================\n";

    if (daftarFilm.empty()) {
        cout << "Belum ada data film yang tersimpan.\n";
        return;
    }

    cout << left << setw(4) << "No"
         << setw(22) << "Judul Film"
         << setw(8) << "Act"
         << setw(8) << "Com"
         << setw(8) << "Dra"
         << setw(8) << "Hor"
         << setw(8) << "Rom"
         << setw(8) << "Sci"
         << setw(8) << "Thr" << "\n";
    cout << "-----------------------------------------------------------------------------------------\n";

    cout << fixed << setprecision(1);
    for (size_t i = 0; i < daftarFilm.size(); ++i) {
        cout << left << setw(4) << (i + 1)
             << setw(22) << daftarFilm[i].judul;
        for (double nilai : daftarFilm[i].genre) {
            cout << setw(8) << nilai;
        }
        cout << "\n";
    }
    cout << "=========================================================================================\n";
}

void tampilkanDaftarJudulFilm(const vector<Film>& daftarFilm) {
    cout << "\n=============================================\n";
    cout << "          DAFTAR JUDUL FILM (" << daftarFilm.size() << " FILM)\n";
    cout << "=============================================\n";
    cout << left << setw(5) << "No" << "Judul Film\n";
    cout << "---------------------------------------------\n";
    for (size_t i = 0; i < daftarFilm.size(); ++i) {
        cout << left << setw(5) << (i + 1) << daftarFilm[i].judul << "\n";
    }
    cout << "=============================================\n";
}

void pencarianRekomendasi(const vector<Film>& daftarFilm) {
    if (daftarFilm.size() < 2) {
        cout << "\n[Info] Minimal dibutuhkan 2 film dalam daftar untuk melakukan rekomendasi.\n";
        return;
    }

    // 1. Tampilkan daftar film hanya nomor urut dan judul saja
    tampilkanDaftarJudulFilm(daftarFilm);

    int idxTarget = -1;
    int totalFilm = static_cast<int>(daftarFilm.size());

    // 2. Loop pemilihan nomor urut & konfirmasi Y/N
    while (true) {
        int nomorUrut = bacaAngkaRentang("\nMasukkan nomor urutan film acuan", 1, totalFilm);
        idxTarget = nomorUrut - 1;

        // Tampilkan informasi detail film yang dipilih
        tampilkanDetailFilm(daftarFilm[idxTarget], nomorUrut);

        // Minta konfirmasi Y/N
        char konfirmasi = bacaKonfirmasiYN("Apakah film ini sudah sesuai?");
        if (konfirmasi == 'Y') {
            break; // Lanjut meminta jumlah rekomendasi
        }
        cout << "[Info] Silakan pilih kembali nomor urutan film yang diinginkan.\n";
    }

    // 3. Minta jumlah rekomendasi setelah konfirmasi 'Y'
    int maksRekomendasi = totalFilm - 1;
    int topN = bacaAngkaRentang("\nMasukkan jumlah rekomendasi yang diinginkan", 1, maksRekomendasi);

    // 4. Hitung kemiripan hibrid terhadap seluruh film lain
    vector<HasilRekomendasi> daftarHasil;
    for (size_t i = 0; i < daftarFilm.size(); ++i) {
        if (static_cast<int>(i) == idxTarget) continue;
        daftarHasil.push_back(hitungSkorHibrid(daftarFilm[idxTarget], daftarFilm[i], 0.65));
    }

    sort(daftarHasil.begin(), daftarHasil.end(),
         [](const HasilRekomendasi& a, const HasilRekomendasi& b) {
             return a.skorAkhir > b.skorAkhir;
         });

    cout << "\n=== Rekomendasi untuk '" << daftarFilm[idxTarget].judul
         << "' (65% Sudut + 35% Jarak) ===\n";
    cout << fixed << setprecision(4);
    for (int i = 0; i < topN; ++i) {
        cout << (i + 1) << ". " << left << setw(20) << daftarHasil[i].judul
             << " | Skor Akhir: " << daftarHasil[i].skorAkhir
             << setprecision(2)
             << " (Cosine: " << daftarHasil[i].cosine
             << ", Jarak: " << daftarHasil[i].jarak << ")\n"
             << setprecision(4);
    }
}

void tambahFilm(vector<Film>& daftarFilm, const string& pathData) {
    cout << "\n--- TAMBAH FILM BARU ---\n";
    cout << "Masukkan judul film: ";
    string judulBaru;
    getline(cin, judulBaru);

    if (judulBaru.empty()) {
        cout << "[Error] Judul film tidak boleh kosong.\n";
        return;
    }

    if (cariIndeksFilm(daftarFilm, judulBaru) != -1) {
        cout << "[Error] Film '" << judulBaru << "' sudah ada di dalam daftar!\n";
        return;
    }

    vector<double> ratingGenre(NAMA_GENRE.size());
    cout << "Masukkan nilai rating untuk setiap genre (angka 0 sampai 5):\n";
    for (size_t i = 0; i < NAMA_GENRE.size(); ++i) {
        ratingGenre[i] = bacaRatingGenre(NAMA_GENRE[i]);
    }

    if (judulBaru.find(';') != string::npos) {
        cout << "[Error] Judul film tidak boleh mengandung titik koma (;).\n";
        return;
    }

    vector<Film> dataBaru = daftarFilm;
    dataBaru.push_back({judulBaru, ratingGenre});
    if (simpanDataFilm(pathData, dataBaru)) {
        daftarFilm.swap(dataBaru);
        cout << "[Sukses] Film '" << judulBaru << "' berhasil ditambahkan.\n";
    }
}

void menghapusFilm(vector<Film>& daftarFilm, const string& pathData) {
    if (daftarFilm.empty()) {
        cout << "\n[Info] Daftar film kosong, tidak ada yang bisa dihapus.\n";
        return;
    }

    tampilkanDaftarJudulFilm(daftarFilm);
    cout << "\n--- HAPUS FILM ---\n";
    int nomorUrut = bacaAngkaRentang("Masukkan nomor urutan film yang ingin dihapus", 1,
                                     static_cast<int>(daftarFilm.size()));
    int idx = nomorUrut - 1;

    string namaTerhapus = daftarFilm[idx].judul;
    vector<Film> dataBaru = daftarFilm;
    dataBaru.erase(dataBaru.begin() + idx);
    if (simpanDataFilm(pathData, dataBaru)) {
        daftarFilm.swap(dataBaru);
        cout << "[Sukses] Film '" << namaTerhapus << "' telah dihapus dari daftar.\n";
    }
}

void tampilkanMenu() {
    cout << "\n=============================================\n";
    cout << "   SISTEM REKOMENDASI FILM (ALJABAR LINEAR)  \n";
    cout << "=============================================\n";
    cout << "1. DAFTAR FILM\n";
    cout << "2. PENCARIAN REKOMENDASI\n";
    cout << "3. MENAMBAH FILM\n";
    cout << "4. MENGHAPUS FILM\n";
    cout << "5. KELUAR\n";
    cout << "=============================================\n";
}

// =====================================================================
// FUNGSI UTAMA (MAIN LOOP)
// =====================================================================

int main(int argc, char* argv[]) {
    (void)argc;
    string pathData = cariPathDataFilm(argv[0]);
    if (pathData.empty()) {
        cerr << "[Error] DaftarFilm.txt tidak ditemukan. Letakkan file di folder proyek "
             << "atau satu tingkat di atas folder program.\n";
        return 1;
    }

    vector<Film> daftarFilm;
    string pesanError;
    if (!muatDataFilm(pathData, daftarFilm, pesanError)) {
        cerr << "[Error] " << pesanError << '\n';
        return 1;
    }

    bool berjalan = true;

    while (berjalan) {
        tampilkanMenu();
        int pilihan = bacaAngkaRentang("Pilih menu", 1, 5);

        switch (pilihan) {
            case 1:
                tampilkanDaftarFilm(daftarFilm);
                break;
            case 2:
                pencarianRekomendasi(daftarFilm);
                break;
            case 3:
                tambahFilm(daftarFilm, pathData);
                break;
            case 4:
                menghapusFilm(daftarFilm, pathData);
                break;
            case 5:
                cout << "\nTerima kasih telah menggunakan Sistem Rekomendasi Film. Sampai jumpa!\n";
                berjalan = false;
                break;
        }
    }

    return 0;
}