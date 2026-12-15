
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <sys/utsname.h>

using namespace std;

// ======================================
// STARKILLER SECURITY TOOL VERSION 2.0
// ======================================

const string RESET  = "\033[0m";
const string GREEN  = "\033[32m";
const string CYAN   = "\033[36m";
const string RED    = "\033[31m";
const string YELLOW = "\033[33m";
const string BOLD   = "\033[1m";

const string LOG_FILE = "log.txt";

// ======================================
// WAKTU
// ======================================

string waktuSekarang() {
    time_t sekarang = time(nullptr);
    tm* waktu = localtime(&sekarang);

    if (waktu == nullptr)
        return "Tidak tersedia";

    stringstream ss;
    ss << put_time(waktu, "%d-%m-%Y %H:%M:%S");

    return ss.str();
}

// ======================================
// TAMPILAN
// ======================================

void garis() {
    cout << CYAN
         << "========================================"
         << RESET << '\n';
}

void judul() {
    garis();

    cout << GREEN << BOLD;
    cout << "          STARKILLER TOOL\n";
    cout << "              VERSION 2.0\n";
    cout << RESET;

    garis();
}

// ======================================
// LOG AKTIVITAS
// ======================================

bool simpanLog(const string& aktivitas) {
    ofstream file(LOG_FILE, ios::app);

    if (!file.is_open())
        return false;

    file << "[" << waktuSekarang() << "] "
         << aktivitas << '\n';

    return file.good();
}

// ======================================
// DASHBOARD
// ======================================

void dashboard(const string& nama) {
    judul();

    cout << " Pengguna : " << nama << '\n';
    cout << " Platform : Termux Android\n";
    cout << " Bahasa   : C++17\n";

    cout << " Status   : "
         << GREEN << "AKTIF" << RESET << '\n';

    cout << " Waktu    : " << waktuSekarang() << '\n';

    garis();
}

// ======================================
// INFORMASI PROGRAM
// ======================================

void informasi() {
    cout << "\n[ INFORMASI PROGRAM ]\n";

    cout << "Nama     : STARKILLER\n";
    cout << "Versi    : 2.0\n";
    cout << "Platform : Android / Termux\n";
    cout << "Bahasa   : C++17\n";
    cout << "Mode     : Defensive Security\n";

    simpanLog("Informasi program dibuka");
}

// ======================================
// PEMERIKSAAN DASAR
// ======================================

void pemeriksaanDasar() {
    cout << "\n[ PEMERIKSAAN DASAR ]\n";

    cout << GREEN;
    cout << "[OK] Program berjalan normal.\n";
    cout << "[OK] Terminal aktif.\n";
    cout << "[OK] Waktu sistem tersedia.\n";
    cout << RESET;

    ofstream file(LOG_FILE, ios::app);

    if (file.is_open()) {
        cout << GREEN << "[OK] File log dapat ditulis.\n"
             << RESET;
        file.close();
    } else {
        cout << RED << "[GAGAL] File log tidak dapat ditulis.\n"
             << RESET;
    }

    cout << YELLOW;
    cout << "Mode: Pemeriksaan lokal.\n";
    cout << RESET;

    simpanLog("Pemeriksaan dasar dilakukan");
}

// ======================================
// INFORMASI SISTEM
// ======================================

string getInfoSistem() {
    struct utsname sistem;
    stringstream hasil;

    if (uname(&sistem) == 0) {
        hasil << "Sistem     : " << sistem.sysname << '\n';
        hasil << "Hostname   : " << sistem.nodename << '\n';
        hasil << "Release    : " << sistem.release << '\n';
        hasil << "Versi      : " << sistem.version << '\n';
        hasil << "Arsitektur : " << sistem.machine << '\n';
    } else {
        hasil << "Gagal membaca informasi sistem.\n";
    }

    hasil << "Waktu      : " << waktuSekarang() << '\n';

    return hasil.str();
}

void pemeriksaanSistem() {
    cout << "\n[ SYSTEM INFORMATION ]\n";

    cout << getInfoSistem();

    simpanLog("Pemeriksaan sistem dilakukan");
}

// ======================================
// EXPORT INFORMASI
// ======================================

void exportSistem() {
    ofstream file("system_info.txt");

    if (!file.is_open()) {
        cout << RED
             << "Gagal membuat file export!\n"
             << RESET;
        return;
    }

    file << "STARKILLER SYSTEM REPORT\n";
    file << "========================\n\n";
    file << getInfoSistem();

    file.close();

    if (file.good()) {
        cout << GREEN
             << "Berhasil disimpan: system_info.txt\n"
             << RESET;

        simpanLog("Informasi sistem diekspor");
    } else {
        cout << RED << "Gagal menyimpan laporan.\n"
             << RESET;
    }
}

