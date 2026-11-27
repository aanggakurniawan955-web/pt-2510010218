
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// PROTOTYPE SEMBILAN FUNGSI
int bacaJumlahMahasiswa();
bool namaValid(const string& nama);
void rapikanNama(string& nama);
double bacaNilai(const string& komponen);
void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas);
string tentukanHurufMutu(double nilai);
void perbaruiPenghitung(const string& huruf_mutu,
                        int& jumlah_a, int& jumlah_b,
                        int& jumlah_c, int& jumlah_d,
                        int& jumlah_e);
void tampilkanLaporan(int jumlah_mahasiswa, int jumlah_lulus,
                      double total_nilai, const string& nama_tertinggi,
                      double nilai_tertinggi, int jumlah_a,
                      int jumlah_b, int jumlah_c,
                      int jumlah_d, int jumlah_e);

// FUNGSI 1: MEMBACA JUMLAH MAHASISWA
int bacaJumlahMahasiswa() {
    int jumlah = 0;

    cout << "Jumlah mahasiswa (paling sedikit 1): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 1) {
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Masukkan harus berupa angka. ";
        } else {
            cout << "Jumlah minimal 1. ";
        }

        cout << "Coba lagi: ";
        cin >> jumlah;
    }

    cin.ignore(1000, '\n');
    return jumlah;
}

// FUNGSI 2: MEMERIKSA NAMA
bool namaValid(const string& nama) {
    bool ada_huruf = false;
    bool ada_angka = false;

    for (int i = 0; i < static_cast<int>(nama.length()); i++) {
        unsigned char karakter =
            static_cast<unsigned char>(nama[i]);

        if (!isspace(karakter)) {
            ada_huruf = true;
        }

        if (isdigit(karakter)) {
            ada_angka = true;
        }
    }

    return ada_huruf && !ada_angka;
}

// FUNGSI 3: MERAPIKAN NAMA
void rapikanNama(string& nama) {
    bool awal_kata = true;

    for (int i = 0; i < static_cast<int>(nama.length()); i++) {
        unsigned char karakter =
            static_cast<unsigned char>(nama[i]);

        if (isspace(karakter)) {
            awal_kata = true;
        } else if (awal_kata) {
            nama[i] = static_cast<char>(toupper(karakter));
            awal_kata = false;
        } else {
            nama[i] = static_cast<char>(tolower(karakter));
        }
    }
}

// FUNGSI 4: MEMBACA NILAI DENGAN AMAN
double bacaNilai(const string& komponen) {
    double nilai = 0;

    cout << komponen << " : ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Masukan harus berupa angka. ";
        } else {
            cout << "Nilai harus antara 0 sampai 100. ";
        }

        cout << "Masukkan " << komponen << " kembali: ";
        cin >> nilai;
    }

    cin.ignore(1000, '\n');
    return nilai;
}

// FUNGSI 5: MEMBACA DATA MAHASISWA
void bacaData(string& nama, string& npm,
              double& kehadiran, double& mingguan,
              double& uts, double& uas) {

    bool sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        if (!namaValid(nama)) {
            cout << "Nama tidak boleh kosong atau mengandung angka.\n";
        } else {
            sah = true;
        }

    } while (!sah);

    rapikanNama(nama);

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaNilai("Kehadiran");
    mingguan = bacaNilai("Mingguan");
    uts = bacaNilai("UTS");
    uas = bacaNilai("UAS");
}

// FUNGSI 6: MENGHITUNG NILAI AKHIR
double hitungNilaiAkhir(double kehadiran, double mingguan,
                        double uts, double uas) {

    const double BOBOT_KEHADIRAN = 0.10;
    const double BOBOT_MINGGUAN = 0.45;
    const double BOBOT_UTS = 0.25;
    const double BOBOT_UAS = 0.20;

    return kehadiran * BOBOT_KEHADIRAN
         + mingguan * BOBOT_MINGGUAN
         + uts * BOBOT_UTS
         + uas * BOBOT_UAS;
}

