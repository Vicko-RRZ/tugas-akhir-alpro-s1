#include <iostream>
#include <new>
#include <sstream>
#include <string>
using namespace std;

const int BATAS_BARANG = 10000;
const int MAKS_STOK = 1000000;
const long long MAKS_HARGA = 1000000000;
const long long MAKS_UANG = 1000000000000000000LL;

enum Kategori {
    MAKANAN = 1,
    MINUMAN = 2
};

// Kategori menentukan detail yang dipakai: berat makanan atau volume minuman.
union DetailBarang {
    int beratGram;
    int volumeMl;
};

struct Barang {
    string nama;
    long long harga;
    int stok;
    Kategori kategori;
    DetailBarang detail;
};

Barang* daftarBarang = nullptr;
int jumlahBarang = 0;
int kapasitas = 2;

// Array penuh: salin barang ke array lebih besar, lalu lepas array lama.
bool perbesarArray() {
    int kapasitasBaru = kapasitas * 2;
    if (kapasitasBaru > BATAS_BARANG) kapasitasBaru = BATAS_BARANG;
    Barang* baru = new (nothrow) Barang[kapasitasBaru];
    if (baru == nullptr) {
        cout << "Memori tidak cukup. Barang belum ditambahkan.\n";
        return false;
    }
    for (int i = 0; i < jumlahBarang; i++) {
        baru[i] = daftarBarang[i];
    }
    delete[] daftarBarang;
    daftarBarang = baru;
    kapasitas = kapasitasBaru;
    cout << "Kapasitas array bertambah menjadi " << kapasitas << ".\n";
    return true;
}

bool inisialisasiDataAwal() {
    const int JUMLAH_AWAL = 6;
    Barang dataAwal[JUMLAH_AWAL] = {
        {"Roti Coklat", 5000, 20, MAKANAN, {80}},
        {"Mie Instan", 3500, 25, MAKANAN, {85}},
        {"Biskuit", 8000, 15, MAKANAN, {150}},
        {"Air Mineral", 4000, 30, MINUMAN, {}},
        {"Teh Botol", 6000, 20, MINUMAN, {}},
        {"Kopi Susu", 10000, 10, MINUMAN, {}}
    };

    dataAwal[3].detail.volumeMl = 600;
    dataAwal[4].detail.volumeMl = 350;
    dataAwal[5].detail.volumeMl = 250;

    while (kapasitas < JUMLAH_AWAL) {
        if (!perbesarArray()) return false;
    }
    for (int i = 0; i < JUMLAH_AWAL; i++) {
        daftarBarang[i] = dataAwal[i];
    }
    jumlahBarang = JUMLAH_AWAL;
    cout << "6 barang awal (3 makanan dan 3 minuman) siap digunakan.\n";
    return true;
}

bool bacaTeks(const string& pesan, string& hasil) {
    while (true) {
        cout << pesan;
        if (!getline(cin, hasil)) return false;
        size_t awal = hasil.find_first_not_of(" \t\r");
        if (awal == string::npos) {
            cout << "Input tidak boleh kosong.\n";
            continue;
        }

        // Rapikan spasi tepi agar " /batal " juga dikenali.
        size_t akhir = hasil.find_last_not_of(" \t\r");
        hasil = hasil.substr(awal, akhir - awal + 1);
        if (hasil == "/batal") {
            cout << "Proses dibatalkan. Kembali ke menu utama.\n";
            return false;
        }
        return true;
    }
}

// Membaca satu baris utuh supaya angka bercampur huruf seperti 12abc ditolak.
bool bacaAngka(const string& pesan, long long minimum,
               long long maksimum, long long& hasil) {
    string baris;
    while (true) {
        if (!bacaTeks(pesan, baris)) return false;

        istringstream input(baris);
        long long angka;
        char sisa;

        if ((input >> angka) && !(input >> sisa)
            && angka >= minimum && angka <= maksimum) {
            hasil = angka;
            return true;
        }
        cout << "Masukkan bilangan bulat antara " << minimum
             << " dan " << maksimum << ".\n";
    }
}