// ======================================
// MELIHAT LOG
// ======================================

void lihatLog() {
    ifstream file(LOG_FILE);
    string baris;

    cout << "\n[ RIWAYAT AKTIVITAS ]\n";

    if (!file.is_open()) {
        cout << "Belum ada riwayat aktivitas.\n";
        return;
    }

    bool ada = false;

    while (getline(file, baris)) {
        cout << baris << '\n';
        ada = true;
    }

    if (!ada)
        cout << "Riwayat masih kosong.\n";

    file.close();
}

// ======================================
// HAPUS LOG
// ======================================

void hapusLog() {
    string jawaban;

    cout << YELLOW;
    cout << "\nHapus semua riwayat aktivitas? (y/n): ";
    cout << RESET;

    getline(cin, jawaban);

    if (jawaban == "y" || jawaban == "Y") {
        ofstream file(LOG_FILE, ios::trunc);

        if (!file.is_open()) {
            cout << RED << "Gagal menghapus log.\n"
                 << RESET;
            return;
        }

        file.close();

        cout << GREEN
             << "Riwayat berhasil dibersihkan.\n"
             << RESET;

        simpanLog("Riwayat aktivitas dibersihkan");
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
}

// ======================================
// TENTANG PROGRAM
// ======================================

void tentang() {
    cout << "\n[ TENTANG STARKILLER ]\n";

    cout << "STARKILLER SECURITY TOOL\n";
    cout << "Versi  : 2.0\n";
    cout << "Tujuan : Pembelajaran C++\n";
    cout << "Mode   : Keamanan defensif\n\n";

    cout << "Program ini dirancang untuk:\n";
    cout << "- Belajar pemrograman C++.\n";
    cout << "- Pemeriksaan informasi lokal.\n";
    cout << "- Pencatatan aktivitas.\n";
    cout << "- Pengelolaan laporan sistem.\n";

    simpanLog("Menu tentang dibuka");
}

// ======================================
// JEDA MENU
// ======================================

void jeda() {
    cout << "\nTekan Enter untuk kembali...";

    string kosong;
    getline(cin, kosong);
}

// ======================================
// INPUT MENU
// ======================================

bool bacaPilihan(int& pilihan) {
    string input;
    string sisa;

    getline(cin, input);

    stringstream ss(input);

    if (!(ss >> pilihan))
        return false;

    if (ss >> sisa)
        return false;

    return true;
}

// ======================================
// MENU UTAMA
// ======================================

int main() {
    string nama;
    int pilihan = -1;

    judul();

    cout << "Masukkan nama Anda: ";
    getline(cin, nama);

    if (nama.empty())
        nama = "Pengguna";

    cout << GREEN;
    cout << "\nSelamat datang, " << nama << "!\n";
    cout << "STARKILLER berhasil dijalankan.\n";
    cout << RESET;

    simpanLog("Program dimulai oleh " + nama);

    do {
        dashboard(nama);

        cout << BOLD << "\nMENU UTAMA\n" << RESET;

        cout << "1. Informasi Program\n";
        cout << "2. Pemeriksaan Dasar\n";
        cout << "3. Pemeriksaan Sistem\n";
        cout << "4. Export Informasi Sistem\n";
        cout << "5. Riwayat Aktivitas\n";
        cout << "6. Hapus Riwayat Log\n";
        cout << "7. Tentang Starkiller\n";
        cout << "0. Keluar\n";

        cout << "\nPilih menu: ";

        if (!bacaPilihan(pilihan)) {
            cout << RED
                 << "Input tidak valid! Masukkan angka menu.\n"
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
                exportSistem();
                jeda();
                break;

            case 5:
                lihatLog();
                jeda();
                break;

            case 6:
                hapusLog();
                jeda();
                break;

            case 7:
                tentang();
                jeda();
                break;

            case 0:
                cout << GREEN;
                cout << "\nSTARKILLER DITUTUP.\n";
                cout << "Terima kasih, " << nama << "!\n";
                cout << RESET;

                simpanLog("Program ditutup oleh " + nama);
                break;

            default:
                cout << RED
                     << "Menu tidak tersedia!\n"
                     << RESET;

                jeda();
        }

    } while (pilihan != 0);

    return 0;
}