// FUNGSI 7: MENENTUKAN HURUF MUTU
string tentukanHurufMutu(double nilai) {
    if (nilai >= 80) {
        return "A";
    } else if (nilai >= 75) {
        return "B+";
    } else if (nilai >= 70) {
        return "B";
    } else if (nilai >= 65) {
        return "C+";
    } else if (nilai >= 60) {
        return "C";
    } else if (nilai >= 40) {
        return "D";
    } else {
        return "E";
    }
}

// FUNGSI 8: MEMPERBARUI PENGHITUNG HURUF MUTU
void perbaruiPenghitung(const string& huruf_mutu,
                        int& jumlah_a, int& jumlah_b,
                        int& jumlah_c, int& jumlah_d,
                        int& jumlah_e) {

    switch (huruf_mutu[0]) {
        case 'A':
            jumlah_a++;
            break;
        case 'B':
            jumlah_b++;
            break;
        case 'C':
            jumlah_c++;
            break;
        case 'D':
            jumlah_d++;
            break;
        default:
            jumlah_e++;
    }
}

// FUNGSI 9: MENAMPILKAN LAPORAN KELAS
void tampilkanLaporan(int jumlah_mahasiswa, int jumlah_lulus,
                      double total_nilai, const string& nama_tertinggi,
                      double nilai_tertinggi, int jumlah_a,
                      int jumlah_b, int jumlah_c,
                      int jumlah_d, int jumlah_e) {

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";
    cout << "Rata-rata kelas  : "
         << total_nilai / jumlah_mahasiswa << "\n";
    cout << "Tertinggi        : " << nama_tertinggi
         << " (" << nilai_tertinggi << ")\n";

    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;

        if (huruf == 'A') {
            banyak = jumlah_a;
        } else if (huruf == 'B') {
            banyak = jumlah_b;
        } else if (huruf == 'C') {
            banyak = jumlah_c;
        } else if (huruf == 'D') {
            banyak = jumlah_d;
        } else {
            banyak = jumlah_e;
        }

        cout << huruf << " | ";

        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }

        cout << " " << banyak << "\n";
    }
}

// PROGRAM UTAMA
int main() {
    cout << "=== SiNilai v0.7 ===\n";

    int jumlah_mahasiswa = bacaJumlahMahasiswa();

    cout << fixed << setprecision(2);

    double total_nilai = 0;
    int jumlah_lulus = 0;

    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    double nilai_tertinggi = -1;
    string nama_tertinggi;

    for (int i = 1; i <= jumlah_mahasiswa; i++) {
        string nama;
        string npm;

        double kehadiran = 0;
        double mingguan = 0;
        double uts = 0;
        double uas = 0;

        cout << "\n--- Mahasiswa ke-" << i
             << " dari " << jumlah_mahasiswa << " ---\n";

        bacaData(nama, npm, kehadiran, mingguan, uts, uas);

        double nilai_akhir = hitungNilaiAkhir(
            kehadiran, mingguan, uts, uas
        );

        string huruf_mutu = tentukanHurufMutu(nilai_akhir);

        bool lulus = nilai_akhir >= 60;

        cout << "  " << left << setw(20) << nama
             << right << setw(7) << nilai_akhir
             << "  " << left << setw(3) << huruf_mutu;

        if (lulus) {
            cout << "Lulus\n";
            jumlah_lulus++;
        } else {
            cout << "Belum lulus\n";
        }

        total_nilai += nilai_akhir;

        perbaruiPenghitung(
            huruf_mutu,
            jumlah_a, jumlah_b, jumlah_c,
            jumlah_d, jumlah_e
        );

        if (nilai_akhir > nilai_tertinggi) {
            nilai_tertinggi = nilai_akhir;
            nama_tertinggi = nama;
        }
    }

    tampilkanLaporan(
        jumlah_mahasiswa, jumlah_lulus,
        total_nilai, nama_tertinggi, nilai_tertinggi,
        jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e
    );

    return 0;
}
