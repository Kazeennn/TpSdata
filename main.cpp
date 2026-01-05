#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

// ==================== FORWARD DECLARATION ====================
class KTPManager;
class NotifikasiManager;
class ReturStack;
class PaketQueue;
class HuffmanCoding;

#include "admin.h"      
#include "ktp.h"        
#include "kurir.h"      
#include "customer.h"   

// ==================== GLOBAL VARIABLES DEFINITION ====================
// Definisikan semua global instances di sini
KTPManager ktpManager;
NotifikasiManager notifikasiManager;
ReturStack returStack;
PaketQueue paketQueue;
HuffmanCoding huffmanCoder;

// ==================== FUNGSI BANTUAN ====================
// Fungsi untuk cek apakah user sudah punya akun
bool sudahPunyaAkun() {
    char pilihan;
    cout << "Apakah sudah memiliki akun? (y/n): ";
    cin >> pilihan;
    return (pilihan == 'y' || pilihan == 'Y');
}

// Fungsi untuk membuat admin default 
void buatAdminDefault() {
    ifstream file("users.txt");
    string line;
    bool adminExists = false;

    while (getline(file, line)) {
        if (line.find("admin|") == 0) {
            adminExists = true;
            break;
        }
    }
    file.close();

    if (!adminExists) {
        ofstream outfile("users.txt", ios::app);
        outfile << "admin|admin123|admin|Administrator|"
                << "admin@jetexpress.co.id|08123456789|"
                << "Jl. Admin No.1, Jakarta|-" << endl;
        outfile.close();
    }
}

// ==================== FUNGSI REGISTRASI USER ====================
bool registrasiUser(string role) {
    string username, password, namaLengkap, email, telepon, alamat;
    
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                        REGISTRASI AKUN " << setw(10) << left << role << "                            |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    cout << "Username          : ";
    cin >> username;
    cout << "Password          : ";
    cin >> password;
    cin.ignore();
    cout << "Nama Lengkap      : ";
    getline(cin, namaLengkap);
    cout << "Email             : ";
    getline(cin, email);
    cout << "Nomor Telepon     : ";
    getline(cin, telepon);
    cout << "Alamat            : "; 
    getline(cin, alamat);

    // Cek apakah username sudah ada
    ifstream file("users.txt");
    string line;
    while (getline(file, line)) {
        size_t pos = line.find("|");
        if (pos != string::npos && line.substr(0, pos) == username) {
            cout << "\nUsername sudah digunakan! Silakan gunakan username lain.\n";
            file.close();
            return false;
        }
    }
    file.close();

    // Simpan ke file 
    ofstream outfile("users.txt", ios::app);
    if (outfile.is_open()) {
        outfile << username << "|" << password << "|" << role << "|"
                << namaLengkap << "|" << email << "|" << telepon << "|"
                << alamat << "|" << "-" << endl;
        outfile.close();
        
        // Buat objek User untuk KTP
        User newUser(username, password, role, namaLengkap, email, telepon, alamat);
        
        // Minta input KTP setelah registrasi
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                   INPUT DATA KTP WAJIB                                        |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "Untuk keamanan dan verifikasi, mohon lengkapi data KTP Anda.\n";
        
        // Panggil fungsi inputKTP dari ktpManager
        ktpManager.inputKTP(newUser.getUsername());
        
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                     REGISTRASI BERHASIL!                                     |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Username    : " << setw(62) << left << username << " |\n";
        cout << "| Role        : " << setw(62) << left << role << " |\n";
        cout << "| Status KTP  : " << setw(62) << left << "TERDAFTAR" << " |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        
        // Kirim notifikasi
        notifikasiManager.tambahNotifikasi(
            "Selamat datang di JET Express! Akun Anda berhasil dibuat.",
            "success", username);
        
        return true;
    } else {
        cout << "Error: Tidak bisa menyimpan akun!\n";
        return false;
    }
}

// ==================== FUNGSI LOGIN USER ====================
bool loginUser(string role, User &user) {
    string userInput, passInput;
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                           LOGIN " << setw(10) << left << role << "                                   |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    cout << "Username: ";
    cin >> userInput;
    cout << "Password: ";
    cin >> passInput;

    ifstream file("users.txt");
    string line;
    bool found = false;

    while (getline(file, line)) {
        string fields[8];
        int fieldCount = 0;
        size_t start = 0, end = 0;

        while (fieldCount < 8 && (end = line.find("|", start)) != string::npos) {
            fields[fieldCount] = line.substr(start, end - start);
            start = end + 1;
            fieldCount++;
        }
        
        if (fieldCount < 8 && start < line.length()) {
            fields[fieldCount] = line.substr(start);
            fieldCount++;
        }

        if (fieldCount >= 3) {
            string fileUser = fields[0];
            string filePass = fields[1];
            string fileRole = fields[2];

            if (fileUser == userInput && filePass == passInput && fileRole == role) {
                // Set data ke objek User
                user = User(fileUser, filePass, fileRole,
                        (fieldCount > 3) ? fields[3] : "-",
                        (fieldCount > 4) ? fields[4] : "-",
                        (fieldCount > 5) ? fields[5] : "-",
                        (fieldCount > 6) ? fields[6] : "-");
                
                found = true;
                break;
            }
        }
    }
    file.close();

    if (found) {
        // Cek apakah user sudah memiliki data KTP
        DataKTP* ktpData = ktpManager.cariKTPByUsername(userInput);
        if (ktpData == nullptr && role != "admin") {
            cout << "\n+------------------------------------------------------------------------------+\n";
            cout << "|                    VERIFIKASI KTP DIBUTUHKAN                                 |\n";
            cout << "+------------------------------------------------------------------------------+\n";
            cout << "Data KTP Anda belum terdaftar. Mohon lengkapi data KTP terlebih dahulu.\n";
            
            ktpManager.inputKTP(user.getUsername());
        }
        
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                        LOGIN BERHASIL!                                       |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Selamat datang, " << setw(59) << left << user.getNamaLengkap() << " |\n";
        cout << "| Role: " << setw(69) << left << user.getRole() << " |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        
        // Tambah notifikasi login berhasil
        notifikasiManager.tambahNotifikasi(
            "Login berhasil ke sistem JET Express",
            "info", userInput);
            
        return true;
    } else {
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                    USERNAME ATAU PASSWORD SALAH!                             |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        return false;
    }
}

