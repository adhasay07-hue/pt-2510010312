#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 100;                        // daya tampung larik

// Tarif per kg
const double TARIF_REGULER = 7000.0;
const double TARIF_EKSPRES = 12000.0;

// Struct sesuai tema Laundry Kiloan
struct Cucian {
    string nomorNota;
    string namaPelanggan;
    double berat;
    string jenisLayanan; // "Reguler" atau "Ekspres"
    double totalBiaya;
    string status;       // "Proses" atau "Diambil"
};

// Pembantu umum untuk validasi input
int bacaBulat(string label, int bawah, int atas);
double bacaDesimalPositif(string label, double batasAtas);
string bacaTeksWajib(string label);
double hitungBiaya(double berat, string jenisLayanan);

// Fungsi fitur inti (4 menu utama)
void terimaCucian(Cucian daftar[], int& jumlah);
void ubahStatus(Cucian daftar[], int jumlah);
void tampilkanBelumDiambil(const Cucian daftar[], int jumlah);
void cetakRekap(const Cucian daftar[], int jumlah);

int main() {
    Cucian daftar[MAKS];
    int jumlah = 0;

    cout << "==========================================\n";
    cout << "         PROGRAM LAUNDRY KILOAN           \n";
    cout << "==========================================\n";
    cout << "Mulai dari daftar kosong.\n";

    int pilihan = 0;
    do {
        cout << "\n--- MENU UTAMA ---\n";
        cout << "1. Terima Cucian (Hitung Biaya)\n";
        cout << "2. Ubah Status Cucian\n";
        cout << "3. Daftar Cucian Belum Diambil\n";
        cout << "4. Rekap Pendapatan & Status\n";
        cout << "0. Keluar\n";
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                terimaCucian(daftar, jumlah);
                break;
            case 2:
                ubahStatus(daftar, jumlah);
                break;
            case 3:
                tampilkanBelumDiambil(daftar, jumlah);
                break;
            case 4:
                cetakRekap(daftar, jumlah);
                break;
            case 0:
                cout << "Program selesai (" << jumlah << " catatan diproses sesi ini). Sampai jumpa.\n";
                break;
        }
    } while (pilihan != 0);

    return 0;
}

// ---------- Fungsi Pembantu & Validasi ----------

int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

double bacaDesimalPositif(string label, double batasAtas) {
    double nilai = 0.0;
    cout << label << " (> 0 sampai " << fixed << setprecision(1) << batasAtas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai <= 0.0 || nilai > batasAtas) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka lebih dari 0 dan maksimal " << batasAtas << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

string bacaTeksWajib(string label) {
    string teks;
    do {
        cout << label << ": ";
        getline(cin, teks);
        if (teks.empty()) {
            cout << "Teks tidak boleh kosong. Silakan isi kembali.\n";
        }
    } while (teks.empty());
    return teks;
}

double hitungBiaya(double berat, string jenisLayanan) {
    if (jenisLayanan == "Ekspres") {
        return berat * TARIF_EKSPRES;
    }
    return berat * TARIF_REGULER;
}

// ---------- Fungsi Fitur Inti ----------

void terimaCucian(Cucian daftar[], int& jumlah) {
    if (jumlah >= MAKS) {
        cout << "Kapasitas penyimpanan penuh (maksimal " << MAKS << " catatan).\n";
        return;
    }

    cout << "\n--- Terima Cucian Baru ---\n";
    Cucian baru;
    baru.nomorNota = bacaTeksWajib("Nomor Nota (mis. L001)");

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nomorNota == baru.nomorNota) {
            cout << "Nomor nota sudah ada! Gunakan nomor nota lain.\n";
            return;
        }
    }

    baru.namaPelanggan = bacaTeksWajib("Nama Pelanggan");
    baru.berat = bacaDesimalPositif("Berat Cucian (kg)", 100.0);

    cout << "Pilih Jenis Layanan:\n";
    cout << "1. Reguler (Rp" << fixed << setprecision(0) << TARIF_REGULER << "/kg)\n";
    cout << "2. Ekspres (Rp" << fixed << setprecision(0) << TARIF_EKSPRES << "/kg)\n";
    int pilLayanan = bacaBulat("Jenis Layanan", 1, 2);
    baru.jenisLayanan = (pilLayanan == 2) ? "Ekspres" : "Reguler";

    baru.totalBiaya = hitungBiaya(baru.berat, baru.jenisLayanan);
    baru.status = "Proses";

    daftar[jumlah] = baru;
    jumlah++;

    cout << "\nCucian berhasil dicatat!\n";
    cout << "Total Biaya: Rp" << fixed << setprecision(0) << baru.totalBiaya << " | Status: " << baru.status << "\n";
}

