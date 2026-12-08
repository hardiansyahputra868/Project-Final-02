#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cctype>
using namespace std;

const int MAX_ADMIN = 10;
const int MAX_BUKU = 100;
const int BATAS_PINJAM_HARI = 7;
const int DENDA_PER_HARI = 1000;

// Struktur data akun admin & buku perpustakaan (Anggota 1)
struct Admin {
    string username;
    string password;
};

struct Buku {
    string kode;
    string judul;
    string kategori;
    int stok;
};

// Prototipe Fungsi
string keKapital(string teks);
string spasiKeUnderscore(string teks);
bool loginAdmin(const Admin daftarAdmin[], int jumlahAdmin);
void muatAdmin(Admin daftarAdmin[], int &jumlahAdmin);
void muatBuku(Buku data[], int &n);
void simpanBuku(const Buku data[], int n);
void urutkanKodeBuku(Buku data[], int n);
void lihatDaftarBuku(Buku data[], int n);
void tambahBukuBaru(Buku data[], int &n);
Buku* cariBuku(Buku data[], int n, string kodeCari);
void menuCariBuku(Buku data[], int n);
void pinjamBuku(Buku data[], int n);
void kembalikanBukuDanDenda(Buku data[], int n);
int hitungTotalStokRekursif(const Buku data[], int index, int n);

// ====================================================================
// BAGIAN 1: LOGIN ADMIN, MENU UTAMA & HELPER TEKS (Hardiansyah Putra)
// ====================================================================
string keKapital(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        teks[i] = toupper(teks[i]);
    }
    return teks;
}

string spasiKeUnderscore(string teks) {
    for (int i = 0; i < (int)teks.length(); i++) {
        if (teks[i] == ' ') teks[i] = '_';
    }
    return teks;
}

bool loginAdmin(const Admin daftarAdmin[], int jumlahAdmin) {
    string inputUser, inputPass;
    int percobaan = 0;
    const int MAKS_PERCOBAAN = 3;

    cout << "\n[AUTENTIKASI PETUGAS PERPUSTAKAAN]" << endl;
    cout << "Silakan login menggunakan akun dari 'admin.txt' (Maksimal 3x percobaan)." << endl;

    while (percobaan < MAKS_PERCOBAAN) {
        cout << "--------------------------------------------------------------------" << endl;
        cout << "Username : ";
        cin >> inputUser;
        cout << "Password : ";
        cin >> inputPass;

        for (int i = 0; i < jumlahAdmin; i++) {
            if (inputUser == daftarAdmin[i].username && inputPass == daftarAdmin[i].password) {
                cout << "[SUKSES] Login berhasil! Selamat datang, " << daftarAdmin[i].username << "." << endl;
                return true;
            }
        }

        percobaan++;
        int sisa = MAKS_PERCOBAAN - percobaan;
        if (sisa > 0) {
            cout << "[GAGAL] Username atau password salah! Sisa percobaan: " << sisa << "x." << endl;
        }
    }

    cout << "\n[DITOLAK] Akses diblokir karena 3x gagal login." << endl;
    cout << "========================= PROGRAM SELESAI ==========================\n" << endl;
    return false;
}

