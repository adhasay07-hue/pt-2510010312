#include <iostream>
#include <string>

using namespace std;

// Konstanta
const int MAKS_SISWA = 10;
const int NOMOR_IURAN = 5000;

// Prototipe Fungsi
int bacaBulat(string label, int bawah, int atas);
void catatBayar(string nama[], bool sudah_bayar[], string tanggal[], int jumlah);
void tampilkanBelumBayar(const string nama[], const bool sudah_bayar[], int jumlah);
int hitungTotalKas(const bool sudah_bayar[], int jumlah);
int jumlahSudahBayar(const bool sudah_bayar[], int jumlah);

int main() {
    // Deklarasi Larik Sejajar
    string nama[MAKS_SISWA] = {"Andi", "Budi", "Cintia", "Dodi", "Eka"};
    bool sudah_bayar[MAKS_SISWA] = {false, false, false, false, false};
    string tanggal[MAKS_SISWA] = {"-", "-", "-", "-", "-"};
    int jumlah_siswa = 5; // Jumlah siswa terpakai dari MAKS_SISWA

    int pilihan;

    do {
        cout << "\n=== APLIKASI KAS KELAS ===\n";
        cout << "1. Catat Pembayaran Kas\n";
        cout << "2. Lihat Daftar Belum Bayar\n";
        cout << "3. Lihat Total Uang Kas\n";
        cout << "4. Keluar\n";
        
        pilihan = bacaBulat("Pilih menu (1-4): ", 1, 4);

        switch (pilihan) {
            case 1:
                catatBayar(nama, sudah_bayar, tanggal, jumlah_siswa);
                break;
            case 2:
                tampilkanBelumBayar(nama, sudah_bayar, jumlah_siswa);
                break;
            case 3: {
                int total = hitungTotalKas(sudah_bayar, jumlah_siswa);
                cout << "Total uang kas terkumpul: Rp " << total << endl;
                break;
            }
            case 4:
                cout << "Keluar dari program. Terima kasih!\n";
                break;
        }
    } while (pilihan != 4);

    return 0;
}

// --- FUNGSI STUB (Akan diisi detailnya di Tahap berikutnya) ---

int bacaBulat(string label, int bawah, int atas) {
    int nilai;
    do {
        cout << label;
        cin >> nilai;
        if (cin.fail() || nilai < bawah || nilai > atas) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Masukan tidak valid. Harap masukkan angka antara " << bawah << " - " << atas << ".\n";
        } else {
            cin.ignore(1000, '\n');
            return nilai;
        }
    } while (true);
}

void catatBayar(string nama[], bool sudah_bayar[], string tanggal[], int jumlah) {
    cout << "[Stub] Fungsi catatBayar belum diimplementasikan.\n";
}

void tampilkanBelumBayar(const string nama[], const bool sudah_bayar[], int jumlah) {
    cout << "[Stub] Fungsi tampilkanBelumBayar belum diimplementasikan.\n";
}

int hitungTotalKas(const bool sudah_bayar[], int jumlah) {
    int jumlahlunas = jumlahSudahBayar(sudah_bayar, jumlah);
    return jumlahlunas * NOMOR_IURAN;
}

int jumlahSudahBayar(const bool sudah_bayar[], int jumlah) {
    int count = 0;
    for (int i = 0; i < jumlah; i++) {
        if (sudah_bayar[i]) {
            count++;
        }
    }
    return count;
}