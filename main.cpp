#include <iostream>
#include <limits>
#include <string>
using namespace std;

const int MAKS_BARANG = 100;
string nama[MAKS_BARANG];
long long harga[MAKS_BARANG];
int stok[MAKS_BARANG];
int jumlahBarang = 0;


void tambahBarang() {
    if (jumlahBarang == MAKS_BARANG) {
        cout << "Penyimpanan penuh. Maksimal 100 barang.\n";
        return;
    }

    string namaBaru;
    long long hargaBaru;
    int stokBaru;

    cout << "\n--- TAMBAH BARANG ---\n";
    cout << "Nama barang: ";
    getline(cin >> ws, namaBaru);
    if (!cin) return;

    cout << "Harga satuan (Rp): ";
    cin >> hargaBaru;
    if (!cin) return;

    cout << "Stok: ";
    cin >> stokBaru;
    if (!cin) return;

    if (hargaBaru <= 0 || stokBaru < 0) {
        cout << "Harga harus positif dan stok tidak boleh negatif.\n";
        return;
    }

    nama[jumlahBarang] = namaBaru;
    harga[jumlahBarang] = hargaBaru;
    stok[jumlahBarang] = stokBaru;
    jumlahBarang++;

    cout << "Barang berhasil ditambahkan.\n";
}

void lihatBarang() {
    cout << "\n--- DAFTAR BARANG ---\n";
    if (jumlahBarang == 0) {
        cout << "Belum ada barang.\n";
        return;
    }

    for (int i = 0; i < jumlahBarang; i++) {
        cout << i + 1 << ". " << nama[i]
             << " | Harga: Rp" << harga[i]
             << " | Stok: " << stok[i] << '\n';
    }
    cout << "Jumlah jenis barang: " << jumlahBarang << '\n';
}

void cariBarang() {
    cout << "\n--- CARI BARANG ---\n";
    if (jumlahBarang == 0) {
        cout << "Belum ada barang untuk dicari.\n";
        return;
    }

    string kataKunci;
    cout << "Masukkan kata kunci nama barang: ";
    getline(cin >> ws, kataKunci);
    if (!cin) return;

    bool ditemukan = false;
    for (int i = 0; i < jumlahBarang; i++) {
        if (nama[i].find(kataKunci) != string::npos) {
            cout << i + 1 << ". " << nama[i]
                 << " | Harga: Rp" << harga[i]
                 << " | Stok: " << stok[i] << '\n';
            ditemukan = true;
        }
    }

    if (!ditemukan) {
        cout << "Barang dengan kata kunci \"" << kataKunci << "\" tidak ditemukan.\n";
    }
}

void tukarHarga(long long* a, long long* b) {
    long long sementara = *a;
    *a = *b;
    *b = sementara;
}

void tukarNama(string* a, string* b) {
    string sementara = *a;
    *a = *b;
    *b = sementara;
}

void tukarStok(int* a, int* b) {
    int sementara = *a;
    *a = *b;
    *b = sementara;
}

void urutkanBarang() {
    cout << "\n--- URUTKAN BARANG ---\n";
    if (jumlahBarang < 2) {
        cout << "Minimal butuh 2 barang untuk diurutkan.\n";
        return;
    }

    int kriteria;
    cout << "Pilih kriteria urutan harga:\n";
    cout << "1. Termurah ke Termahal\n";
    cout << "2. Termahal ke Termurah\n";
    cout << "Pilihan: ";
    if (!(cin >> kriteria)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input kriteria tidak valid.\n";
        return;
    }

    if (kriteria != 1 && kriteria != 2) {
        cout << "Pilihan kriteria harus 1 atau 2.\n";
        return;
    }

    for (int i = 0; i < jumlahBarang - 1; i++) {
        for (int j = 0; j < jumlahBarang - 1 - i; j++) {
            bool perluTukar = false;
            if (kriteria == 1) {
                perluTukar = harga[j] > harga[j + 1];
            } else {
                perluTukar = harga[j] < harga[j + 1];
            }

            if (perluTukar) {
                tukarHarga(&harga[j], &harga[j + 1]);
                tukarNama(&nama[j], &nama[j + 1]);
                tukarStok(&stok[j], &stok[j + 1]);
            }
        }
    }

    cout << "\n--- DATA TERURUT ---\n";
    for (int i = 0; i < jumlahBarang; i++) {
        cout << i + 1 << ". " << nama[i]
             << " | Harga: Rp" << harga[i]
             << " | Stok: " << stok[i] << '\n';
    }
}

