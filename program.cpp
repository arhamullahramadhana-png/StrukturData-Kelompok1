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

// ======================= STACK =======================
void initStack(StackBuku &s) { s.top = -1; }

bool push(StackBuku &s, Buku b) {
    if (s.top == KAP_STACK - 1) {
        cout << "Stack penuh" << endl;
        return false;
    }
    s.top++;
    s.item[s.top] = b;
    return true;
}

bool pop(StackBuku &s, Buku &out) {
    if (s.top == -1) {
        cout << "Stack kosong" << endl;
        return false;
    }
    out = s.item[s.top];
    s.top--;
    return true;
}

bool peek(StackBuku &s, Buku &out) {
    if (s.top == -1) {
        cout << "Stack kosong" << endl;
        return false;
    }
    out = s.item[s.top];
    return true;
}

void tampilkanStack(StackBuku &s) {
    if (s.top == -1) {
        cout << "Stack kosong" << endl;
        return;
    }
    cout << "Isi stack (top ke bottom):" << endl;
    for (int i = s.top; i >= 0; i--) {
        cout << (i == s.top ? "[TOP] " : "      ")
             << s.item[i].kode << " | " << s.item[i].judul << " | stok "
             << s.item[i].stok << " | " << s.item[i].tahun << endl;
    }
}

void menuStack(Buku data[], int n, StackBuku &s) {
    int pilih;
    do {
        cout << "\n--- STACK ---" << endl;
        cout << "1. Push (input Kode)" << endl;
        cout << "2. Pop" << endl;
        cout << "3. Peek" << endl;
        cout << "4. Tampilkan stack" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            int kode;
            cout << "Masukkan kode buku: ";
            cin >> kode;
            int idx = cariLinear(data, n, kode);
            if (idx == -1) {
                cout << "Data tidak ditemukan" << endl;
            } else if (push(s, data[idx])) {
                cout << "Push berhasil: " << data[idx].kode << " - "
                     << data[idx].judul << endl;
            }
        } else if (pilih == 2) {
            Buku b;
            if (pop(s, b))
                cout << "Data dikeluarkan: " << b.kode << " - " << b.judul << endl;
        } else if (pilih == 3) {
            Buku b;
            if (peek(s, b))
                cout << "Data di top: " << b.kode << " - " << b.judul << endl;
        } else if (pilih == 4) {
            tampilkanStack(s);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}


// ======================= MAIN =======================
int main() {
    Buku data[KAPASITAS] = {
        {207, "Kamus Bahasa Inggris", 10, 2021},
        {203, "Algoritma Pemrograman", 5, 2023},
        {210, "Basis Data", 7, 2020},
        {201, "Jaringan Komputer", 9, 2022},
        {208, "Sistem Operasi", 4, 2024},
        {205, "Kalkulus Dasar", 12, 2019},
        {202, "Fisika Terapan", 6, 2021},
        {209, "Elektronika Dasar", 3, 2023}
    };
    int jumlah = 8;
    bool sudahUrut = false;
    StackBuku stack;
    initStack(stack);

    cout << "Data awal:" << endl;
    tampilkanData(data, jumlah);

    int pilih;
    do {
        cout << "\n===== MENU DATA BUKU PERPUSTAKAAN =====" << endl;
        cout << "1. Tampilkan data" << endl;
        cout << "2. Sorting dan Searching" << endl;
        cout << "3. Stack" << endl;
        cout << "4. Tambah data" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1: tampilkanData(data, jumlah); break;
            case 2: menuSortingSearching(data, jumlah, sudahUrut); break;
            case 3: menuStack(data, jumlah, stack); break;
            case 4:
                if (tambahdata(data, jumlah)) sudahUrut = false; // urutan bisa rusak
                break;
            case 0: cout << "Program selesai" << endl; break;
            default: cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);

    return 0;
}