# Tugas Pertemuan 11–12: Card, Modal & Layout Dashboard (SIAKAD Mini)
**Mata Kuliah:** Pemrograman Web 1 (TIF1303)

---

## Bagian A — Jawaban Pertanyaan Konsep

1. **Mengapa deretan card perlu `h-100`, dan apa fungsi `mt-auto` pada tombol card?**
   * `h-100` membuat seluruh card dalam satu baris memiliki tinggi yang sama dengan card tertinggi agar tata letak rata.
   * Pada `.card-body` dengan `d-flex flex-column`, `mt-auto` mendorong tombol ke bagian paling bawah card sehingga tombol sejajar meskipun panjang teks tiap card berbeda.

2. **Sebutkan empat cara modal Bootstrap dapat ditutup dan opsi yang mencegah dua di antaranya.**
   * Empat cara menutup modal: mengklik tombol close (`×`), mengklik tombol dengan atribut `data-bs-dismiss="modal"`, mengklik area backdrop di luar modal, dan menekan tombol `Esc`.
   * Opsi pencegah klik luar dan `Esc`: `data-bs-backdrop="static"` dan `data-bs-keyboard="false"`.

3. **Jelaskan manfaat `event.relatedTarget` pada event `show.bs.modal`.**
   * `event.relatedTarget` menyimpan referensi tombol pemicu yang membuka modal, sehingga satu modal dapat dipakai berulang kali untuk banyak baris data dengan membaca atribut `data-*` dari tombol yang diklik.

4. **Apa perbedaan perilaku `offcanvas` dan `offcanvas-lg` di layar 375 px dan 1280 px?**
   * `offcanvas` selalu tersembunyi di tepi layar pada semua ukuran layar hingga dipicu.
   * `offcanvas-lg` tersembunyi sebagai panel geser (dibuka lewat tombol Menu) pada layar di bawah 992 px (seperti **375 px**), sedangkan pada layar 992 px ke atas (seperti **1280 px**) tampil statis sebagai kolom layout dan tombol Menu disembunyikan.

5. **Mengapa sidebar dashboard sebaiknya hanya berisi navigasi?**
   * Untuk memisahkan struktur area dashboard secara jelas: sidebar fokus untuk perpindahan halaman, sementara filter, statistik, dan tombol aksi spesifik halaman ditempatkan di area konten utama (`<main>`).

6. **Apa perbedaan event `input` dan `change` pada kotak pencarian?**
   * Event `input` langsung berjalan setiap kali isi kotak ketikan berubah (mengetik, menghapus, atau menempel teks), sedangkan `change` baru berjalan setelah input kehilangan fokus (*blur*).

7. **Kapan memakai toast, alert, dan modal? Beri contoh SIAKAD untuk masing-masing.**
   * **Toast:** konfirmasi singkat yang hilang otomatis tanpa menghentikan kerja. *Contoh:* `"Rina Aulia berhasil ditambahkan."`
   * **Alert:** informasi penting atau pesan galat validasi yang menetap di halaman/form. *Contoh:* `"NIM 2310010001 sudah terdaftar. Periksa kembali isian."`
   * **Modal:** formulir ringkas atau konfirmasi tindakan penting yang butuh keputusan segera. *Contoh:* dialog `"Hapus data Rina Aulia?"`

---

## Bagian B — Hasil Praktik & Screenshot

Fitur yang ditambahkan pada dashboard SIAKAD Mini:
- Card **Mahasiswa Terbaru** menggunakan `list-group-flush` dengan 3 nama dan badge angkatan.
- Tombol **Detail** pada setiap baris yang membuka satu modal `modal-lg` secara dinamis memakai `event.relatedTarget`.
- Pencarian *real-time* yang difokuskan pada kolom **NIM** (`tr.cells[0]`) dan **Nama** (`tr.cells[1]`).
- Dropdown `<select>` filter status (**Semua**, **Aktif**, **Cuti**, **Non-aktif**) yang bekerja bersama kotak pencarian.

### Tangkapan Layar
1. **Tampilan Desktop (1280 px)**  
   ![Desktop 1280px](screenshots/01-desktop-1280px.png)
2. **Tampilan Mobile (375 px)**  
   ![Mobile 375px](screenshots/02-mobile-375px.png)
3. **Modal Detail Mahasiswa**  
   ![Modal Detail](screenshots/03-modal-detail.png)
4. **Pencarian & Filter Status**  
   ![Pencarian dan Filter](screenshots/04-pencarian-filter.png)