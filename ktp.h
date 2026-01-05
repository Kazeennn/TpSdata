#ifndef KTP_H
#define KTP_H

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstring>
#include <cstdlib>

using namespace std;

// ==================== STRUKTUR DATA KTP ====================
struct TanggalKTP {
    int hari, bulan, tahun;
};

struct DataKTP {
    long long nik;
    string nama;
    string tempat_lahir;
    TanggalKTP tgl_lahir;
    bool jenis_kelamin;        // true = laki-laki
    string gol_darah;
    string alamat;
    int rt, rw;
    string kel_desa;
    string kecamatan;
    int agama;
    bool status_perkawinan;    // true = sudah kawin
    string pekerjaan;
    bool kewarganegaraan;      // true = WNI
    int berlaku_hingga;
    string username;           // Link ke user system
};

struct KTPNode {
    DataKTP data;
    KTPNode* next;
    
    KTPNode(const DataKTP& ktpData) : data(ktpData), next(nullptr) {}
};

// ==================== CLASS KTP MANAGER ====================
class KTPManager {
private:
    KTPNode* head;
    int count;
    
    string getAgama(int agama) {
        switch (agama) {
            case 1: return "Islam";
            case 2: return "Kristen";
            case 3: return "Katolik";
            case 4: return "Hindu";
            case 5: return "Budha";
            case 6: return "Konghucu";
            default: return "Tidak Diketahui";
        }
    }
    
    string getBerlaku(int berlaku) {
        switch (berlaku) {
            case 1: return "Sementara";
            case 2: return "5 Tahun";
            case 3: return "Seumur Hidup";
            default: return "Tidak Diketahui";
        }
    }
    
    void tampilkanDataKTP(const DataKTP& data) {
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                             DATA KTP                                         |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "| NIK               : " << setw(58) << left << data.nik << "|\n";
        cout << "| Nama              : " << setw(58) << left << data.nama << "|\n";
        cout << "| Tempat/Tgl Lahir  : " << setw(58) << left 
            << (data.tempat_lahir + ", " + to_string(data.tgl_lahir.hari) + "-" +
                to_string(data.tgl_lahir.bulan) + "-" + to_string(data.tgl_lahir.tahun)) << "|\n";
        cout << "| Jenis Kelamin     : " << setw(58) << left 
            << (data.jenis_kelamin ? "LAKI-LAKI" : "PEREMPUAN") << "|\n";
        cout << "| Gol. Darah        : " << setw(58) << left << data.gol_darah << "|\n";
        cout << "| Alamat            : " << setw(58) << left << data.alamat << "|\n";
        cout << "| RT/RW             : " << setw(58) << left 
            << (to_string(data.rt) + "/" + to_string(data.rw)) << "|\n";
        cout << "| Kel/Desa          : " << setw(58) << left << data.kel_desa << "|\n";
        cout << "| Kecamatan         : " << setw(58) << left << data.kecamatan << "|\n";
        cout << "| Agama             : " << setw(58) << left << getAgama(data.agama) << "|\n";
        cout << "| Status Perkawinan : " << setw(58) << left 
            << (data.status_perkawinan ? "MENIKAH" : "BELUM MENIKAH") << "|\n";
        cout << "| Pekerjaan         : " << setw(58) << left << data.pekerjaan << "|\n";
        cout << "| Kewarganegaraan   : " << setw(58) << left 
            << (data.kewarganegaraan ? "WNI" : "WNA") << "|\n";
        cout << "| Berlaku Hingga    : " << setw(58) << left << getBerlaku(data.berlaku_hingga) << "|\n";
        cout << "+----------------------------------------------------------------------------+\n";
    }
    
    void saveToFile() {
        ofstream file("data_ktp.txt");
        if (!file.is_open()) {
            cout << "Gagal membuka file data_ktp.txt untuk penyimpanan!\n";
            return;
        }
        
        KTPNode* temp = head;
        while (temp != nullptr) {
            file << temp->data.username << "|"
                << temp->data.nik << "|"
                << temp->data.nama << "|"
                << temp->data.tempat_lahir << "|"
                << temp->data.tgl_lahir.hari << "|" 
                << temp->data.tgl_lahir.bulan << "|" 
                << temp->data.tgl_lahir.tahun << "|"
                << (temp->data.jenis_kelamin ? "1" : "0") << "|"
                << temp->data.gol_darah << "|"
                << temp->data.alamat << "|"
                << temp->data.rt << "|"
                << temp->data.rw << "|"
                << temp->data.kel_desa << "|"
                << temp->data.kecamatan << "|"
                << temp->data.agama << "|"
                << (temp->data.status_perkawinan ? "1" : "0") << "|"
                << temp->data.pekerjaan << "|"
                << (temp->data.kewarganegaraan ? "1" : "0") << "|"
                << temp->data.berlaku_hingga << endl;
            temp = temp->next;
        }
        file.close();
    }
    
