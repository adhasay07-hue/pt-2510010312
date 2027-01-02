# Rancangan Top-Down: Program Laundry Kiloan

Nama / NPM: [Isi Nama dan NPM kamu]
Tema: Laundry Kiloan (dari daftar pilihan modul)

## 1. Masalah dan pengguna

Program ini membantu kasir atau petugas laundry kiloan mencatat transaksi cucian masuk, menghitung biaya berdasarkan berat dan jenis layanan (Reguler atau Ekspres), mengubah status cucian (Proses atau Diambil), menampilkan daftar cucian yang belum diambil, mencari data berdasarkan nomor nota, serta mencetak rekap transaksi dan pendapatan. Pengguna program adalah kasir atau operator laundry kiloan yang menjalankan aplikasi berbasis teks di terminal. Program dianggap selesai apabila mampu memuat data dari berkas `laundry.txt` saat dibuka, memvalidasi seluruh masukan agar tidak terjadi kesalahan tipe atau perulangan tak henti, menjalankan fitur inti maupun fitur tambahan dengan rapi, serta menyimpan kembali data ke berkas `laundry.txt` saat memilih menu keluar (0).

## 2. Data yang disimpan

Satu kotak struct per catatan, disimpan dalam larik `daftar[MAKS]` dengan `jumlah` terpakai.

| Ruang struct | Tipe | Isi | Berubah selama program? |
| --- | --- | --- | --- |
| `nomorNota` | `string` | Nomor nota unik transaksi (mis. `L001`) | tidak |
| `namaPelanggan` | `string` | Nama pelanggan pemilik cucian | tidak |
| `berat` | `double` | Berat cucian dalam kilogram (`> 0` sampai `100.0`) | tidak |
| `jenisLayanan` | `string` | Jenis layanan (`Reguler` atau `Ekspres`) | tidak |
| `totalBiaya` | `double` | Total biaya cucian (`berat * tarif`) | tidak |
| `status` | `string` | Status cucian (`Proses` atau `Diambil`) | ya (saat ubah status) |

Format satu baris di berkas teks (ruang yang boleh berspasi paling akhir): `nomorNota|namaPelanggan|berat|jenisLayanan|totalBiaya|status`

## 3. Bagan hierarki

```text
main
 |- bacaBulat            (tingkat 2, dipakai juga oleh terimaCucian dan ubahStatus)
 |- bacaDesimalPositif   (tingkat 2, dipakai oleh terimaCucian)
 |- bacaTeksWajib        (tingkat 2, dipakai juga oleh terimaCucian dan ubahStatus)
 |- terimaCucian         (tingkat 1)
 |  |- cariCucian        (tingkat 2, cek duplikat nomor nota)
 |  |- hitungBiaya       (tingkat 2)
 |- ubahStatus           (tingkat 1)
 |  |- cariCucian        (tingkat 2)
 |- tampilkanBelumDiambil (tingkat 1)
 |- cetakRekap           (tingkat 1)
 |- cariCucian           (tingkat 1, fitur tambahan menu 5)
 |- muatDaftar           (tingkat 1, Pertemuan 16)
 |- simpanDaftar         (tingkat 1, Pertemuan 16)
```
## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter (const?) | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: memuat data, menjalankan pilihan menu, dan menyimpan data saat keluar. | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah dan membersihkan sisa baris. | `string label, int bawah, int atas` | `int` | 1 |
| `bacaDesimalPositif(label, batasAtas)` | Membaca angka desimal lebih dari nol sampai batas atas hingga masukan sah. | `string label, double batasAtas` | `double` | 2 |
| `bacaTeksWajib(label)` | Membaca masukan teks agar tidak kosong sebelum digunakan. | `string label` | `string` | 2 |
| `hitungBiaya(berat, jenisLayanan)` | Menghitung total biaya cucian berdasarkan berat dan jenis layanan. | `double berat, string jenisLayanan` | `double` | 2 |
| `terimaCucian(daftar, jumlah)` | Menambah catatan cucian baru beserta biaya dan status awal jika belum penuh. | `Cucian daftar[], int& jumlah` | `void` | 2 |
| `ubahStatus(daftar, jumlah)` | Mengubah status cucian (`Proses` atau `Diambil`) berdasarkan nomor nota. | `Cucian daftar[], int jumlah` | `void` | 2 |
| `tampilkanBelumDiambil(daftar, jumlah)` | Menampilkan semua catatan cucian yang statusnya masih `Proses`. | `const Cucian daftar[], int jumlah` | `void` | 2 |
| `cetakRekap(daftar, jumlah)` | Menampilkan rekap jumlah transaksi, status, total berat, dan total pendapatan. | `const Cucian daftar[], int jumlah` | `void` | 2 |
| `cariCucian(daftar, jumlah, nomorCari)` | Mencari indeks catatan berdasarkan nomor nota atau mengembalikan `-1` jika tidak ada. | `const Cucian daftar[], int jumlah, string nomorCari` | `int` | 3 |
| `muatDaftar(daftar, nama_berkas)` | Memuat data cucian dari berkas teks saat program dibuka dan mengembalikan jumlah data. | `Cucian daftar[], string nama_berkas` | `int` | 3 |
| `simpanDaftar(daftar, jumlah, nama_berkas)` | Menyimpan seluruh data cucian ke berkas teks dan mengembalikan status berhasil/gagal. | `const Cucian daftar[], int jumlah, string nama_berkas` | `bool` | 3 |

## 5. Rencana tahap

1. Tahap 1 (Pertemuan 15, kerangka): `main` lengkap, semua fungsi stub; menu bisa dipilih.
2. Tahap 2 (Pertemuan 15, fitur inti): merinci `terimaCucian`, `ubahStatus`, `tampilkanBelumDiambil`, `cetakRekap`, `hitungBiaya`, serta validasi desimal dan teks wajib.
3. Tahap 3 (Pertemuan 16): `muatDaftar`, `simpanDaftar` (dengan cek `is_open()`), dan fitur tambahan pencarian nomor nota (`cariCucian`).

## 6. Uji yang direncanakan

- Jalan normal: pilih menu `1` untuk menambah cucian (`L001`, `Budi`, `3.5`, `Reguler`), lihat di menu `3` dan menu `4`, ubah status menjadi `Diambil` lewat menu `2`, lalu pilih `0` untuk keluar.
- Masukan salah tipe (huruf pada angka): masukkan huruf seperti `abc` pada input pilihan menu atau berat cucian, pastikan ditolak dan ditanya ulang tanpa looping tak henti, serta uji input kosong pada nama/nomor nota.
- Batas (daftar kosong, daftar penuh, nol): uji menu `2`, `3`, `4`, dan `5` saat data masih kosong; uji batas rentang angka dan nomor nota duplikat; uji keluar dengan pilihan `0`.
- Berkas: tutup program setelah menyimpan data lewat menu `0`, buka kembali program, dan pastikan data cucian dari `laundry.txt` termuat kembali.
