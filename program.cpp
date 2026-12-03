#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int KAPASITAS = 20;
const int KAP_STACK = 3;

struct Buku {
    int kode;
    string judul;
    int stok;
    int tahun;
};

struct StackBuku {
    Buku item[KAP_STACK];
    int top;
};

// ======================= DATA UTAMA =======================
void tampilkanData(Buku data[], int n) {
    cout << "\n" << left << setw(6) << "No" << setw(8) << "Kode"
         << setw(28) << "Judul Buku" << setw(8) << "Stok"
         << setw(12) << "Tahun" << endl;
    cout << string(62, '-') << endl;
    for (int i = 0; i < n; i++) {
        cout << left << setw(6) << i + 1 << setw(8) << data[i].kode
             << setw(28) << data[i].judul << setw(8) << data[i].stok
             << setw(12) << data[i].tahun << endl;
    }
    cout << string(62, '-') << endl;
}

// Pencarian linear pada array utama (untuk mengambil record berdasarkan kode)
int cariLinear(Buku data[], int n, int kode) {
    for (int i = 0; i < n; i++) {
        if (data[i].kode == kode) return i;
    }
    return -1;
}

// Tambah data; mengembalikan true jika berhasil
bool tambahdata(Buku data[], int &n) {
    if (n >= KAPASITAS) {
        cout << "Array penuh, data tidak dapat ditambah." << endl;
        return false;
    }
    Buku b;
    cout << "Kode buku   : ";
    cin >> b.kode;
    if (cariLinear(data, n, b.kode) != -1) {
        cout << "Kode sudah ada, data tidak ditambahkan." << endl;
        return false;
    }
    cin.ignore(1000, '\n');
    cout << "Judul buku  : ";
    getline(cin, b.judul);
    cout << "Stok        : ";
    cin >> b.stok;
    cout << "Tahun terbit: ";
    cin >> b.tahun;
    data[n] = b;
    n++;
    cout << "Data berhasil ditambahkan." << endl;
    return true;
}
