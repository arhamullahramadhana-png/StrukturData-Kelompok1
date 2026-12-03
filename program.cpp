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

// ======================= SORTING & SEARCHING =======================
void bubbleSortKode(Buku data[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (data[j].kode > data[j + 1].kode) {
                Buku temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

int binarySearchKode(Buku data[], int n, int kode) {
    int kiri = 0, kanan = n - 1;
    while (kiri <= kanan) {
        int mid = (kiri + kanan) / 2;
        if (data[mid].kode == kode) return mid;
        else if (data[mid].kode < kode) kiri = mid + 1;
        else kanan = mid - 1;
    }
    return -1;
}

void menuSortingSearching(Buku data[], int n, bool &sudahUrut) {
    int pilih;
    do {
        cout << "\n--- SORTING DAN SEARCHING ---" << endl;
        cout << "1. Urutkan data (Bubble Sort)" << endl;
        cout << "2. Cari data berdasarkan Kode (Binary Search)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            bubbleSortKode(data, n);
            sudahUrut = true;
            cout << "\nData setelah diurutkan berdasarkan kode:" << endl;
            tampilkanData(data, n);
        } else if (pilih == 2) {
            if (!sudahUrut) {
                cout << "Data belum diurutkan" << endl;
            } else {
                int kode;
                cout << "Masukkan kode buku: ";
                cin >> kode;
                int idx = binarySearchKode(data, n, kode);
                if (idx == -1) {
                    cout << "Kode buku tidak ditemukan" << endl;
                } else {
                    cout << "Indeks     : " << idx << endl;
                    cout << "Judul      : " << data[idx].judul << endl;
                    cout << "Stok       : " << data[idx].stok << endl;
                    cout << "Tahun terbit: " << data[idx].tahun << endl;
                }
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}