// ==================== FUNGSI UTAMA ====================
int main() {
    // Inisialisasi random seed
    srand(time(0));
    
    // Variabel untuk data
    User user;
    KendaraanNode* headKendaraan = nullptr;
    int jumlahKendaraan = 0;
    PackageNode* headPaket = nullptr;
    int jumlahPaket = 0;
    CabangNode* headCabang = nullptr;
    int jumlahCabang = 0;
    ReviewNode* headReview = nullptr;
    int jumlahReview = 0;
    
    int pilihRole;
    bool loginSukses = false;

    // Tampilan awal program
    cout << "\n";
    cout << "+==============================================================================+\n";
	cout << "|                                                                              |\n";
    cout << "|                   SISTEM MANAJEMEN PENGIRIMAN PAKET                          |\n";
    cout << "|                        JET EXPRESS DELIVERY                                  |\n";
    cout << "|                                                                              |\n";
    cout << "|              \"Cepat, Aman, Terpercaya - Sampai Tujuan\"                       |\n";
    cout << "|                                                                              |\n";
    cout << "+==============================================================================+\n";
    
    buatAdminDefault();

    do {
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                             PILIH ROLE LOGIN                                 |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| 1. Administrator     - Kelola seluruh sistem                                 |\n";
        cout << "| 2. Kurir             - Kelola pengiriman paket                               |\n";
        cout << "| 3. Customer          - Lacak paket & beri review                             |\n";
        cout << "| 4. Keluar dari Sistem                                                        |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "Pilih role (1-4): ";
        cin >> pilihRole;

        string role;
        switch (pilihRole) {
            case 1: 
                role = "admin"; 
                break;
            case 2: 
                role = "kurir"; 
                break;
            case 3: 
                role = "customer"; 
                break;
            case 4: 
                // Hapus semua linked list sebelum keluar
                hapusSemuaKendaraan(headKendaraan, jumlahKendaraan);
                hapusSemuaPaket(headPaket, jumlahPaket);
                hapusSemuaCabang(headCabang, jumlahCabang);
                
                cout << "\n+==============================================================================+\n";
                cout << "|                                                                              |\n";
                cout << "|                  TERIMA KASIH TELAH MENGGUNAKAN SISTEM INI                   |\n";
                cout << "|                         JET EXPRESS DELIVERY                                 |\n";
                cout << "|                                                                              |\n";
                cout << "|              \"Cepat, Aman, Terpercaya - Sampai Tujuan\"                       |\n";
                cout << "|                                                                              |\n";
                cout << "+==============================================================================+\n\n";
                return 0;
            default: 
                cout << "\n Pilihan tidak valid! Silakan pilih 1-4.\n";
                continue;
        }

        // PROSES LOGIN/REGISTRASI
        if (role == "admin") {
            // Admin langsung login (karena sudah ada default)
            loginSukses = loginUser(role, user);
        } else {
            // Kurir dan Customer: tanya dulu apakah sudah punya akun
            if (sudahPunyaAkun()) {
                loginSukses = loginUser(role, user);
            } else {
                // Jika belum punya akun, lakukan registrasi
                if (registrasiUser(role)) {
                    // Setelah registrasi berhasil, langsung login
                    loginSukses = loginUser(role, user);
                }
            }
        }

        // JIKA LOGIN SUKSES
        if (loginSukses) {
            // Arahkan ke menu sesuai role
            if (role == "admin") {
                menuAdmin(headPaket, jumlahPaket, user, headKendaraan, jumlahKendaraan,
                        headCabang, jumlahCabang, headReview, jumlahReview);
            } else if (role == "kurir") {
                menuKurir(headPaket, user, headReview, jumlahReview);
            } else if (role == "customer") {
                menuCustomer(headPaket, user, headReview, jumlahReview);
            }
        } else {
            cout << "\n Gagal login! Silakan coba lagi.\n";
        }

    } while (true);

    return 0;
}
