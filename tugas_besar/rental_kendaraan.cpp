// rental_kendaraan.cpp: Tugas Besar Pemrograman Terstruktur, tema Rental Kendaraan.
// Pertemuan 15: rancangan dan fitur inti. Berkas dikerjakan pada Pertemuan 16.
#include <cstdlib>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 100;
const string BERKAS = "kendaraan.txt";

struct Kendaraan {
    string plat;
    string jenis;
    int tarif;
    bool disewa;
    long long pendapatan;
};

int bacaBulat(string label, int bawah, int atas);
string bacaTeks(string label);
string bacaKata(string label);
int cariPlat(const Kendaraan daftar[], int jumlah, string plat);
void tambahKendaraan(Kendaraan daftar[], int& jumlah);
void daftarKendaraan(const Kendaraan daftar[], int jumlah);
void sewaKendaraan(Kendaraan daftar[], int jumlah);
void kembalikanKendaraan(Kendaraan daftar[], int jumlah);
void rekapPendapatan(const Kendaraan daftar[], int jumlah);
int muatDaftar(Kendaraan daftar[], string nama_berkas);
bool simpanDaftar(const Kendaraan daftar[], int jumlah, string nama_berkas);

int main() {
    Kendaraan daftar[MAKS];
    int jumlah = muatDaftar(daftar, BERKAS);
    int pilihan = 0;
    cout << "=== Rental Kendaraan ===\n";

    do {
        cout << "\n1. Tambah kendaraan\n";
        cout << "2. Daftar kendaraan\n";
        cout << "3. Sewa\n";
        cout << "4. Kembalikan\n";
        cout << "5. Rekap pendapatan\n";
        cout << "0. Simpan dan selesai\n";
        pilihan = bacaBulat("Pilihan", 0, 5);

        switch (pilihan) {
            case 1:
                tambahKendaraan(daftar, jumlah);
                break;
            case 2:
                daftarKendaraan(daftar, jumlah);
                break;
            case 3:
                sewaKendaraan(daftar, jumlah);
                break;
            case 4:
                kembalikanKendaraan(daftar, jumlah);
                break;
            case 5:
                rekapPendapatan(daftar, jumlah);
                break;
            default:
                if (simpanDaftar(daftar, jumlah, BERKAS)) {
                    cout << "Data tersimpan.\n";
                } else {
                    cout << "Penyimpanan berkas dikerjakan pada Pertemuan 16.\n";
                }
        }
    } while (pilihan != 0);
    return 0;
}

int bacaBulat(string label, int bawah, int atas) {
    int nilai = 0;
    cout << label << " (" << bawah << " sampai " << atas << "): ";
    cin >> nilai;
    while (cin.fail() || nilai < bawah || nilai > atas) {
        if (cin.eof()) {
            exit(0);
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus bilangan bulat " << bawah << " sampai " << atas << ". Coba lagi: ";
        cin >> nilai;
    }
    cin.ignore(1000, '\n');
    return nilai;
}

string bacaTeks(string label) {
    string teks;
    do {
        cout << label << ": ";
        if (!getline(cin, teks)) {
            exit(0);
        }
    } while (teks.find_first_not_of(" \t") == string::npos);
    return teks;
}

string bacaKata(string label) {
    string kata = bacaTeks(label);
    while (kata.find_first_of(" \t") != string::npos) {
        cout << "Tidak boleh ada spasi.\n";
        kata = bacaTeks(label);
    }
    return kata;
}

int cariPlat(const Kendaraan daftar[], int jumlah, string plat) {
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].plat == plat) {
            return i;
        }
    }
    return -1;
}

void tambahKendaraan(Kendaraan daftar[], int& jumlah) {
    if (jumlah == MAKS) {
        cout << "Daftar kendaraan penuh.\n";
        return;
    }
    string plat = bacaKata("Plat (tanpa spasi)");
    if (cariPlat(daftar, jumlah, plat) != -1) {
        cout << "Plat sudah terdaftar.\n";
        return;
    }
    daftar[jumlah].plat = plat;
    daftar[jumlah].jenis = bacaTeks("Jenis kendaraan");
    daftar[jumlah].tarif = bacaBulat("Tarif per hari", 10000, 5000000);
    daftar[jumlah].disewa = false;
    daftar[jumlah].pendapatan = 0;
    jumlah++;
    cout << "Kendaraan ditambahkan.\n";
}

void daftarKendaraan(const Kendaraan daftar[], int jumlah) {
    if (jumlah == 0) {
        cout << "Belum ada kendaraan.\n";
        return;
    }
    for (int i = 0; i < jumlah; i++) {
        cout << daftar[i].plat << " | " << daftar[i].jenis << " | Rp" << daftar[i].tarif
             << "/hari | " << (daftar[i].disewa ? "disewa" : "tersedia") << "\n";
    }
}

void sewaKendaraan(Kendaraan daftar[], int jumlah) {
    int i = cariPlat(daftar, jumlah, bacaKata("Plat"));
    if (i == -1) {
        cout << "Kendaraan tidak ditemukan.\n";
        return;
    }
    if (daftar[i].disewa) {
        cout << "Kendaraan sedang disewa.\n";
        return;
    }
    int hari = bacaBulat("Lama sewa (hari)", 1, 30);
    long long biaya = static_cast<long long>(hari) * daftar[i].tarif;
    daftar[i].disewa = true;
    daftar[i].pendapatan += biaya;
    cout << "Biaya sewa: Rp" << biaya << "\n";
}

void kembalikanKendaraan(Kendaraan daftar[], int jumlah) {
    int i = cariPlat(daftar, jumlah, bacaKata("Plat"));
    if (i == -1) {
        cout << "Kendaraan tidak ditemukan.\n";
    } else if (!daftar[i].disewa) {
        cout << "Kendaraan itu tidak sedang disewa.\n";
    } else {
        daftar[i].disewa = false;
        cout << "Kendaraan sudah dikembalikan.\n";
    }
}

void rekapPendapatan(const Kendaraan daftar[], int jumlah) {
    long long total = 0;
    for (int i = 0; i < jumlah; i++) {
        cout << daftar[i].plat << ": Rp" << daftar[i].pendapatan << "\n";
        total += daftar[i].pendapatan;
    }
    cout << "Total pendapatan: Rp" << total << "\n";
}

// Stub Pertemuan 16 (nama parameter ditulis saat dirinci)
int muatDaftar(Kendaraan[], string) {
    return 0;
}

bool simpanDaftar(const Kendaraan[], int, string) {
    return false;
}
