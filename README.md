<div align="center">

# 📚 BookEase — Sistem Perpustakaan Mini & Sirkulasi Buku

**Final Project Pemrograman Dasar • Kelompok 3 (Backend C++17 + Frontend React 18)**

![C++](https://img.shields.io/badge/Backend-C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![React](https://img.shields.io/badge/Frontend-React%2018-20232A?style=for-the-badge&logo=react&logoColor=61DAFB)
![TailwindCSS](https://img.shields.io/badge/Styling-Tailwind%20CSS-38B2AC?style=for-the-badge&logo=tailwind-css&logoColor=white)
![GitHub Pages](https://img.shields.io/badge/Live%20Demo-GitHub%20Pages-10B981?style=for-the-badge&logo=githubpages&logoColor=white)

[🌐 Buka Live Demo Web](https://hardiansyahputra868.github.io/Project-Final/) • [📂 Struktur Proyek](#-struktur-repositori) • [🚀 Cara Menjalankan](#-cara-menjalankan-program-c)

</div>

---

## ✨ Fitur Utama
- **Autentikasi Petugas (`admin.txt`):** Login multi-akun (`admin`, `petugas`, `putra`, `chen`, `arel`) dengan proteksi blokir otomatis setelah **3x gagal login**.
- **Katalog & Bubble Sort (`urutkanKodeBuku`):** Mengurutkan koleksi buku otomatis berdasarkan kode (`BK01`–`BK06`) serta filter ketersediaan secara *real-time*.
- **Manipulasi Pointer & Visualisasi Memori (`Buku*`):** Peminjaman (`ptr->stok--`), pengembalian (`ptr->stok++`), dan inspeksi alamat memori heksadesimal maupun kondisi `nullptr`.
- **Akumulasi Stok Rekursif (`hitungTotalStokRekursif`):** Menghitung total eksemplar buku secara rekursif lengkap dengan visualisasi *call stack* di antarmuka React.
- **Sinkronisasi File `.txt` (`<fstream>`):** Mendukung impor dan ekspor langsung file `buku.txt` antara aplikasi web React dan program terminal C++.

## 📂 Struktur Repositori
```text
Project-Final/
├── index.html            # Frontend React 18 (Root GitHub Pages)
├── bookase.cpp           # Program utama C++ (Struct, Pointer, Rekursi, <fstream>)
├── admin.txt             # Database akun petugas perpustakaan
├── buku.txt              # Database koleksi buku perpustakaan
├── README.md             # Dokumentasi repositori
└── GUI_Web/
    └── index.html        # Salinan Frontend React 18
```

## 🚀 Cara Menjalankan Program C++
```bash
g++ bookase.cpp -o bookase
./bookase
```

## 👥 Tim Pengembang (Kelompok 3)
| NIM | Nama Lengkap | Modul Tanggung Jawab |
| :--- | :--- | :--- |
| `26051204004` | **Hardiansyah Putra** | Autentikasi Admin, Menu Utama & String Helper |
| `26051204061` | **Chen Masyhud Alhaq** | Operasi File `<fstream>` (`admin.txt` & `buku.txt`) |
| `26051204048` | **Icha** | Katalog Buku, Bubble Sort & Tambah Koleksi |
| `26051204030` | **Arel** | Pencarian Buku Berbasis Pointer (`Buku*`) |
| `25051204999` | **Jovan** | Sirkulasi Pinjam/Kembali, Denda & Rekursi |
