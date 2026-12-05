# Rancangan Top-Down: Pengelolaan Kas Kelas

Contoh rancangan yang sudah terisi, mengikuti Format Rancangan Top-Down (Modul Praktikum). Rancangan ini ditulis SEBELUM kode program dibuat; kode hanya mengikuti apa yang sudah diputuskan di sini.

## 1. Masalah dan pengguna

Bendahara kelas ingin mencatat dan memantau status iuran kas anggota kelas. Setiap siswa memiliki nama, status pembayaran (`sudah_bayar` berupa boolean), dan tanggal pembayaran. Bendahara dapat melihat daftar kas keseluruhan, mencatat pembayaran siswa, melihat daftar siswa yang belum membayar, serta menghitung total uang kas yang terkumpul. Pengguna: Bendahara kelas, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu siswa)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama[MAKS_SISWA]` | `string` | nama lengkap siswa | tidak |
| `sudah_bayar[MAKS_SISWA]` | `bool` | status bayar (`true` sudah / `false` belum) | ya, berubah saat dibayar |
| `tanggal[MAKS_SISWA]` | `string` | tanggal pembayaran (misal: "12-10-2026") | ya, diisi saat dibayar |
| `jumlah_siswa` | `int` | banyaknya siswa terpakai (misal 30 dari daya tampung 40) | tidak |

## 3. Bagan hierarki
main
|-- bacaBulat              (tingkat 2, dipakai juga oleh fungsi lain)
|-- tampilkanKas           (tingkat 1)
|-- catatPembayaran        (tingkat 1)
|   |-- bacaBulat
|-- tampilkanBelumBayar    (tingkat 1)
|-- hitungTotalKas         (tingkat 1)

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: lihat kas, catat bayar, belum bayar, total kas, selesai | - | `0` | `1` |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | `label`, batas bawah, batas atas | `int` yang sah | `2` |
| `tampilkanKas(nama, sudah_bayar, tanggal, jumlah)` | Mencetak daftar seluruh siswa beserta status dan tanggal bayar (`const` pada larik data) | tiga larik `const` dan jumlah | `void` | `2` |
| `catatPembayaran(nama, sudah_bayar, tanggal, jumlah)` | Mengubah status siswa dari belum menjadi sudah bayar serta mencatat tanggalnya | larik data (tanpa `const`) dan jumlah | `void` | `3` |
| `tampilkanBelumBayar(nama, sudah_bayar, jumlah)` | Mencetak daftar nama siswa yang belum melunasi iuran kas (`const`) | dua larik `const` dan jumlah | `void` | `2` |
| `hitungTotalKas(sudah_bayar, jumlah, nominal)` | Menghitung total uang kas terkumpul berdasarkan jumlah siswa yang sudah bayar dikali nominal | larik `const`, jumlah, dan `int` nominal | `int` total | `2` |

## 5. Rencana tahap

1. Tahap 1 (kerangka): `main` lengkap, semua fungsi berbentuk *stub*. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `tampilkanKas`, `tampilkanBelumBayar`, `hitungTotalKas`. Menu 1, 3, dan 4 sudah benar.
3. Tahap 3: `catatPembayaran`. Semua menu bekerja; uji dengan data masukan.

## 6. Uji yang direncanakan

- Catat bayar untuk siswa indeks ke-2 (Budi) dengan tanggal "15-10-2026": status berubah menjadi `true`.
- Cek siapa belum bayar: menampilkan daftar nama siswa yang statusnya masih `false`.
- Hitung total kas: mengalikan jumlah siswa yang berstatus `true` dengan nominal iuran (misal Rp5.000).
- Ketik pilihan menu di luar rentang (misal `9` atau `abc`): ditolak dengan aman, tidak ada perulangan tanpa akhir.