void transaksi() {
    cout << "\n--- TRANSAKSI KASIR ---\n";
    if (jumlahBarang == 0) {
        cout << "Belum ada barang untuk ditransaksikan.\n";
        return;
    }

    const int STRUK_MAKS = 100;
    string namaItem[STRUK_MAKS];
    long long hargaItem[STRUK_MAKS];
    int jumlahItem[STRUK_MAKS];
    long long subtotalItem[STRUK_MAKS];
    int jumlahJenisDibeli = 0;
    long long totalBayar = 0;

    char lanjut = 'y';
    while ((lanjut == 'y' || lanjut == 'Y') && jumlahJenisDibeli < STRUK_MAKS) {
        cout << "\nDaftar Barang:\n";
        for (int i = 0; i < jumlahBarang; i++) {
            cout << i + 1 << ". " << nama[i]
                 << " | Harga: Rp" << harga[i]
                 << " | Stok: " << stok[i] << '\n';
        }

        int nomorBarang;
        int jumlahBeli;

        cout << "Pilih nomor barang: ";
        if (!(cin >> nomorBarang)) return;

        int id = nomorBarang - 1;
        if (id < 0 || id >= jumlahBarang) {
            cout << "Nomor barang tidak valid.\n";
        } else {
            cout << "Masukkan jumlah beli: ";
            if (!(cin >> jumlahBeli)) return;

            if (jumlahBeli <= 0) {
                cout << "Jumlah beli harus lebih dari 0.\n";
            } else if (jumlahBeli > stok[id]) {
                cout << "Stok tidak cukup. Sisa stok: " << stok[id] << '\n';
            } else {
                long long subtotal = harga[id] * jumlahBeli;
                stok[id] -= jumlahBeli;

                namaItem[jumlahJenisDibeli] = nama[id];
                hargaItem[jumlahJenisDibeli] = harga[id];
                jumlahItem[jumlahJenisDibeli] = jumlahBeli;
                subtotalItem[jumlahJenisDibeli] = subtotal;
                jumlahJenisDibeli++;

                totalBayar += subtotal;
                cout << "Ditambahkan ke pesanan (Subtotal: Rp" << subtotal << ").\n";
            }
        }

        cout << "Tambah item lain? (y/n): ";
        cin >> lanjut;
        if (!cin) return;
    }

    if (jumlahJenisDibeli == 0) {
        cout << "Tidak ada item yang dibeli.\n";
        return;
    }

    cout << "\n================ STRUK PEMBAYARAN ================\n";
    for (int i = 0; i < jumlahJenisDibeli; i++) {
        cout << i + 1 << ". " << namaItem[i]
             << " (" << jumlahItem[i] << " x Rp" << hargaItem[i] << ")"
             << " = Rp" << subtotalItem[i] << '\n';
    }
    cout << "--------------------------------------------------\n";
    cout << "TOTAL BAYAR: Rp" << totalBayar << '\n';
    cout << "==================================================\n";
}

void tampilkanMenu() {
    cout << "\n=== PROGRAM KASIR ===\n";
    cout << "1. Tambah barang\n";
    cout << "2. Lihat barang\n";
    cout << "3. Cari barang\n";
    cout << "4. Urutkan barang (belum tersedia)\n";
    cout << "5. Transaksi      (belum tersedia)\n";
    cout << "6. Keluar\n";
    cout << "Pilih menu: ";
}

int main() {
    int pilihan = 0;

    do {
        tampilkanMenu();
        if (cin >> pilihan) {
            if (pilihan == 1) {
                tambahBarang();
            } else if (pilihan == 2) {
                lihatBarang();
            } else if (pilihan == 3) {
                cariBarang();
            } else if (pilihan == 4) {
                urutkanBarang();
            } else if (pilihan == 5){
                transaksi();
            } else if (pilihan == 6){
                cout << "Terima kasih. Program selesai.\n";
            } else {
                cout << "Pilihan harus antara 1 sampai 6.\n";
            }
        }

        if (cin.fail()) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input angka tidak valid. Silakan ulangi dari menu.\n";
        }
    } while (pilihan != 6);

    return 0;
}