bool bacaJawaban(const string& pesan, bool& ya) {
    string baris;
    while (true) {
        if (!bacaTeks(pesan, baris)) return false;
        if (baris == "y" || baris == "Y") {
            ya = true;
            return true;
        }
        if (baris == "n" || baris == "N") {
            ya = false;
            return true;
        }
        cout << "Jawab dengan y atau n.\n";
    }
}

void tambahBarang() {
    if (jumlahBarang == BATAS_BARANG) {
        cout << "Batas " << BATAS_BARANG << " jenis barang telah tercapai.\n";
        return;
    }

    Barang data{};
    long long stokBaru, pilihanKategori, ukuran;
    cout << "\n--- TAMBAH BARANG ---\n";
    if (!bacaTeks("Nama barang: ", data.nama)) return;
    if (!bacaAngka("Harga satuan (Rp): ", 1, MAKS_HARGA, data.harga)) return;
    if (!bacaAngka("Stok: ", 0, MAKS_STOK, stokBaru)) return;
    data.stok = static_cast<int>(stokBaru);

    cout << "Kategori:\n1. Makanan\n2. Minuman\n";
    if (!bacaAngka("Pilih kategori: ", 1, 2, pilihanKategori)) return;
    data.kategori = static_cast<Kategori>(pilihanKategori);

    switch (data.kategori) {
        case MAKANAN:
            if (!bacaAngka("Berat per barang (gram): ", 1, 1000000, ukuran)) return;
            data.detail.beratGram = static_cast<int>(ukuran);
            break;
        case MINUMAN:
            if (!bacaAngka("Volume per barang (ml): ", 1, 1000000, ukuran)) return;
            data.detail.volumeMl = static_cast<int>(ukuran);
            break;
    }

    if (jumlahBarang == kapasitas && !perbesarArray()) return;
    daftarBarang[jumlahBarang] = data;
    jumlahBarang++;
    cout << "Barang berhasil ditambahkan.\n";
}

void tampilkanBarang(int i) {
    cout << i + 1 << ". " << daftarBarang[i].nama
         << " | Harga: Rp" << daftarBarang[i].harga
         << " | Stok: " << daftarBarang[i].stok;
    switch (daftarBarang[i].kategori) {
        case MAKANAN:
            cout << " | Makanan | Berat: " << daftarBarang[i].detail.beratGram << " gram\n";
            break;
        case MINUMAN:
            cout << " | Minuman | Volume: " << daftarBarang[i].detail.volumeMl << " ml\n";
            break;
    }
}

void lihatBarang() {
    cout << "\n--- DAFTAR BARANG ---\n";
    if (jumlahBarang == 0) {
        cout << "Belum ada barang.\n";
        return;
    }
    for (int i = 0; i < jumlahBarang; i++) {
        tampilkanBarang(i);
    }
    cout << "Jumlah jenis barang: " << jumlahBarang << '\n';
}

void tambahStok() {
    cout << "\n--- TAMBAH STOK ---\n";
    if (jumlahBarang == 0) {
        cout << "Belum ada barang. Tambahkan barang terlebih dahulu.\n";
        return;
    }
    lihatBarang();
    long long nomorBarang, tambahan;
    if (!bacaAngka("Pilih nomor barang (0 = batal): ",
                   0, jumlahBarang, nomorBarang)) return;
    if (nomorBarang == 0) {
        cout << "Penambahan stok dibatalkan.\n";
        return;
    }

    int id = static_cast<int>(nomorBarang) - 1;
    int ruangTersisa = MAKS_STOK - daftarBarang[id].stok;
    if (ruangTersisa == 0) {
        cout << "Stok barang sudah mencapai batas " << MAKS_STOK << ".\n";
        return;
    }
    cout << "Barang: " << daftarBarang[id].nama
         << " | Stok saat ini: " << daftarBarang[id].stok << '\n';
    if (!bacaAngka("Jumlah stok yang ditambahkan: ", 1, ruangTersisa, tambahan)) return;
    daftarBarang[id].stok += static_cast<int>(tambahan);
    cout << "Stok " << daftarBarang[id].nama << " berhasil ditambah " << tambahan
         << ". Stok sekarang: " << daftarBarang[id].stok << '\n';
}