void ubahStatus(Cucian daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada data cucian.\n";
        return;
    }

    cout << "\n--- Ubah Status Cucian ---\n";
    string nota = bacaTeksWajib("Masukkan Nomor Nota");
    int idx = -1;
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nomorNota == nota) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "Nomor nota \"" << nota << "\" tidak ditemukan.\n";
        return;
    }

    cout << "Pelanggan      : " << daftar[idx].namaPelanggan << "\n";
    cout << "Status saat ini: " << daftar[idx].status << "\n";
    cout << "Ubah status menjadi:\n";
    cout << "1. Proses\n";
    cout << "2. Diambil\n";
    int pilStatus = bacaBulat("Pilih status baru", 1, 2);
    daftar[idx].status = (pilStatus == 2) ? "Diambil" : "Proses";

    cout << "Status berhasil diperbarui menjadi: " << daftar[idx].status << ".\n";
}

void tampilkanBelumDiambil(const Cucian daftar[], int jumlah) {
    cout << "\n--- Daftar Cucian Belum Diambil (Status: Proses) ---\n";
    if (jumlah == 0) {
        cout << "Belum ada data cucian.\n";
        return;
    }

    int hitung = 0;
    cout << left << setw(10) << "Nota"
         << setw(20) << "Pelanggan"
         << setw(8) << "Berat"
         << setw(10) << "Layanan"
         << right << setw(12) << "Biaya (Rp)" << "\n";
    cout << string(60, '-') << "\n";

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].status == "Proses") {
            cout << left << setw(10) << daftar[i].nomorNota
                 << setw(20) << daftar[i].namaPelanggan
                 << setw(8) << fixed << setprecision(1) << daftar[i].berat
                 << setw(10) << daftar[i].jenisLayanan
                 << right << setw(12) << fixed << setprecision(0) << daftar[i].totalBiaya << "\n";
            hitung++;
        }
    }

    if (hitung == 0) {
        cout << "Semua cucian sudah diambil!\n";
    } else {
        cout << string(60, '-') << "\n";
        cout << "Total belum diambil: " << hitung << " cucian.\n";
    }
}

void cetakRekap(const Cucian daftar[], int jumlah) {
    cout << "\n--- Rekap Laundry Kiloan ---\n";
    if (jumlah == 0) {
        cout << "Belum ada data untuk direkap.\n";
        return;
    }

    int jmlProses = 0;
    int jmlDiambil = 0;
    double totalBerat = 0.0;
    double totalPendapatan = 0.0;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].status == "Diambil") {
            jmlDiambil++;
        } else {
            jmlProses++;
        }
        totalBerat += daftar[i].berat;
        totalPendapatan += daftar[i].totalBiaya;
    }

    cout << "Total Transaksi   : " << jumlah << " cucian\n";
    cout << "Masih Proses      : " << jmlProses << " cucian\n";
    cout << "Sudah Diambil     : " << jmlDiambil << " cucian\n";
    cout << "Total Berat       : " << fixed << setprecision(1) << totalBerat << " kg\n";
    cout << "Total Pendapatan  : Rp" << fixed << setprecision(0) << totalPendapatan << "\n";
}