    void loadFromFile() {
        ifstream file("data_ktp.txt");
        if (!file.is_open()) {
            return;
        }
        
        string line;
        while (getline(file, line)) {
            DataKTP data;
            int tokenIndex = 0;
            char* token;
            char* lineCStr = new char[line.length() + 1];
            strcpy(lineCStr, line.c_str());
            
            token = strtok(lineCStr, "|");
            while (token != nullptr && tokenIndex < 19) {
                switch (tokenIndex) {
                    case 0: data.username = token; break;
                    case 1: data.nik = stoll(token); break;
                    case 2: data.nama = token; break;
                    case 3: data.tempat_lahir = token; break;
                    case 4: data.tgl_lahir.hari = stoi(token); break;
                    case 5: data.tgl_lahir.bulan = stoi(token); break;
                    case 6: data.tgl_lahir.tahun = stoi(token); break;
                    case 7: data.jenis_kelamin = (string(token) == "1"); break;
                    case 8: data.gol_darah = token; break;
                    case 9: data.alamat = token; break;
                    case 10: data.rt = stoi(token); break;
                    case 11: data.rw = stoi(token); break;
                    case 12: data.kel_desa = token; break;
                    case 13: data.kecamatan = token; break;
                    case 14: data.agama = stoi(token); break;
                    case 15: data.status_perkawinan = (string(token) == "1"); break;
                    case 16: data.pekerjaan = token; break;
                    case 17: data.kewarganegaraan = (string(token) == "1"); break;
                    case 18: data.berlaku_hingga = stoi(token); break;
                }
                tokenIndex++;
                token = strtok(nullptr, "|");
            }
            
            delete[] lineCStr;
            
            if (tokenIndex >= 18) {
                tambahKTPInternal(data);
            }
        }
        file.close();
    }
    
    void tambahKTPInternal(const DataKTP& ktpData) {
        KTPNode* newNode = new KTPNode(ktpData);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            KTPNode* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        count++;
    }
    
    void splitString(const string& str, const string& delimiter, string tokens[], int& tokenCount) {
        tokenCount = 0;
        size_t start = 0;
        size_t end = str.find(delimiter);
        
        while (end != string::npos && tokenCount < 20) {
            tokens[tokenCount++] = str.substr(start, end - start);
            start = end + delimiter.length();
            end = str.find(delimiter, start);
        }
        
        if (start < str.length() && tokenCount < 20) {
            tokens[tokenCount++] = str.substr(start);
        }
    }

public:
    // Constructor
    KTPManager() : head(nullptr), count(0) {
        loadFromFile();
    }
    
    // Destructor
    ~KTPManager() {
        saveToFile();
        KTPNode* current = head;
        while (current != nullptr) {
            KTPNode* next = current->next;
            delete current;
            current = next;
        }
    }
    
    // ====== PUBLIC METHODS ======
    // Tambah KTP baru
    void tambahKTP(const DataKTP& ktpData) {
        tambahKTPInternal(ktpData);
        saveToFile();
    }
    