// Linear search: periksa nama satu per satu, dengan kecocokan sebagian teks.
void cariBarang() {
    cout << "\n--- CARI BARANG ---\n";
    if (jumlahBarang == 0) {
        cout << "Belum ada barang untuk dicari.\n";
        return;
    }
    string kataKunci;
    if (!bacaTeks("Masukkan kata kunci nama barang: ", kataKunci)) return;

    bool ditemukan = false;
    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].nama.find(kataKunci) != string::npos) {
            tampilkanBarang(i);
            ditemukan = true;
        }
    }
    if (!ditemukan) {
        cout << "Barang dengan kata kunci \"" << kataKunci << "\" tidak ditemukan.\n";
    }
}

// Pointer menukar seluruh struct agar nama, stok, kategori, dan detail tetap sesuai.
void tukarBarang(Barang* a, Barang* b) {
    Barang sementara = *a;
    *a = *b;
    *b = sementara;
}

// Bubble sort membandingkan pasangan harga yang bersebelahan.
void urutkanBarang() {
    cout << "\n--- URUTKAN BARANG ---\n";
    if (jumlahBarang < 2) {
        cout << "Minimal butuh 2 barang untuk diurutkan.\n";
        return;
    }
    long long kriteria;
    cout << "1. Termurah ke Termahal\n2. Termahal ke Termurah\n";
    if (!bacaAngka("Pilihan: ", 1, 2, kriteria)) return;

    for (int i = 0; i < jumlahBarang - 1; i++) {
        for (int j = 0; j < jumlahBarang - 1 - i; j++) {
            bool perluTukar;
            if (kriteria == 1) {
                perluTukar = daftarBarang[j].harga > daftarBarang[j + 1].harga;
            } else {
                perluTukar = daftarBarang[j].harga < daftarBarang[j + 1].harga;
            }
            if (perluTukar) {
                tukarBarang(&daftarBarang[j], &daftarBarang[j + 1]);
            }
        }
    }
    cout << "Data berhasil diurutkan.\n";
    lihatBarang();
}

// true jika pembayaran selesai; false jika dibatalkan atau input berakhir.
bool prosesTransaksi(int* keranjang) {
    cout << "\n--- TRANSAKSI KASIR ---\n";

    long long totalBayar = 0;
    bool lanjut = true;

    while (lanjut) {
        lihatBarang();
        cout << "Stok daftar belum dikurangi pesanan yang belum dibayar.\n";
        long long nomorBarang, jumlahBeli;
        if (!bacaAngka("Pilih nomor barang (0 = batalkan transaksi): ",
                       0, jumlahBarang, nomorBarang)) {
            return false;
        }
        if (nomorBarang == 0) {
            return false;
        }

        int id = static_cast<int>(nomorBarang) - 1;
        int sisaStok = daftarBarang[id].stok - keranjang[id];
        if (sisaStok == 0) {
            cout << "Stok yang bisa ditambahkan ke keranjang sudah habis.\n";
            continue;
        }
        cout << "Sisa yang bisa dibeli: " << sisaStok << '\n';
        if (!bacaAngka("Jumlah beli: ", 1, sisaStok, jumlahBeli)) {
            return false;
        }

        long long subtotal = daftarBarang[id].harga * jumlahBeli;
        if (subtotal > MAKS_UANG - totalBayar) {
            cout << "Total pesanan melebihi batas pembayaran. Item tidak ditambahkan.\n";
            continue;
        }
        keranjang[id] += static_cast<int>(jumlahBeli);
        totalBayar += subtotal;
        cout << "Ditambahkan ke pesanan (Subtotal: Rp" << subtotal << ").\n";
        if (!bacaJawaban("Tambah item lain? (y/n): ", lanjut)) {
            return false;
        }
    }

    cout << "\n--- RINGKASAN PESANAN ---\n";
    for (int i = 0; i < jumlahBarang; i++) {
        if (keranjang[i] > 0) {
            cout << daftarBarang[i].nama << " (" << keranjang[i] << " x Rp" << daftarBarang[i].harga
                 << ") = Rp" << daftarBarang[i].harga * keranjang[i] << '\n';
        }
    }
    cout << "TOTAL BAYAR: Rp" << totalBayar << '\n';

    bool konfirmasi;
    if (!bacaJawaban("Lanjut ke pembayaran? (y/n): ", konfirmasi)
        || !konfirmasi) {
        return false;
    }

    long long uangBayar;
    while (true) {
        if (!bacaAngka("Uang pembayaran (Rp, 0 = batalkan): ",
                       0, MAKS_UANG, uangBayar) || uangBayar == 0) {
            return false;
        }
        if (uangBayar >= totalBayar) break;
        cout << "Uang kurang Rp" << totalBayar - uangBayar
             << ". Masukkan ulang jumlah uang pembayaran.\n";
    }

    // Stok baru dikurangi setelah pembayaran cukup, sehingga batal tidak mengubahnya.
    for (int i = 0; i < jumlahBarang; i++) {
        daftarBarang[i].stok -= keranjang[i];
    }



    cout << "\n================ STRUK PEMBAYARAN ================\n";
    int nomorItem = 1;
    for (int i = 0; i < jumlahBarang; i++) {
        if (keranjang[i] > 0) {
            cout << nomorItem << ". " << daftarBarang[i].nama
                 << " (" << keranjang[i] << " x Rp" << daftarBarang[i].harga << ")"
                 << " = Rp" << daftarBarang[i].harga * keranjang[i] << '\n';
            nomorItem++;
        }
    }
    cout << "--------------------------------------------------\n";
    cout << "TOTAL BAYAR: Rp" << totalBayar << '\n';
    cout << "UANG BAYAR: Rp" << uangBayar << '\n';
    cout << "KEMBALIAN: Rp" << uangBayar - totalBayar << '\n';
    cout << "==================================================\n";
    return true;
}