int main() {
    Admin daftarAdmin[MAX_ADMIN];
    int jumlahAdmin = 0;

    Buku katalog[MAX_BUKU];
    int jumlahBuku = 0;
    int pilihan;

    cout << "\n====================================================================" << endl;
    cout << "          BOOKEASE - SISTEM PERPUSTAKAAN MINI (KELOMPOK 3)          " << endl;
    cout << "====================================================================" << endl;

    // Memuat data akun admin dari admin.txt & validasi login
    muatAdmin(daftarAdmin, jumlahAdmin);
    if (!loginAdmin(daftarAdmin, jumlahAdmin)) {
        return 0;
    }

    // Memuat database buku (otomatis membuat 5 seed data jika file belum ada)
    muatBuku(katalog, jumlahBuku);

    do {
        cout << "\n--------------------------------------------------------------------" << endl;
        cout << "MENU UTAMA BOOKEASE:" << endl;
        cout << "  1. Lihat Daftar Buku" << endl;
        cout << "  2. Tambah Buku Baru" << endl;
        cout << "  3. Pinjam Buku" << endl;
        cout << "  4. Kembalikan Buku & Hitung Denda" << endl;
        cout << "  5. Cari Buku" << endl;
        cout << "  0. Simpan & Keluar" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        cout << "Pilih menu (0-5) : ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                lihatDaftarBuku(katalog, jumlahBuku);
                break;
            case 2:
                tambahBukuBaru(katalog, jumlahBuku);
                break;
            case 3:
                pinjamBuku(katalog, jumlahBuku);
                break;
            case 4:
                kembalikanBukuDanDenda(katalog, jumlahBuku);
                break;
            case 5:
                menuCariBuku(katalog, jumlahBuku);
                break;
            case 0:
                simpanBuku(katalog, jumlahBuku);
                cout << "\n[INFO] Seluruh data berhasil disimpan ke 'buku.txt'." << endl;
                cout << "========================= PROGRAM SELESAI ==========================\n" << endl;
                break;
            default:
                cout << "[ERROR] Pilihan tidak valid! Masukkan angka 0 sampai 5." << endl;
        }
    } while (pilihan != 0);

    return 0;
}

// ====================================================================
// BAGIAN 2: OPERASI FILE ADMIN & BUKU (Chen Masyhud Alhaq)
// ====================================================================
void muatAdmin(Admin daftarAdmin[], int &jumlahAdmin) {
    ifstream file("admin.txt");

    // Jika admin.txt belum ada atau kosong, buat 2 akun admin default otomatis
    if (!file.is_open() || !(file >> jumlahAdmin) || jumlahAdmin <= 0) {
        if (file.is_open()) file.close();

        jumlahAdmin = 2;
        daftarAdmin[0] = {"admin", "1234"};
        daftarAdmin[1] = {"petugas", "2025"};

        ofstream buatFile("admin.txt");
        if (buatFile.is_open()) {
            buatFile << jumlahAdmin << endl;
            for (int i = 0; i < jumlahAdmin; i++) {
                buatFile << daftarAdmin[i].username << " "
                         << daftarAdmin[i].password << endl;
            }
            buatFile.close();
        }
        cout << "[INFO] File 'admin.txt' belum tersedia. Membuat 2 akun admin default." << endl;
        return;
    }

    for (int i = 0; i < jumlahAdmin; i++) {
        file >> daftarAdmin[i].username >> daftarAdmin[i].password;
    }
    file.close();
    cout << "[INFO] Berhasil memuat " << jumlahAdmin << " akun admin dari 'admin.txt'." << endl;
}

void muatBuku(Buku data[], int &n) {
    ifstream file("buku.txt");

    // Jika file belum ada atau kosong, isi 5 data awal (seed data) otomatis
    if (!file.is_open() || !(file >> n) || n <= 0) {
        if (file.is_open()) file.close();

        n = 5;
        data[0] = {"BK01", "Algoritma_Pemrograman", "Pemrograman", 4};
        data[1] = {"BK02", "Struktur_Data_CPP", "Pemrograman", 3};
        data[2] = {"BK03", "Laskar_Pelangi", "Novel", 5};
        data[3] = {"BK04", "Basis_Data_Modern", "Teknologi", 0};
        data[4] = {"BK05", "Kalkulus_Dasar", "Sains", 2};

        simpanBuku(data, n);
        cout << "[INFO] File 'buku.txt' belum tersedia. Membuat 5 data awal otomatis." << endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        file >> data[i].kode >> data[i].judul >> data[i].kategori >> data[i].stok;
    }
    file.close();
    cout << "[INFO] Berhasil memuat " << n << " judul buku dari 'buku.txt'." << endl;
}

void simpanBuku(const Buku data[], int n) {
    ofstream file("buku.txt");
    if (file.is_open()) {
        file << n << endl;
        for (int i = 0; i < n; i++) {
            file << data[i].kode << " "
                 << data[i].judul << " "
                 << data[i].kategori << " "
                 << data[i].stok << endl;
        }
        file.close();
    }
}

