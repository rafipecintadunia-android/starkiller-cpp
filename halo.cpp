
#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <sys/utsname.h>

using namespace std;

// WARNA TERMINAL
const string RESET  = "\033[0m";
const string RED    = "\033[31m";
const string GREEN  = "\033[32m";
const string YELLOW = "\033[33m";
const string CYAN   = "\033[36m";
const string BLUE   = "\033[34m";
const string BOLD   = "\033[1m";

// WAKTU SEKARANG
string waktuSekarang() {
    time_t sekarang = time(nullptr);
    tm* waktu = localtime(&sekarang);

    if (waktu == nullptr) {
        return "Waktu tidak tersedia";
    }

    stringstream ss;
    ss << put_time(waktu, "%d-%m-%Y %H:%M:%S");

    return ss.str();
}

// SIMPAN LOG
void simpanLog(const string& aktivitas) {
    ofstream file("log.txt", ios::app);

    if (file.is_open()) {
        file << "[" << waktuSekarang() << "] "
             << aktivitas << endl;
        file.close();
    }
}

// GARIS DASHBOARD
void garis() {
    cout << CYAN
         << "========================================"
         << RESET << endl;
}

// JUDUL
void judul() {
    cout << "\n";
    garis();

    cout << BOLD << GREEN;
    cout << "        STARKILLER SECURITY TOOL\n";
    cout << "              VERSION 1.1\n";
    cout << RESET;

    garis();
}

// DASHBOARD
void dashboard(const string& nama) {
    judul();

    cout << GREEN << " Pengguna : " << RESET << nama << endl;
    cout << GREEN << " Platform : " << RESET
         << "Termux Android" << endl;
    cout << GREEN << " Bahasa  : " << RESET << "C++17" << endl;
    cout << GREEN << " Status  : " << RESET
         << "AKTIF" << endl;
    cout << GREEN << " Waktu   : " << RESET
         << waktuSekarang() << endl;

    garis();
}

// INFORMASI PROGRAM
void informasi() {
    cout << "\n" << YELLOW;
    cout << "[ INFORMASI PROGRAM ]\n";
    cout << RESET;

    cout << "Nama       : STARKILLER\n";
    cout << "Versi      : 1.1\n";
    cout << "Platform   : Android / Termux\n";
    cout << "Bahasa     : C++17\n";
    cout << "Mode       : Defensive Security\n";
    cout << "Log        : log.txt\n";

    simpanLog("Membuka informasi program");
}

// PEMERIKSAAN SISTEM
void pemeriksaanSistem() {
    struct utsname sistem;

    cout << "\n" << YELLOW;
    cout << "[ PEMERIKSAAN SISTEM ]\n";
    cout << RESET;

    if (uname(&sistem) == 0) {
        cout << "Sistem      : " << sistem.sysname << endl;
        cout << "Hostname    : " << sistem.nodename << endl;
        cout << "Release     : " << sistem.release << endl;
        cout << "Version     : " << sistem.version << endl;
        cout << "Arsitektur  : " << sistem.machine << endl;
    } else {
        cout << RED
             << "Informasi sistem tidak tersedia."
             << RESET << endl;
    }

    cout << "Waktu       : " << waktuSekarang() << endl;
    cout << GREEN
         << "Pemeriksaan selesai.\n"
         << RESET;

    simpanLog("Melakukan pemeriksaan sistem lokal");
}

// PEMERIKSAAN DASAR
void pemeriksaanDasar() {
    cout << "\n" << YELLOW;
    cout << "[ PEMERIKSAAN DASAR ]\n";
    cout << RESET;

    cout << GREEN
         << "[OK] Program berjalan normal.\n"
         << "[OK] Terminal dapat digunakan.\n"
         << "[OK] Sistem pencatatan tersedia.\n"
         << RESET;

    cout << "Mode: Pemeriksaan lokal read-only.\n";

    simpanLog("Pemeriksaan dasar selesai");
}

// LIHAT LOG
void lihatLog() {
    ifstream file("log.txt");
    string baris;

    cout << "\n" << YELLOW;
    cout << "[ RIWAYAT AKTIVITAS ]\n";
    cout << RESET;

    if (!file.is_open()) {
        cout << RED << "Belum ada file log.\n"
             << RESET;
        return;
    }

    while (getline(file, baris)) {
        cout << baris << endl;
    }

    file.close();
}

// TENTANG PROGRAM
void tentang() {
    cout << "\n" << CYAN;
    cout << "[ TENTANG STARKILLER ]\n";
    cout << RESET;

    cout << "STARKILLER Security Tool v1.1\n";
    cout << "Dibuat untuk pembelajaran C++.\n";
    cout << "Mendukung pemeriksaan keamanan defensif.\n";
    cout << "Tidak menjalankan eksploitasi.\n";

    simpanLog("Membuka menu tentang");
}

// JEDA
void jeda() {
    cout << "\nTekan Enter untuk kembali ke menu...";
    string kosong;
    getline(cin, kosong);
}

// MENU UTAMA
int main() {
    string nama;
    string input;
    int pilihan;

    cout << CYAN;
    judul();
    cout << RESET;

    cout << "Masukkan nama Anda: ";
    getline(cin, nama);

    if (nama.empty()) {
        nama = "Pengguna";
    }

    cout << GREEN;
    cout << "\nSelamat datang, " << nama << "!\n";
    cout << "STARKILLER berhasil dijalankan!\n";
    cout << RESET;

    simpanLog("Program dimulai oleh " + nama);

    do {
        dashboard(nama);

        cout << BOLD << "\nMENU UTAMA\n" << RESET;

        cout << "1. Informasi Program\n";
        cout << "2. Pemeriksaan Dasar\n";
        cout << "3. Pemeriksaan Sistem\n";
        cout << "4. Riwayat Aktivitas\n";
        cout << "5. Tentang Starkiller\n";
        cout << "0. Keluar\n";

        cout << "\nPilih menu: ";

        getline(cin, input);

        try {
            size_t posisi;
            pilihan = stoi(input, &posisi);

            if (posisi != input.size()) {
                throw invalid_argument("Input tidak valid");
            }
        }
        catch (...) {
            cout << RED
                 << "\nInput tidak valid! Masukkan angka menu.\n"
                 << RESET;
            jeda();
            continue;
        }

        switch (pilihan) {
            case 1:
                informasi();
                jeda();
                break;

            case 2:
                pemeriksaanDasar();
                jeda();
                break;

            case 3:
                pemeriksaanSistem();
                jeda();
                break;

            case 4:
                lihatLog();
                jeda();
                break;

            case 5:
                tentang();
                jeda();
                break;

            case 0:
                cout << GREEN;
                cout << "\nTerima kasih, " << nama << "!\n";
                cout << "STARKILLER berhasil ditutup.\n";
                cout << RESET;

                simpanLog("Program ditutup");
                break;

            default:
                cout << RED
                     << "\nPilihan tidak tersedia!\n"
                     << RESET;
                jeda();
        }

    } while (pilihan != 0);

    return 0;
}
