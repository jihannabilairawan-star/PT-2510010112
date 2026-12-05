
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS_BARANG = 10;

// Tingkat 1: fungsi yang dipanggil oleh main
void tampilkanBarang(const string nama[], const int harga[], const int stok[], int jumlah);
void layaniPembeli(const string nama[], const int harga[], int stok[], int terjual[], int jumlah);
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah);

// Tingkat 2: fungsi pembantu
int bacaBulat(string label, int bawah, int atas);
int cetakStruk(const string nama[], const int harga[], const int beli[], int jumlah);
int indeksTerlaris(const int terjual[], int jumlah);

int main() {
    string nama[MAKS_BARANG] = {
        "Beras", "Minyak Goreng", "Gula", "Mie Instan", "Telur"
    };
7
    int harga[MAKS_BARANG] = {15000, 18000, 14000, 3500, 28000};
    int stok[MAKS_BARANG] = {20, 15, 25, 50, 10};
    int terjual[MAKS_BARANG] = {};
    int jumlah_barang = 5;

    int pilihan = 0;

    do {
        cout << "\n=== Kasir Minimarket ===\n";
        cout << "1. Lihat barang\n";
        cout << "2. Layani pembeli\n";
        cout << "3. Rekap penjualan\n";
        cout << "0. Selesai\n";

        pilihan = bacaBulat("Pilihan", 0, 3);

        switch (pilihan) {
            case 1:
                tampilkanBarang(nama, harga, stok, jumlah_barang);
                break;

            case 2:
                layaniPembeli(nama, harga, stok, terjual, jumlah_barang);
                break;

            case 3:
                cetakRekap(nama, harga, terjual, jumlah_barang);
                break;

            default:
                cout << "Kasir ditutup. Terima kasih.\n";
        }

    } while (pilihan != 0);

    return 0;
}

// Menampilkan daftar barang beserta harga dan stok.
void tampilkanBarang(const string nama[], const int harga[], const int stok[], int jumlah) {
    cout << "\nNo  Nama Barang       Harga    Stok\n";

    for (int i = 0; i < jumlah; i++) {
        cout << setw(2) << i + 1 << "  "
             << left << setw(17) << nama[i]
             << right << setw(7) << harga[i]
             << setw(7) << stok[i] << "\n";
    }
}

// Melayani satu pembeli dan memperbarui stok serta jumlah terjual.
void layaniPembeli(const string nama[], const int harga[], int stok[], int terjual[], int jumlah) {
    int beli[MAKS_BARANG] = {};

    tampilkanBarang(nama, harga, stok, jumlah);

    int nomor = bacaBulat("Nomor barang (0 selesai)", 0, jumlah);

    while (nomor != 0) {
        int i = nomor - 1;
        int sisa = stok[i] - beli[i];

        if (sisa == 0) {
            cout << "Stok " << nama[i] << " habis.\n";
        } else {
            cout << "Sisa " << nama[i] << ": " << sisa << "\n";
            int banyak = bacaBulat("Jumlah beli", 1, sisa);
            beli[i] += banyak;
        }

        nomor = bacaBulat("Nomor barang (0 selesai)", 0, jumlah);
    }

    int total = cetakStruk(nama, harga, beli, jumlah);

    if (total > 0) {
        for (int i = 0; i < jumlah; i++) {
            stok[i] -= beli[i];
            terjual[i] += beli[i];
        }
    }
}

// Menampilkan rekap penjualan dan barang terlaris.
void cetakRekap(const string nama[], const int harga[], const int terjual[], int jumlah) {
    int total = 0;
    int jumlah_terjual = 0;

    cout << "\n--- Rekap Penjualan ---\n";

    for (int i = 0; i < jumlah; i++) {
        if (terjual[i] > 0) {
            cout << left << setw(17) << nama[i]
                 << right << setw(4) << terjual[i]
                 << " x " << setw(7) << harga[i]
                 << " = " << setw(8) << terjual[i] * harga[i] << "\n";

            total += terjual[i] * harga[i];
            jumlah_terjual += terjual[i];
        }
    }

    cout << "Total pendapatan : " << total << "\n";
    cout << "Jumlah terjual   : " << jumlah_terjual << "\n";

    if (jumlah_terjual > 0) {
        int t = indeksTerlaris(terjual, jumlah);
        cout << "Barang terlaris  : " << nama[t]
             << " (" << terjual[t] << " unit)\n";
    } else {
        cout << "Belum ada penjualan.\n";
    }
}

// Membaca bilangan bulat dalam rentang bawah sampai atas.
int bacaBulat(string label, int bawah, int atas) {
    int n = 0;

    cout << label << ": ";
    cin >> n;

    while (cin.fail() || n < bawah || n > atas) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat " << bawah
             << " sampai " << atas << ". " << label << ": ";
        cin >> n;
    }

    return n;
}

// Mencetak rincian pembelian dan mengembalikan total pembayaran.
int cetakStruk(const string nama[], const int harga[], const int beli[], int jumlah) {
    int total = 0;

    cout << "\n--- Struk Pembelian ---\n";

    for (int i = 0; i < jumlah; i++) {
        if (beli[i] > 0) {
            cout << left << setw(17) << nama[i]
                 << right << setw(3) << beli[i]
                 << " x " << setw(7) << harga[i]
                 << " = " << setw(8) << beli[i] * harga[i] << "\n";

            total += beli[i] * harga[i];
        }
    }

    if (total == 0) {
        cout << "Tidak ada pembelian.\n";
    } else {
        cout << "Total pembayaran : " << total << "\n";
    }

    return total;
}

// Menentukan indeks barang dengan jumlah penjualan terbanyak.
int indeksTerlaris(const int terjual[], int jumlah) {
    int terlaris = 0;

    for (int i = 1; i < jumlah; i++) {
        if (terjual[i] > terjual[terlaris]) {
            terlaris = i;
        }
    }

    return terlaris;
}