    // Cari KTP berdasarkan username
    DataKTP* cariKTPByUsername(const string& username) {
        KTPNode* temp = head;
        while (temp != nullptr) {
            if (temp->data.username == username) {
                return &temp->data;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    
    // Cari KTP berdasarkan NIK
    DataKTP* cariKTPByNIK(long long nik) {
        KTPNode* temp = head;
        while (temp != nullptr) {
            if (temp->data.nik == nik) {
                return &temp->data;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    
    // Tampilkan KTP berdasarkan username
    void tampilkanKTP(const string& username) {
        DataKTP* ktp = cariKTPByUsername(username);
        if (ktp != nullptr) {
            tampilkanDataKTP(*ktp);
        } else {
            cout << "\nData KTP tidak ditemukan untuk user: " << username << endl;
        }
    }
    
    // Input KTP untuk user baru
    void inputKTP(const string& username) {
        DataKTP dataBaru;
        dataBaru.username = username;
        
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                         INPUT DATA KTP                                       |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        
        cout << "Masukkan NIK: ";
        cin >> dataBaru.nik;
        cin.ignore();
        
        cout << "Masukkan Nama: ";
        getline(cin, dataBaru.nama);
        
        cout << "Masukkan Tempat Lahir: ";
        getline(cin, dataBaru.tempat_lahir);
        
        cout << "Masukkan Tanggal Lahir (hari bulan tahun): ";
        cin >> dataBaru.tgl_lahir.hari >> dataBaru.tgl_lahir.bulan >> dataBaru.tgl_lahir.tahun;
        cin.ignore();
        
        cout << "Pilih Jenis Kelamin (1 = Laki-laki, 2 = Perempuan): ";
        int jk; cin >> jk;
        dataBaru.jenis_kelamin = (jk == 1);
        cin.ignore();
        
        cout << "Masukkan Golongan Darah (A/B/AB/O): ";
        getline(cin, dataBaru.gol_darah);
        
        cout << "Masukkan Alamat: ";
        getline(cin, dataBaru.alamat);
        
        cout << "Masukkan RT: "; cin >> dataBaru.rt;
        cout << "Masukkan RW: "; cin >> dataBaru.rw;
        cin.ignore();
        
        cout << "Masukkan Kelurahan/Desa: ";
        getline(cin, dataBaru.kel_desa);
        
        cout << "Masukkan Kecamatan: ";
        getline(cin, dataBaru.kecamatan);
        
        cout << "Pilih Agama:\n";
        cout << "1. Islam\n2. Kristen\n3. Katolik\n4. Hindu\n5. Budha\n6. Konghucu\n";
        cout << "Pilihan Anda: ";
        cin >> dataBaru.agama;
        cin.ignore();
        
        cout << "Masukkan Status Perkawinan (1. Sudah Kawin, 2. Belum Kawin): ";
        int st; cin >> st;
        dataBaru.status_perkawinan = (st == 1);
        cin.ignore();
        
        cout << "Masukkan Pekerjaan: ";
        getline(cin, dataBaru.pekerjaan);
        
        cout << "Masukkan Kewarganegaraan (1. WNI, 2. WNA): ";
        int kw; cin >> kw;
        dataBaru.kewarganegaraan = (kw == 1);
        cin.ignore();
        
        cout << "Masukkan Berlaku Hingga: \n";
        cout << "1. Sementara\n2. 5 Tahun\n3. Selamanya\n";
        cout << "Pilihan Anda: ";
        cin >> dataBaru.berlaku_hingga;
        cin.ignore();
        
        tambahKTP(dataBaru);
        
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                     DATA KTP BERHASIL DISIMPAN                               |\n";
        cout << "+------------------------------------------------------------------------------+\n";
    }
    
    // Tampilkan semua data KTP
    void tampilkanSemuaKTP() {
        if (head == nullptr) {
            cout << "\nBelum ada data KTP!\n";
            return;
        }
        
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                         DATA KTP SEMUA USER                               |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        
        KTPNode* temp = head;
        int nomor = 1;
        while (temp != nullptr) {
            cout << "[" << nomor++ << "] " << temp->data.nik << " - " 
                << temp->data.nama << " (" << temp->data.username << ")\n";
            temp = temp->next;
        }
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "Total: " << count << " data KTP\n";
    }
    
    // Hapus KTP berdasarkan username
    bool hapusKTPByUsername(const string& username) {
        KTPNode* current = head;
        KTPNode* prev = nullptr;
        
        while (current != nullptr) {
            if (current->data.username == username) {
                if (prev == nullptr) {
                    // Hapus node pertama
                    head = current->next;
                } else {
                    prev->next = current->next;
                }
                
                delete current;
                count--;
                saveToFile();
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }
    
    // Update KTP
    bool updateKTP(const string& username, const DataKTP& newData) {
        DataKTP* ktp = cariKTPByUsername(username);
        if (ktp != nullptr) {
            *ktp = newData;
            saveToFile();
            return true;
        }
        return false;
    }
    
    // Get jumlah data KTP
    int getCount() { return count; }
    
    // Cek apakah username sudah punya KTP
    bool sudahPunyaKTP(const string& username) {
        return cariKTPByUsername(username) != nullptr;
    }
};

#endif