// ====================================================================
// BAGIAN 3: KATALOG, SORTING & TAMBAH BUKU (Icha)
// ====================================================================
void urutkanKodeBuku(Buku data[], int n) {
    // Nested loop (Bubble Sort) mengurutkan kode buku A-Z
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (data[j].kode > data[j + 1].kode) {
                Buku temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

void lihatDaftarBuku(Buku data[], int n) {
    urutkanKodeBuku(data, n);

    cout << "\n====================================================================" << endl;
    cout << "                       DAFTAR BUKU PERPUSTAKAAN                     " << endl;
    cout << "====================================================================" << endl;
    cout << left << setw(8) << "Kode"
         << setw(25) << "Judul Buku"
         << setw(14) << "Kategori"
         << setw(7) << "Stok"
         << "Status" << endl;
    cout << "--------------------------------------------------------------------" << endl;

    for (int i = 0; i < n; i++) {
        string status = (data[i].stok > 0) ? "TERSEDIA" : "HABIS";
        cout << left << setw(8) << data[i].kode
             << setw(25) << data[i].judul
             << setw(14) << data[i].kategori
             << setw(7) << data[i].stok
             << status << endl;
    }

    // Pemanggilan fungsi rekursif untuk menghitung total eksemplar buku
    int totalEksemplar = hitungTotalStokRekursif(data, 0, n);
    cout << "--------------------------------------------------------------------" << endl;
    cout << "Total Judul: " << n << " judul | Total Eksemplar Tersedia (Rekursi): "
         << totalEksemplar << " buku" << endl;
    cout << "====================================================================" << endl;
}

void tambahBukuBaru(Buku data[], int &n) {
    if (n >= MAX_BUKU) {
        cout << "[ERROR] Kapasitas katalog sudah penuh!" << endl;
        return;
    }

    Buku baru;
    cout << "\n[TAMBAH BUKU BARU]" << endl;
    cout << "Kode Buku (misal BK06) : ";
    cin >> baru.kode;
    baru.kode = keKapital(baru.kode);

    if (cariBuku(data, n, baru.kode) != nullptr) {
        cout << "[ERROR] Kode buku '" << baru.kode << "' sudah terdaftar!" << endl;
        return;
    }

    cin.ignore();
    cout << "Judul Buku             : ";
    getline(cin, baru.judul);
    baru.judul = spasiKeUnderscore(baru.judul);

    cout << "Kategori (1 kata)      : ";
    cin >> baru.kategori;

    cout << "Jumlah Stok Awal       : ";
    cin >> baru.stok;
    if (baru.stok < 0) baru.stok = 0;

    data[n] = baru;
    n++;
    urutkanKodeBuku(data, n);
    simpanBuku(data, n);
    cout << "[SUKSES] Buku '" << baru.judul << "' berhasil ditambahkan & disimpan!" << endl;
}

// ====================================================================
// BAGIAN 4: PENCARIAN BUKU BERBASIS POINTER (Arel)
// ====================================================================
Buku* cariBuku(Buku data[], int n, string kodeCari) {
    kodeCari = keKapital(kodeCari);
    for (int i = 0; i < n; i++) {
        if (data[i].kode == kodeCari) {
            return &data[i]; // Mengembalikan alamat memori elemen struct
        }
    }
    return nullptr;
}

void menuCariBuku(Buku data[], int n) {
    string kode;
    cout << "\n[CARI BUKU]" << endl;
    cout << "Masukkan Kode Buku : ";
    cin >> kode;

    Buku* ptr = cariBuku(data, n, kode);
    if (ptr == nullptr) {
        cout << "[INFO] Buku dengan kode '" << keKapital(kode) << "' tidak ditemukan." << endl;
        return;
    }

    cout << "--------------------------------------------------------------------" << endl;
    cout << "Data Buku Ditemukan:" << endl;
    cout << "  Kode Buku      : " << ptr->kode << endl;
    cout << "  Judul Buku     : " << ptr->judul << endl;
    cout << "  Kategori       : " << ptr->kategori << endl;
    cout << "  Sisa Stok      : " << ptr->stok << " eksemplar" << endl;
    cout << "  Alamat Memori  : " << ptr << " (Pointer)" << endl;
    cout << "--------------------------------------------------------------------" << endl;
}

// ====================================================================
// BAGIAN 5: PINJAM, KEMBALI + DENDA & REKURSI (Jovan)
// ====================================================================
void pinjamBuku(Buku data[], int n) {
    string namaPeminjam, kode;

    cout << "\n[PINJAM BUKU]" << endl;
    cin.ignore();
    cout << "Nama Peminjam        : ";
    getline(cin, namaPeminjam);

    cout << "Masukkan Kode Buku   : ";
    cin >> kode;

    Buku* ptr = cariBuku(data, n, kode);
    if (ptr == nullptr) {
        cout << "[ERROR] Kode buku '" << keKapital(kode) << "' tidak ditemukan!" << endl;
        return;
    }

    if (ptr->stok <= 0) {
        cout << "[DITOLAK] Stok buku '" << ptr->judul << "' sedang HABIS!" << endl;
        return;
    }

    ptr->stok--; // Mengurangi stok langsung di memori melalui pointer
    simpanBuku(data, n);

    ofstream log("riwayat_pinjam.txt", ios::app);
    if (log.is_open()) {
        log << "PINJAM  | Peminjam: " << namaPeminjam
            << " | [" << ptr->kode << "] " << ptr->judul
            << " | Sisa Stok: " << ptr->stok << endl;
        log.close();
    }

    cout << "[SUKSES] Buku '" << ptr->judul << "' dipinjam oleh " << namaPeminjam << "." << endl;
    cout << "         Batas waktu pinjam: " << BATAS_PINJAM_HARI
         << " hari | Sisa stok: " << ptr->stok << endl;
}

void kembalikanBukuDanDenda(Buku data[], int n) {
    string namaPengembali, kode;
    int lamaPinjam;

    cout << "\n[KEMBALIKAN BUKU & HITUNG DENDA]" << endl;
    cin.ignore();
    cout << "Nama Pengembali      : ";
    getline(cin, namaPengembali);

    cout << "Masukkan Kode Buku   : ";
    cin >> kode;

    Buku* ptr = cariBuku(data, n, kode);
    if (ptr == nullptr) {
        cout << "[ERROR] Kode buku '" << keKapital(kode) << "' tidak ditemukan!" << endl;
        return;
    }

    cout << "Lama Pinjam (hari)   : ";
    cin >> lamaPinjam;

    int hariTelat = (lamaPinjam > BATAS_PINJAM_HARI) ? (lamaPinjam - BATAS_PINJAM_HARI) : 0;
    int totalDenda = hariTelat * DENDA_PER_HARI;

    ptr->stok++; // Menambah stok kembali di memori melalui pointer
    simpanBuku(data, n);

    ofstream log("riwayat_pinjam.txt", ios::app);
    if (log.is_open()) {
        log << "KEMBALI | Pengembali: " << namaPengembali
            << " | [" << ptr->kode << "] " << ptr->judul
            << " | Lama: " << lamaPinjam << " hari | Denda: Rp " << totalDenda << endl;
        log.close();
    }

    cout << "\n[SUKSES] Buku '" << ptr->judul << "' berhasil dikembalikan!" << endl;
    cout << "         Stok terbaru     : " << ptr->stok << " eksemplar" << endl;
    if (hariTelat > 0) {
        cout << "         Keterlambatan    : " << hariTelat << " hari" << endl;
        cout << "         Total Denda      : Rp " << totalDenda
             << " (Rp " << DENDA_PER_HARI << "/hari)" << endl;
    } else {
        cout << "         Status Waktu     : Tepat waktu (Denda: Rp 0)" << endl;
    }
}

int hitungTotalStokRekursif(const Buku data[], int index, int n) {
    // Base case: berhenti saat indeks mencapai akhir array
    if (index >= n) {
        return 0;
    }
    // Recursive step: jumlahkan stok indeks saat ini dengan indeks berikutnya
    return data[index].stok + hitungTotalStokRekursif(data, index + 1, n);
}