void transaksi() {
    if (jumlahBarang == 0) {
        cout << "Belum ada barang untuk ditransaksikan.\n";
        return;
    }
    int* keranjang = new (nothrow) int[jumlahBarang]{};
    if (keranjang == nullptr) {
        cout << "Memori keranjang tidak cukup.\n";
        return;
    }
    // Keranjang tetap dilepas, baik transaksi berhasil maupun dibatalkan.
    bool selesai = prosesTransaksi(keranjang);
    delete[] keranjang;
    if (!selesai) {
        cout << "Transaksi dibatalkan. Stok tidak berubah.\n";
    }
}

void tampilkanMenu() {
    cout << "\n=== PROGRAM KASIR ===\n";
    cout << "1. Tambah barang\n";
    cout << "2. Lihat barang\n";
    cout << "3. Cari barang\n";
    cout << "4. Urutkan barang\n";
    cout << "5. Transaksi\n";
    cout << "6. Tambah stok\n";
    cout << "7. Keluar\n";
    cout << "Ketik /batal pada isian apa pun untuk kembali ke menu utama.\n";
}

int main() {
    daftarBarang = new (nothrow) Barang[kapasitas];
    if (daftarBarang == nullptr) {
        cerr << "Gagal mengalokasikan memori barang.\n";
        return 1;
    }

    if (!inisialisasiDataAwal()) {
        delete[] daftarBarang;
        daftarBarang = nullptr;
        return 1;
    }
    cout << "Data hanya tersimpan selama program berjalan.\n";
    long long pilihan = 0;
    do {
        tampilkanMenu();
        if (!bacaAngka("Pilih menu: ", 1, 7, pilihan)) {
            if (!cin) break;
            continue;
        }
        switch (pilihan) {
            case 1:
                tambahBarang();
                break;
            case 2:
                lihatBarang();
                break;
            case 3:
                cariBarang();
                break;
            case 4:
                urutkanBarang();
                break;
            case 5:
                transaksi();
                break;
            case 6:
                tambahStok();
                break;
            case 7:
                break;
        }
        if (!cin) break;
    } while (pilihan != 7);

    delete[] daftarBarang;
    daftarBarang = nullptr;
    cout << "Terima kasih. Program selesai.\n";
    return 0;
}

