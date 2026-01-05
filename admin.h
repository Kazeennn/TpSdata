#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <stack>
#include <queue>
#include <map>
#include <vector>
#include <bitset>
#include <algorithm>
#include <sstream>

using namespace std;

// =====================================================================
// SISTEM MANAJEMEN PENGIRIMAN PAKET - EXPRESS DELIVERY SYSTEM
// =====================================================================
// STRUKTUR DATA:
// 1. Single Linked List - Manajemen data utama
// 2. Stack - Untuk membatalkan retur
// 3. Queue - Antrian paket
// 4. Huffman Coding - Kompresi data user
// =====================================================================

// ==================== FORWARD DECLARATION ====================
struct PackageNode;
struct KendaraanNode;
struct CabangNode;
struct ReviewNode;

// ==================== CLASS USER =====================
class User {
private:
    string username;
    string password;
    string role;
    string namaLengkap;
    string email;
    string telepon;
    string alamat;

public:
    User() {}
    User(string u, string p, string r, string n, string e, string t, string a)
        : username(u), password(p), role(r), namaLengkap(n), email(e), telepon(t), alamat(a) {}

    string getUsername() { return username; }
    string getNamaLengkap() { return namaLengkap; }
    string getRole() { return role; }

    void tampilProfil() {
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                                PROFIL SAYA                                   |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Username      : " << setw(60) << left << username << " |\n";
        cout << "| Nama Lengkap  : " << setw(60) << left << namaLengkap << " |\n";
        cout << "| Role          : " << setw(60) << left << role << " |\n";
        cout << "| Email         : " << setw(60) << left << email << " |\n";
        cout << "| Telepon       : " << setw(60) << left << telepon << " |\n";
        cout << "| Alamat        : " << setw(60) << left << alamat << " |\n";
        cout << "+------------------------------------------------------------------------------+\n";
    }
};

// Include ktp.h untuk struktur KTP
#include "ktp.h"

// ==================== GLOBAL DECLARATIONS ====================
// Forward declaration untuk class yang akan didefinisikan di main.cpp
class NotifikasiManager;
class ReturStack;
class PaketQueue;
class HuffmanCoding;

// Deklarasi extern untuk global instances
extern class NotifikasiManager notifikasiManager;
extern class KTPManager ktpManager;
extern class ReturStack returStack;
extern class PaketQueue paketQueue;
extern class HuffmanCoding huffmanCoder;

// ==================== STRUKTUR DATA TAMBAHAN ====================

// Stack untuk membatalkan retur
class ReturStack {
public:
    struct ReturNode {
        string idPaket;
        string penerima;
        string pengirim;
        string alasan;
        string tindakan;
        string tanggal;
        ReturNode* next;
    };
    
private:
    ReturNode* top;
    int count;
    
public:
    ReturStack() : top(nullptr), count(0) {}
    
    ~ReturStack() {
        while (!isEmpty()) {
            pop();
        }
    }
    
    void push(string id, string penerima, string pengirim, string alasan, string tindakan) {
        ReturNode* newNode = new ReturNode;
        newNode->idPaket = id;
        newNode->penerima = penerima;
        newNode->pengirim = pengirim;
        newNode->alasan = alasan;
        newNode->tindakan = tindakan;
        
        time_t now = time(0);
        tm *ltm = localtime(&now);
        newNode->tanggal = to_string(ltm->tm_mday) + "-" +
                          to_string(1 + ltm->tm_mon) + "-" +
                          to_string(1900 + ltm->tm_year);
        
        newNode->next = top;
        top = newNode;
        count++;
    }
    
    bool pop() {
        if (isEmpty()) return false;
        
        ReturNode* temp = top;
        top = top->next;
        delete temp;
        count--;
        return true;
    }
    
    ReturNode* peek() {
        return top;
    }
    
    bool isEmpty() {
        return top == nullptr;
    }
    
    int size() {
        return count;
    }
    
    void display() {
        if (isEmpty()) {
            cout << "\nStack retur kosong\n";
            return;
        }
        
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                           STACK RETUR TERBARU                              |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        
        ReturNode* current = top;
        int nomor = 1;
        while (current != nullptr && nomor <= 5) {
            cout << "| " << nomor++ << ". ID: " << setw(10) << current->idPaket
                 << " | Penerima: " << setw(15) << current->penerima
                 << " | Tgl: " << setw(10) << current->tanggal << " |\n";
            current = current->next;
        }
        cout << "+----------------------------------------------------------------------------+\n";
    }
};

// Queue untuk antrian paket
class PaketQueue {
public:
    struct QueueNode {
        string idPaket;
        string penerima;
        string kotaTujuan;
        string status;
        QueueNode* next;
        
        QueueNode(string id, string penerima, string kota, string status)
            : idPaket(id), penerima(penerima), kotaTujuan(kota), status(status), next(nullptr) {}
    };
    
private:
    QueueNode* front;
    QueueNode* rear;
    int count;
    
public:
    PaketQueue() : front(nullptr), rear(nullptr), count(0) {}
    
    ~PaketQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
    
    void enqueue(string id, string penerima, string kota, string status = "Menunggu") {
        QueueNode* newNode = new QueueNode(id, penerima, kota, status);
        
        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }
    
    bool dequeue() {
        if (isEmpty()) return false;
        
        QueueNode* temp = front;
        front = front->next;
        
        if (front == nullptr) {
            rear = nullptr;
        }
        
        delete temp;
        count--;
        return true;
    }
    
    QueueNode* getFront() {
        return front;
    }
    
    bool isEmpty() {
        return front == nullptr;
    }
    
    int size() {
        return count;
    }
    
    void displayQueue() {
        if (isEmpty()) {
            cout << "\nAntrian paket kosong\n";
            return;
        }
        
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                          ANTRIAN PAKET (" << setw(2) << count << " PAKET)                              |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        
        QueueNode* current = front;
        int pos = 1;
        while (current != nullptr) {
            cout << "| " << setw(2) << pos++ << ". " 
                 << setw(10) << current->idPaket
                 << " | " << setw(20) << current->penerima
                 << " | " << setw(15) << current->kotaTujuan
                 << " | " << setw(10) << current->status << " |\n";
            current = current->next;
        }
        cout << "+----------------------------------------------------------------------------+\n";
    }
    
    QueueNode* findPackage(string id) {
        QueueNode* current = front;
        while (current != nullptr) {
            if (current->idPaket == id) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool removeById(const string& id) {
        QueueNode* current = front;
        QueueNode* prev = nullptr;

        while (current != nullptr) {
            if (current->idPaket == id) {
                if (prev == nullptr) {
                    front = current->next;
                } else {
                    prev->next = current->next;
                }

                if (current == rear) {
                    rear = prev;
                }

                delete current;
                count--;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }
};

// Huffman Coding untuk kompresi data user
class HuffmanNode {
public:
    char data;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;
    
    HuffmanNode(char data, int freq) {
        this->data = data;
        this->freq = freq;
        left = right = nullptr;
    }
    
    ~HuffmanNode() {
        delete left;
        delete right;
    }
};

struct Compare {
    bool operator()(HuffmanNode* left, HuffmanNode* right) {
        return left->freq > right->freq;
    }
};

class HuffmanCoding {
private:
    map<char, string> huffmanCodes;
    map<char, int> freqMap;
    
    void generateCodes(HuffmanNode* root, string str) {
        if (!root) return;
        
        if (root->data != '$') {
            huffmanCodes[root->data] = str;
        }
        
        generateCodes(root->left, str + "0");
        generateCodes(root->right, str + "1");
    }
    
public:
    string compress(string text) {
        // Reset maps
        huffmanCodes.clear();
        freqMap.clear();
        
        // Hitung frekuensi karakter
        for (unsigned int i = 0; i < text.length(); i++) {
            freqMap[text[i]]++;
        }
        
        // Buat priority queue
        priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare> pq;
        
        for (map<char, int>::iterator it = freqMap.begin(); it != freqMap.end(); it++) {
            pq.push(new HuffmanNode(it->first, it->second));
        }
        
        // Bangun Huffman Tree
        while (pq.size() != 1) {
            HuffmanNode* left = pq.top(); pq.pop();
            HuffmanNode* right = pq.top(); pq.pop();
            
            HuffmanNode* newNode = new HuffmanNode('$', left->freq + right->freq);
            newNode->left = left;
            newNode->right = right;
            pq.push(newNode);
        }
        
        HuffmanNode* root = pq.top();
        
        // Generate codes
        generateCodes(root, "");
        
        // Encode text
        string encoded = "";
        for (unsigned int i = 0; i < text.length(); i++) {
            encoded += huffmanCodes[text[i]];
        }
        
        // Hapus tree
        delete root;
        
        return encoded;
    }
    
    double getCompressionRatio(string original, string compressed) {
        if (original.empty()) return 0.0;
        
        double originalBits = original.length() * 8.0;
        double compressedBits = compressed.length();
        return (compressedBits / originalBits) * 100.0;
    }
    
    void displayCodes() {
        cout << "\nHuffman Codes:\n";
        for (map<char, string>::iterator it = huffmanCodes.begin(); it != huffmanCodes.end(); it++) {
            cout << "  '" << it->first << "': " << it->second << endl;
        }
    }
};

// ==================== NODE UNTUK STATUS PENGIRIMAN ====================
struct StatusNode {
    string status;
    string waktu;
    StatusNode* next;
    
    StatusNode(const string& s, const string& t) : status(s), waktu(t), next(nullptr) {}
};

// ==================== NODE UNTUK NOTIFIKASI ====================
struct NotifikasiNode {
    string pesan;
    string waktu;
    string tipeNotifikasi;
    string username;
    bool dibaca;
    NotifikasiNode* next;
    
    NotifikasiNode(const string& p, const string& w, const string& t, const string& u) 
        : pesan(p), waktu(w), tipeNotifikasi(t), username(u), dibaca(false), next(nullptr) {}
};

// ==================== CLASS NOTIFIKASI MANAGER ====================
class NotifikasiManager {
private:
    NotifikasiNode* head;
    int count;
    
public:
    NotifikasiManager() : head(nullptr), count(0) {}
    
    ~NotifikasiManager() {
        NotifikasiNode* current = head;
        while (current != nullptr) {
            NotifikasiNode* next = current->next;
            delete current;
            current = next;
        }
    }
    
    void tambahNotifikasi(const string& pesan, const string& tipe, const string& username) {
        time_t now = time(0);
        string waktu = ctime(&now);
        if (waktu.length() > 0) {
            waktu = waktu.substr(0, waktu.length() - 1);
        }
        
        NotifikasiNode* newNode = new NotifikasiNode(pesan, waktu, tipe, username);
        newNode->next = head;
        head = newNode;
        count++;
        
        ofstream file("notifikasi.txt", ios::app);
        if (file.is_open()) {
            file << username << "|" << pesan << "|" << tipe << "|" << waktu << "|0" << endl;
            file.close();
        }
    }
    
    void tampilkanNotifikasi(const string& username) {
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                            NOTIFIKASI ANDA                                   |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        
        NotifikasiNode* current = head;
        int nomor = 1;
        bool ada = false;
        
        while (current != nullptr) {
            if (current->username == username || current->username == "all") {
                string status = current->dibaca ? "[Dibaca]" : "[Baru]";
                cout << "| " << setw(3) << nomor++ << ". " << setw(8) << status << " ";
                cout << setw(60) << left << 
                    (current->pesan.length() > 55 ? current->pesan.substr(0, 52) + "..." : current->pesan);
                cout << " |\n";
                cout << "|      " << setw(70) << left << current->waktu << " |\n";
                cout << "+------------------------------------------------------------------------------+\n";
                ada = true;
            }
            current = current->next;
        }
        
        if (!ada) {
            cout << "|                      Tidak ada notifikasi baru!                              |\n";
            cout << "+------------------------------------------------------------------------------+\n";
        }
    }
    
    int hitungBelumDibaca(const string& username) {
        int belumDibaca = 0;
        NotifikasiNode* current = head;
        while (current != nullptr) {
            if ((current->username == username || current->username == "all") && !current->dibaca) {
                belumDibaca++;
            }
            current = current->next;
        }
        return belumDibaca;
    }
    
    void tandaiSudahDibaca(const string& username) {
        NotifikasiNode* current = head;
        while (current != nullptr) {
            if (current->username == username || current->username == "all") {
                current->dibaca = true;
            }
            current = current->next;
        }
    }
};

// ==================== CLASS CABANG/GUDANG ====================
class Cabang {
private:
    string kodeCabang;
    string namaCabang;
    string alamat;
    string kota;
    string telepon;
    string email;
    string jamOperasional;
    string status;
    int kapasitasGudang;
    int terisi;

public:
    Cabang() : kapasitasGudang(0), terisi(0), status("Aktif") {}
    
    Cabang(string kode, string nama, string almt, string kt, 
           string tlp, string eml, string jam, int kapasitas)
        : kodeCabang(kode), namaCabang(nama), alamat(almt), kota(kt),
          telepon(tlp), email(eml), jamOperasional(jam), 
          kapasitasGudang(kapasitas), terisi(0), status("Aktif") {}
    
    void inputData() {
        cout << "\n=== INPUT DATA CABANG/GUDANG BARU ===\n";
        cout << "Kode Cabang         : ";
        cin >> kodeCabang;
        cin.ignore();
        cout << "Nama Cabang         : ";
        getline(cin, namaCabang);
        cout << "Alamat              : ";
        getline(cin, alamat);
        cout << "Kota                : ";
        getline(cin, kota);
        cout << "Telepon             : ";
        getline(cin, telepon);
        cout << "Email               : ";
        getline(cin, email);
        cout << "Jam Operasional     : ";
        getline(cin, jamOperasional);
        cout << "Kapasitas Gudang    : ";
        cin >> kapasitasGudang;
        
        status = "Aktif";
        terisi = 0;
        
        cout << "\nData cabang berhasil ditambahkan!\n";
    }
    
    void tampilData() {
        cout << "+- CABANG/GUDANG -----------------------------------------------+\n";
        cout << "| Kode Cabang   : " << setw(40) << left << kodeCabang       << "|\n";
        cout << "| Nama Cabang   : " << setw(40) << left << namaCabang       << "|\n";
        cout << "| Alamat        : " << setw(40) << left << alamat           << "|\n";
        cout << "| Kota          : " << setw(40) << left << kota             << "|\n";
        cout << "| Telepon       : " << setw(40) << left << telepon          << "|\n";
        cout << "| Email         : " << setw(40) << left << email            << "|\n";
        cout << "| Jam Operasi   : " << setw(40) << left << jamOperasional   << "|\n";
        cout << "| Kapasitas     : " << setw(40) << left 
             << (to_string(kapasitasGudang) + " paket")                       << "|\n";
        cout << "| Terisi        : " << setw(40) << left 
             << (to_string(terisi) + " paket (" + to_string(terisi * 100 / max(kapasitasGudang, 1)) + "%)")  << "|\n";
        cout << "| Status        : " << setw(40) << left << status           << "|\n";
        cout << "+---------------------------------------------------------------+\n";
    }
    
    void tampilDataSingkat() {
        cout << "Kode: " << setw(8) << kodeCabang
             << " | Nama: " << setw(20) << namaCabang
             << " | Kota: " << setw(15) << kota
             << " | Status: " << setw(10) << status << endl;
    }
    
    void tambahPaket() { if (terisi < kapasitasGudang) terisi++; }
    void kurangiPaket() { if (terisi > 0) terisi--; }
    
    string getKodeCabang()   { return kodeCabang; }
    string getNamaCabang()   { return namaCabang; }
    string getKota()         { return kota; }
    string getStatus()       { return status; }
    int    getKapasitas()    { return kapasitasGudang; }
    int    getTerisi()       { return terisi; }
    
    void setStatus(const string& s) { status = s; }
};

// ==================== NODE UNTUK CABANG ====================
struct CabangNode {
    Cabang data;
    CabangNode* next;
    
    CabangNode(const Cabang& cabang) : data(cabang), next(nullptr) {}
};

// ==================== CLASS REVIEW/RATING ====================
class Review {
private:
    string idPaket;
    string username;
    int rating;
    string komentar;
    string waktu;

public:
    Review() : rating(0) {}
    
    Review(string id, string user, int rate, string komen, string wkt)
        : idPaket(id), username(user), rating(rate), komentar(komen), waktu(wkt) {}
    
    void inputData(const string& id, const string& user) {
        idPaket = id;
        username = user;
        
        cout << "\n=== BERIKAN RATING & REVIEW ===\n";
        cout << "Rating (1-5 bintang): ";
        cin >> rating;
        if (rating < 1) rating = 1;
        if (rating > 5) rating = 5;
        
        cin.ignore();
        cout << "Komentar: ";
        getline(cin, komentar);
        
        time_t now = time(0);
        waktu = ctime(&now);
        if (waktu.length() > 0) {
            waktu = waktu.substr(0, waktu.length() - 1);
        }
        
        ofstream file("reviews.txt", ios::app);
        if (file.is_open()) {
            file << idPaket << "|" << username << "|" << rating << "|" 
                 << komentar << "|" << waktu << endl;
            file.close();
        }
        
        cout << "\nTerima kasih atas review Anda!\n";
    }
    
    void tampilData() {
        cout << "+- REVIEW ------------------------------------------------------+\n";
        cout << "| ID Paket      : " << setw(40) << left << idPaket    << "|\n";
        cout << "| Customer      : " << setw(40) << left << username   << "|\n";
        cout << "| Rating        : ";
        for (int i = 0; i < rating; i++) cout << "*";
        for (int i = rating; i < 5; i++) cout << "-";
        cout << " (" << rating << "/5)" << setw(27) << "" << "|\n";
        cout << "| Komentar      : " << setw(40) << left 
             << (komentar.length() > 40 ? komentar.substr(0, 37) + "..." : komentar) << "|\n";
        cout << "| Waktu         : " << setw(40) << left << waktu      << "|\n";
        cout << "+---------------------------------------------------------------+\n";
    }
    
    string getIdPaket()  { return idPaket; }
    string getUsername() { return username; }
    int    getRating()   { return rating; }
    string getKomentar() { return komentar; }
    string getWaktu()    { return waktu; }
};

// ==================== NODE UNTUK REVIEW ====================
struct ReviewNode {
    Review data;
    ReviewNode* next;
    
    ReviewNode(const Review& review) : data(review), next(nullptr) {}
};

// ==================== CLASS KENDARAAN =====================
class Kendaraan {
private:
    string nomorPlat;
    string jenis;
    string merk;
    string tahun;
    string status;
    string kurir;
    string warna;
    string bahanBakar;
    int    kapasitas;
    double hargaSewa;
    int    totalPerjalanan; 
    double totalJarak;       

public:
    Kendaraan()
        : status("Tersedia"), kurir("-"), kapasitas(0), hargaSewa(0.0),
          totalPerjalanan(0), totalJarak(0.0) {}

    Kendaraan(string plat, string jns, string mrk, string thn,
            string wrn, string bb, int kap, double harga)
        : nomorPlat(plat), jenis(jns), merk(mrk), tahun(thn),
        warna(wrn), bahanBakar(bb), kapasitas(kap), hargaSewa(harga),
        status("Tersedia"), kurir("-"), totalPerjalanan(0), totalJarak(0.0) {}

    void inputData() {
        cout << "\n=== INPUT DATA KENDARAAN BARU ===\n";
        cout << "Nomor Plat          : ";
        cin.ignore();
        getline(cin, nomorPlat);
        cout << "Jenis Kendaraan     : ";
        getline(cin, jenis);
        cout << "Merk Kendaraan      : ";
        getline(cin, merk);
        cout << "Tahun Pembuatan     : ";
        getline(cin, tahun);
        cout << "Warna Kendaraan     : ";
        getline(cin, warna);
        cout << "Bahan Bakar         : ";
        getline(cin, bahanBakar);
        cout << "Kapasitas (kg)      : ";
        cin >> kapasitas;
        cout << "Harga Sewa per Hari : ";
        cin >> hargaSewa;

        status = "Tersedia";
        kurir  = "-";
        totalPerjalanan = 0;
        totalJarak = 0.0;

        cout << "\nData kendaraan berhasil ditambahkan!\n";
    }

    void tampilData() {
        cout << "+- KENDARAAN ---------------------------------------------------+\n";
        cout << "| Plat Nomor    : " << setw(40) << left << nomorPlat   << "|\n";
        cout << "| Jenis         : " << setw(40) << left << jenis       << "|\n";
        cout << "| Merk          : " << setw(40) << left << merk        << "|\n";
        cout << "| Tahun         : " << setw(40) << left << tahun       << "|\n";
        cout << "| Warna         : " << setw(40) << left << warna       << "|\n";
        cout << "| Bahan Bakar   : " << setw(40) << left << bahanBakar  << "|\n";
        cout << "| Kapasitas     : " << setw(40) << left
            << (to_string(kapasitas) + " kg")              << "|\n";
        cout << "| Harga Sewa    : " << setw(40) << left
            << ("Rp " + to_string((int)hargaSewa))         << "|\n";
        cout << "| Status        : " << setw(40) << left << status      << "|\n";
        cout << "| Kurir         : " << setw(40) << left << kurir       << "|\n";
        cout << "| Total Trip    : " << setw(40) << left 
            << (to_string(totalPerjalanan) + " perjalanan") << "|\n";
        cout << "| Total Jarak   : " << setw(40) << left 
            << (to_string((int)totalJarak) + " km")        << "|\n";
        cout << "+---------------------------------------------------------------+\n";
    }

    void tampilDataSingkat() {
        cout << "Plat: "   << setw(12) << nomorPlat
            << " | Jenis: "  << setw(10) << jenis
            << " | Merk: "   << setw(10) << merk
            << " | Status: " << setw(10) << status
            << " | Kurir: "  << setw(15) << kurir << endl;
    }

    void assignKurir(const string &namaKurir) {
        kurir  = namaKurir;
        status = "Digunakan";
        cout << "\nKendaraan " << nomorPlat
            << " berhasil diassign ke kurir " << namaKurir << "!\n";
    }

    void lepasKurir() {
        cout << "\nKurir " << kurir
            << " berhasil dilepas dari kendaraan " << nomorPlat << "!\n";
        kurir  = "-";
        status = "Tersedia";
    }

    void serviceKendaraan() {
        status = "Dalam Service";
        kurir  = "-";
        cout << "\nKendaraan " << nomorPlat
            << " berhasil dikirim untuk service!\n";
    }

    void selesaiService() {
        status = "Tersedia";
        cout << "\nKendaraan " << nomorPlat
            << " selesai service dan siap digunakan!\n";
    }
    
    void tambahPerjalanan(double jarak) {
        totalPerjalanan++;
        totalJarak += jarak;
    }

    string getNomorPlat()   { return nomorPlat; }
    string getStatus()      { return status;    }
    string getKurir()       { return kurir;     }
    string getJenis()       { return jenis;     }
    string getMerk()        { return merk;      }
    string getTahun()       { return tahun;     }
    string getWarna()       { return warna;     }
    string getBahanBakar()  { return bahanBakar;}
    int    getKapasitas()   { return kapasitas; }
    double getHargaSewa()   { return hargaSewa; }
    int    getTotalPerjalanan() { return totalPerjalanan; }
    double getTotalJarak()  { return totalJarak; }

    void setHargaSewa(double harga) { hargaSewa = harga; }
    void setStatus(const string &s) { status    = s;     }
};

// ==================== NODE UNTUK KENDARAAN ====================
struct KendaraanNode {
    Kendaraan data;
    KendaraanNode* next;
    
    KendaraanNode(const Kendaraan& kendaraan) : data(kendaraan), next(nullptr) {}
};

// ================= CLASS PACKAGE (PAKET) ====================
class Package {
private:
    string idPaket;
    string nomorResi;
    string pengirim;
    string teleponPengirim;
    string emailPengirim;
    string penerima;
    string teleponPenerima;
    string alamat;
    string kotaTujuan;
    string kodePos;
    float  berat;
    bool   fragile;
    string keterangan;
    string kategori;
    string ekspedisi;
    string jenisLayanan;
    string asuransi;
    double biayaPengiriman;
    double nilaiBarang;
    StatusNode* headStatus;
    StatusNode* tailStatus;
    int    jmlStatus;
    string estimasiTiba;
    string tanggalDibuat;
    string kurirAssigned;
    string cabangAsal;
    string cabangTujuan;
    bool   express;
    bool   sudahDirating;

public:
    Package() {
        headStatus = tailStatus = nullptr;
        jmlStatus = 0;
        kurirAssigned = "-";
        berat = 0.0;
        biayaPengiriman = 0.0;
        nilaiBarang = 0.0;
        fragile = false;
        express = false;
        ekspedisi = "JET";
        jenisLayanan = "-";
        asuransi = "0";
        kategori = "Umum";
        cabangAsal = "-";
        cabangTujuan = "-";
        sudahDirating = false;
    }
    
    Package(const Package& other) {
        idPaket = other.idPaket;
        nomorResi = other.nomorResi;
        pengirim = other.pengirim;
        teleponPengirim = other.teleponPengirim;
        emailPengirim = other.emailPengirim;
        penerima = other.penerima;
        teleponPenerima = other.teleponPenerima;
        alamat = other.alamat;
        kotaTujuan = other.kotaTujuan;
        kodePos = other.kodePos;
        berat = other.berat;
        fragile = other.fragile;
        keterangan = other.keterangan;
        kategori = other.kategori;
        ekspedisi = other.ekspedisi;
        jenisLayanan = other.jenisLayanan;
        asuransi = other.asuransi;
        biayaPengiriman = other.biayaPengiriman;
        nilaiBarang = other.nilaiBarang;
        jmlStatus = 0;
        estimasiTiba = other.estimasiTiba;
        tanggalDibuat = other.tanggalDibuat;
        kurirAssigned = other.kurirAssigned;
        cabangAsal = other.cabangAsal;
        cabangTujuan = other.cabangTujuan;
        express = other.express;
        sudahDirating = other.sudahDirating;
        
        headStatus = tailStatus = nullptr;
        
        StatusNode* current = other.headStatus;
        while (current != nullptr) {
            StatusNode* newNode = new StatusNode(current->status, current->waktu);
            if (headStatus == nullptr) {
                headStatus = tailStatus = newNode;
            } else {
                tailStatus->next = newNode;
                tailStatus = newNode;
            }
            jmlStatus++;
            current = current->next;
        }
    }
    
    Package& operator=(const Package& other) {
        if (this == &other) return *this;
        
        StatusNode* current = headStatus;
        while (current != nullptr) {
            StatusNode* next = current->next;
            delete current;
            current = next;
        }
        
        idPaket = other.idPaket;
        nomorResi = other.nomorResi;
        pengirim = other.pengirim;
        teleponPengirim = other.teleponPengirim;
        emailPengirim = other.emailPengirim;
        penerima = other.penerima;
        teleponPenerima = other.teleponPenerima;
        alamat = other.alamat;
        kotaTujuan = other.kotaTujuan;
        kodePos = other.kodePos;
        berat = other.berat;
        fragile = other.fragile;
        keterangan = other.keterangan;
        kategori = other.kategori;
        ekspedisi = other.ekspedisi;
        jenisLayanan = other.jenisLayanan;
        asuransi = other.asuransi;
        biayaPengiriman = other.biayaPengiriman;
        nilaiBarang = other.nilaiBarang;
        jmlStatus = 0;
        estimasiTiba = other.estimasiTiba;
        tanggalDibuat = other.tanggalDibuat;
        kurirAssigned = other.kurirAssigned;
        cabangAsal = other.cabangAsal;
        cabangTujuan = other.cabangTujuan;
        express = other.express;
        sudahDirating = other.sudahDirating;
        
        headStatus = tailStatus = nullptr;
        
        current = other.headStatus;
        while (current != nullptr) {
            StatusNode* newNode = new StatusNode(current->status, current->waktu);
            if (headStatus == nullptr) {
                headStatus = tailStatus = newNode;
            } else {
                tailStatus->next = newNode;
                tailStatus = newNode;
            }
            jmlStatus++;
            current = current->next;
        }
        
        return *this;
    }
    
    ~Package() {
        StatusNode* current = headStatus;
        while (current != nullptr) {
            StatusNode* next = current->next;
            delete current;
            current = next;
        }
    }

    void inputData() {
        cout << "\n=== INPUT PAKET ===\n";

        srand(time(0));
        idPaket = "PKT" + to_string(rand() % 900000 + 100000);
        cout << "ID Paket (Auto)       : " << idPaket << endl;
        
        nomorResi = "JET" + to_string(time(0)) + to_string(rand() % 1000);
        cout << "Nomor Resi (Auto)     : " << nomorResi << endl;

        cin.ignore();
        
        cout << "\n--- DATA PENGIRIM ---\n";
        cout << "Nama Pengirim         : ";
        getline(cin, pengirim);
        cout << "No. HP Pengirim       : ";
        getline(cin, teleponPengirim);
        cout << "Email Pengirim        : ";
        getline(cin, emailPengirim);

        cout << "\n--- DATA PENERIMA ---\n";
        cout << "Nama Penerima         : ";
        getline(cin, penerima);
        cout << "No. HP Penerima       : ";
        getline(cin, teleponPenerima);
        cout << "Alamat Tujuan         : ";
        getline(cin, alamat);
        cout << "Kota Tujuan           : ";
        getline(cin, kotaTujuan);
        cout << "Kode Pos              : ";
        getline(cin, kodePos);

        cout << "\n--- DATA PAKET ---\n";
        cout << "Berat (kg)            : ";
        cin >> berat;
        
        cout << "\n--- KATEGORI PAKET ---\n";
        cout << "1. Dokumen\n";
        cout << "2. Elektronik\n";
        cout << "3. Fashion/Pakaian\n";
        cout << "4. Makanan/Minuman\n";
        cout << "5. Kosmetik\n";
        cout << "6. Obat-obatan\n";
        cout << "7. Peralatan Rumah\n";
        cout << "8. Lainnya\n";
        cout << "Pilih kategori (1-8)  : ";
        int pilKategori;
        cin >> pilKategori;
        
        switch (pilKategori) {
            case 1: kategori = "Dokumen"; break;
            case 2: kategori = "Elektronik"; break;
            case 3: kategori = "Fashion/Pakaian"; break;
            case 4: kategori = "Makanan/Minuman"; break;
            case 5: kategori = "Kosmetik"; break;
            case 6: kategori = "Obat-obatan"; break;
            case 7: kategori = "Peralatan Rumah"; break;
            default: kategori = "Lainnya"; break;
        }

        int frag;
        cout << "Paket Fragile? (1=Ya, 0=Tidak) : ";
        cin >> frag;
        fragile = (frag == 1);

        cout << "Keterangan Tambahan   : ";
        cin.ignore();
        getline(cin, keterangan);

        cout << "\n--- PILIHAN JENIS LAYANAN (JET) ---\n";
        cout << "1. Reguler (3-5 hari) - Rp 5.000/kg\n";
        cout << "2. Express (1-2 hari) - Rp 10.000/kg\n";
        cout << "3. Same Day (hari ini) - Rp 20.000/kg\n";
        cout << "4. Kargo (5-7 hari) - Rp 3.000/kg\n";
        cout << "5. Ambil di tempat - Rp 2.000/kg\n";
        cout << "Masukkan pilihan (1-5): ";
        int pilih;
        cin >> pilih;

        ekspedisi = "JET";
        express   = false;
        jenisLayanan = "-";

        switch (pilih) {
        case 1:
            jenisLayanan = "Reguler";
            break;
        case 2:
            jenisLayanan = "Express";
            express      = true;
            break;
        case 3:
            jenisLayanan = "Same Day";
            express      = true;
            break;
        case 4:
            jenisLayanan = "Kargo";
            break;
        case 5:
            jenisLayanan = "Ambil di tempat";
            break;
        default:
            jenisLayanan = "Reguler";
            break;
        }

        cout << "\n--- ASURANSI PENGIRIMAN ---\n";
        cout << "Asuransi Pengiriman? (1=Ya, 0=Tidak): ";
        cin >> asuransi;
        
        if (asuransi == "1") {
            cout << "Nilai Barang (untuk klaim asuransi): Rp ";
            cin >> nilaiBarang;
        }

        hitungBiaya();

        time_t now = time(0);
        tm *ltm    = localtime(&now);

        tanggalDibuat =
            to_string(ltm->tm_mday) + "-" +
            to_string(1 + ltm->tm_mon) + "-" +
            to_string(1900 + ltm->tm_year) + " " +
            to_string(ltm->tm_hour) + ":" +
            to_string(ltm->tm_min);

        int hariEstimasi;
        if (jenisLayanan == "Same Day") hariEstimasi = 0;
        else if (jenisLayanan == "Express") hariEstimasi = 1;
        else if (jenisLayanan == "Reguler") hariEstimasi = 3;
        else if (jenisLayanan == "Kargo") hariEstimasi = 5;
        else hariEstimasi = 1;
        
        ltm->tm_mday += hariEstimasi;
        mktime(ltm);

        estimasiTiba =
            to_string(ltm->tm_mday) + "-" +
            to_string(1 + ltm->tm_mon) + "-" +
            to_string(1900 + ltm->tm_year);

        tambahStatus("Pesanan dibuat - Menunggu penjemputan");

        cout << "\n+--------------------------------------------------------------+\n";
        cout << "|               PENGIRIMAN BERHASIL DIBUAT!                    |\n";
        cout << "+--------------------------------------------------------------+\n";
        cout << "| ID Paket        : " << setw(40) << left << idPaket << "|\n";
        cout << "| Nomor Resi      : " << setw(40) << left << nomorResi << "|\n";
        cout << "| Biaya Pengiriman: " << setw(40) << left 
             << ("Rp " + to_string((int)biayaPengiriman)) << "|\n";
        cout << "| Estimasi Tiba   : " << setw(40) << left << estimasiTiba << "|\n";
        cout << "+--------------------------------------------------------------+\n";
    }

    void hitungBiaya() {
        if (jenisLayanan == "Same Day") {
            biayaPengiriman = berat * 20000;
        } else if (jenisLayanan == "Express") {
            biayaPengiriman = berat * 10000;
        } else if (jenisLayanan == "Reguler") {
            biayaPengiriman = berat * 5000;
        } else if (jenisLayanan == "Kargo") {
            biayaPengiriman = berat * 3000;
        } else {
            biayaPengiriman = berat * 2000;
        }
        
        if (fragile) {
            biayaPengiriman += 15000;
        }
        if (asuransi == "1") {
            biayaPengiriman += nilaiBarang * 0.02;
            if (biayaPengiriman < 10000) biayaPengiriman += 10000;
        }
        
        if (kategori == "Elektronik" || kategori == "Obat-obatan") {
            biayaPengiriman += 10000;
        }
    }

    void tambahStatus(const string &s) {
        time_t now = time(0);
        string waktuUpdate = ctime(&now);
        if (waktuUpdate.length() > 0) {
            waktuUpdate = waktuUpdate.substr(0, waktuUpdate.length() - 1);
        }

        StatusNode* newNode = new StatusNode(s, waktuUpdate);
        
        if (headStatus == nullptr) {
            headStatus = tailStatus = newNode;
        } else {
            tailStatus->next = newNode;
            tailStatus = newNode;
        }
        jmlStatus++;
    }

    void tampilkanStatus() {
        if (headStatus == nullptr) {
            cout << "  Tidak ada status tersedia.\n";
            return;
        }
        
        StatusNode* current = headStatus;
        int i = 1;
        while (current != nullptr) {
            cout << "  " << i++ << ". [" << current->waktu << "] "
                << current->status << "\n";
            current = current->next;
        }
    }

    void tampilkanStatusRekursif(StatusNode* node, int i = 1) {
        if (node == nullptr) return;
        cout << "  " << i << ". [" << node->waktu << "] "
            << node->status << "\n";
        tampilkanStatusRekursif(node->next, i + 1);
    }

    void updateStatus() {
        cout << "\n=== UPDATE STATUS PAKET ===\n";
        cout << "Paket: " << idPaket << " - " << penerima << endl;
        cout << "1. Paket dikemas\n";
        cout << "2. Diserahkan ke kurir\n";
        cout << "3. Kurir sedang mengantar\n";
        cout << "4. Paket di hub sortir\n";
        cout << "5. Paket dalam perjalanan\n";
        cout << "6. Paket telah sampai di kota tujuan\n";
        cout << "7. Kurir sedang mengantar ke alamat\n";
        cout << "8. Gagal delivery\n";
        cout << "9. Diterima oleh penerima\n";
        cout << "Pilih status (1-9): ";

        int pilih;
        cin >> pilih;
        switch (pilih) {
        case 1: tambahStatus("Paket dikemas di gudang"); break;
        case 2: tambahStatus("Paket diserahkan ke kurir " + kurirAssigned); break;
        case 3: tambahStatus("Kurir sedang mengantar paket"); break;
        case 4: tambahStatus("Paket tiba di hub sortir"); break;
        case 5: tambahStatus("Paket dalam perjalanan ke " + kotaTujuan); break;
        case 6: tambahStatus("Paket telah sampai di kota " + kotaTujuan); break;
        case 7: tambahStatus("Kurir sedang mengantar ke alamat penerima"); break;
        case 8: tambahStatus("Gagal delivery - Penerima tidak ada di tempat"); break;
        case 9: tambahStatus("Paket telah diterima oleh " + penerima); break;
        default:
            cout << "Pilihan tidak valid!\n";
            return;
        }
        cout << "\nStatus berhasil diperbarui!\n";
        
        string pesanNotif = "Paket " + idPaket + " - " + getStatusTerakhir();
        // Notifikasi akan dihandle oleh notifikasiManager yang didefinisikan di main.cpp
    }

    void tampilData() {
        cout << "\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "|                              DETAIL PENGIRIMAN                               |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| ID Paket        : " << setw(60) << left << idPaket       << "|\n";
        cout << "| Nomor Resi      : " << setw(60) << left << nomorResi     << "|\n";
        cout << "| Ekspedisi       : " << setw(60) << left << ekspedisi     << "|\n";
        cout << "| Jenis Layanan   : " << setw(60) << left << jenisLayanan  << "|\n";
        cout << "| Kategori        : " << setw(60) << left << kategori      << "|\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "|                             INFORMASI PENGIRIM                               |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Nama Pengirim   : " << setw(60) << left << pengirim        << "|\n";
        cout << "| Telepon         : " << setw(60) << left << teleponPengirim << "|\n";
        cout << "| Email           : " << setw(60) << left << emailPengirim   << "|\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "|                             INFORMASI PENERIMA                               |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Nama Penerima   : " << setw(60) << left << penerima        << "|\n";
        cout << "| Telepon         : " << setw(60) << left << teleponPenerima << "|\n";
        cout << "| Alamat          : " << setw(60) << left << alamat          << "|\n";
        cout << "| Kota            : " << setw(60) << left << kotaTujuan      << "|\n";
        cout << "| Kode Pos        : " << setw(60) << left << kodePos         << "|\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "|                             DETAIL PAKET                                     |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Berat           : " << setw(60) << left
             << (to_string(berat) + " kg")                      << "|\n";
        cout << "| Biaya           : " << setw(60) << left
             << ("Rp " + to_string((int)biayaPengiriman))        << "|\n";
        cout << "| Fragile         : " << setw(60) << left
             << (fragile ? "Ya" : "Tidak")                       << "|\n";
        cout << "| Asuransi        : " << setw(60) << left
             << (asuransi == "1" ? "Ya (Nilai: Rp " + to_string((int)nilaiBarang) + ")" : "Tidak") << "|\n";
        cout << "| Keterangan      : " << setw(60) << left << keterangan      << "|\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "|                             INFORMASI TAMBAHAN                               |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| Kurir           : " << setw(60) << left << kurirAssigned   << "|\n";
        cout << "| Tanggal Dibuat  : " << setw(60) << left << tanggalDibuat   << "|\n";
        cout << "| Estimasi Tiba   : " << setw(60) << left << estimasiTiba    << "|\n";
        cout << "| Status Terakhir : " << setw(60) << left << getStatusTerakhir() << "|\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "|                             RIWAYAT STATUS                                   |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        tampilkanStatus();
        cout << "+------------------------------------------------------------------------------+\n";
    }

    void tampilDataSingkat() {
        cout << "ID: " << setw(10) << idPaket
            << " | Penerima: " << setw(15) << penerima
            << " | Kota: "     << setw(12) << kotaTujuan
            << " | Berat: "    << setw(4)  << berat << "kg"
            << " | Status: "   << setw(20) << getStatusTerakhir()
            << " | Kurir: "    << setw(12) << kurirAssigned << endl;
    }

    void assignKurir(const string &namaKurir) {
        kurirAssigned = namaKurir;
        tambahStatus("Paket ditugaskan ke kurir: " + namaKurir);
        cout << "\nPaket " << idPaket
            << " berhasil diassign ke kurir " << namaKurir << "!\n";
        
        // Notifikasi akan dihandle oleh notifikasiManager yang didefinisikan di main.cpp
    }

    string getID()            { return idPaket;        }
    string getPenerima()      { return penerima;       }
    string getPengirim()      { return pengirim;       }
    string getEkspedisi()     { return ekspedisi;      }
    string getStatusTerakhir() {
        if (tailStatus == nullptr) {
            return "Menunggu proses";
        }
        return tailStatus->status;
    }
    string getTanggalDibuat() { return tanggalDibuat;  }
    float  getBerat()         { return berat;          }
    string getKurirAssigned() { return kurirAssigned;  }
    string getKotaTujuan()    { return kotaTujuan;     }
    string getNomorResi()     { return nomorResi;      }
    double getBiaya()         { return biayaPengiriman;}
    bool   isExpress()        { return express;        }
    bool   isFragile()        { return fragile;        }
    string getKategori()      { return kategori;       }
    string getJenisLayanan()  { return jenisLayanan;   }
    bool   isSudahDirating()  { return sudahDirating;  }
    double getNilaiBarang()   { return nilaiBarang;    }
    
    void setSudahDirating(bool val) { sudahDirating = val; }
};

// ==================== NODE UNTUK PAKET ====================
struct PackageNode {
    Package data;
    PackageNode* next;
    
    PackageNode(const Package& paket) : data(paket), next(nullptr) {}
};

// ==================== DEKLARASI FUNGSI ====================

// Fungsi-fungsi untuk package
void tambahPackage(PackageNode*& head, int& jumlah, const Package& paket) {
    PackageNode* newNode = new PackageNode(paket);
    if (head == nullptr) {
        head = newNode;
    } else {
        PackageNode* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    jumlah++;
}

void tampilSemuaPackage(PackageNode* head) {
    PackageNode* temp = head;
    while (temp != nullptr) {
        temp->data.tampilData();
        temp = temp->next;
    }
}

void tampilSemuaPackageRekursif(PackageNode* node, int i) {
    if (node == nullptr) return;
    cout << "| " << setw(3) << i++ << ". ";
    cout << setw(10) << left << node->data.getID()
         << " | " << setw(15) << left << node->data.getPenerima()
         << " | " << setw(12) << left << node->data.getKotaTujuan()
         << " | " << setw(5) << left << node->data.getBerat() << "kg"
         << " | " << setw(20) << left << node->data.getStatusTerakhir() << " |\n";
    tampilSemuaPackageRekursif(node->next, i + 1);
}

PackageNode* cariPackage(PackageNode* head, const string& id) {
    PackageNode* temp = head;
    while (temp != nullptr) {
        if (temp->data.getID() == id) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

PackageNode* cariPackageRekursif(PackageNode* node, const string& id) {
    if (node == nullptr) return nullptr;
    if (node->data.getID() == id) return node;
    return cariPackageRekursif(node->next, id);
}

bool hapusPackageById(PackageNode*& head, int& jumlah, const string& id) {
    PackageNode* current = head;
    PackageNode* prev = nullptr;

    while (current != nullptr) {
        if (current->data.getID() == id) {
            if (prev == nullptr) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            delete current;
            jumlah = max(0, jumlah - 1);
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

// Versi tanpa penyesuaian counter (dipakai ketika penghitung tidak tersedia)
bool hapusPackageById(PackageNode*& head, const string& id) {
    int dummy = 0;
    return hapusPackageById(head, dummy, id);
}

void hapusSemuaPaket(PackageNode*& head, int& jumlah) {
    PackageNode* temp;
    while (head != nullptr) {
        temp = head;
        head = head->next;
        delete temp;
    }
    jumlah = 0;
}

// Fungsi untuk kendaraan
void tambahKendaraan(KendaraanNode*& head, int& jumlah, const Kendaraan& kendaraan) {
    KendaraanNode* newNode = new KendaraanNode(kendaraan);
    if (head == nullptr) {
        head = newNode;
    } else {
        KendaraanNode* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    jumlah++;
}

void tampilSemuaKendaraan(KendaraanNode* head) {
    KendaraanNode* temp = head;
    while (temp != nullptr) {
        temp->data.tampilDataSingkat();
        temp = temp->next;
    }
}

KendaraanNode* cariKendaraan(KendaraanNode* head, const string& plat) {
    KendaraanNode* temp = head;
    while (temp != nullptr) {
        if (temp->data.getNomorPlat() == plat) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void hapusSemuaKendaraan(KendaraanNode*& head, int& jumlah) {
    KendaraanNode* temp;
    while (head != nullptr) {
        temp = head;
        head = head->next;
        delete temp;
    }
    jumlah = 0;
}

// Fungsi untuk cabang
void tambahCabang(CabangNode*& head, int& jumlah, const Cabang& cabang) {
    CabangNode* newNode = new CabangNode(cabang);
    if (head == nullptr) {
        head = newNode;
    } else {
        CabangNode* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    jumlah++;
}

void tampilSemuaCabang(CabangNode* head) {
    CabangNode* temp = head;
    while (temp != nullptr) {
        temp->data.tampilDataSingkat();
        temp = temp->next;
    }
}

CabangNode* cariCabang(CabangNode* head, const string& kode) {
    CabangNode* temp = head;
    while (temp != nullptr) {
        if (temp->data.getKodeCabang() == kode) {
            return temp;
        }
        temp = temp->next;
    }
    return nullptr;
}

void hapusSemuaCabang(CabangNode*& head, int& jumlah) {
    CabangNode* temp;
    while (head != nullptr) {
        temp = head;
        head = head->next;
        delete temp;
    }
    jumlah = 0;
}

// Fungsi untuk review
void tambahReview(ReviewNode*& head, int& jumlah, Review data) {
    ReviewNode* newNode = new ReviewNode(data);
    if (head == nullptr) {
        head = newNode;
    } else {
        ReviewNode* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    jumlah++;
}

void tampilSemuaReview(ReviewNode* head) {
    ReviewNode* temp = head;
    while (temp != nullptr) {
        temp->data.tampilData();
        temp = temp->next;
    }
}

double hitungRataRating(ReviewNode* head) {
    if (head == nullptr) return 0.0;
    double total = 0;
    int count = 0;
    ReviewNode* temp = head;
    while (temp != nullptr) {
        total += temp->data.getRating();
        count++;
        temp = temp->next;
    }
    return count > 0 ? total / count : 0.0;
}

// Helper function untuk konversi int ke string (C++98 compatible)
string intToString(int num) {
    stringstream ss;
    ss << num;
    return ss.str();
}

string doubleToString(double num) {
    stringstream ss;
    ss << fixed << setprecision(2) << num;
    return ss.str();
}

// Fungsi-fungsi lainnya
void kalkulatorBiaya() {
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                         KALKULATOR BIAYA PENGIRIMAN                         |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    
    float berat;
    int kategori, layanan, fragile, asuransi;
    double nilaiBarang = 0;
    
    cout << "Berat paket (kg): ";
    cin >> berat;
    
    cout << "\nKategori:\n";
    cout << "1. Dokumen\n2. Elektronik\n3. Fashion\n4. Makanan\n5. Kosmetik\n6. Obat-obatan\n7. Peralatan\n8. Lainnya\n";
    cout << "Pilih: ";
    cin >> kategori;
    
    cout << "\nLayanan:\n";
    cout << "1. Reguler (3-5 hari) - Rp 5000/kg\n";
    cout << "2. Express (1-2 hari) - Rp 10000/kg\n";
    cout << "3. Same Day - Rp 20000/kg\n";
    cout << "4. Kargo (5-7 hari) - Rp 3000/kg\n";
    cout << "5. Ambil ditempat - Rp 2000/kg\n";
    cout << "Pilih: ";
    cin >> layanan;
    
    cout << "Fragile? (1=Ya, 0=Tidak): ";
    cin >> fragile;
    
    cout << "Ada asuransi? (1=Ya, 0=Tidak): ";
    cin >> asuransi;
    
    if (asuransi == 1) {
        cout << "Nilai barang (Rp): ";
        cin >> nilaiBarang;
    }
    
    double biaya = 0;
    switch (layanan) {
        case 1: biaya = berat * 5000; break;
        case 2: biaya = berat * 10000; break;
        case 3: biaya = berat * 20000; break;
        case 4: biaya = berat * 3000; break;
        case 5: biaya = berat * 2000; break;
    }
    
    if (fragile == 1) biaya += 15000;
    if ((kategori == 2 || kategori == 6) && biaya > 0) biaya += 10000;
    if (asuransi == 1) {
        double asuransiCost = nilaiBarang * 0.02;
        biaya += max(asuransiCost, 10000.0);
    }
    
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "| Total Biaya Pengiriman: Rp " << fixed << setprecision(0) << biaya << endl;
    cout << "+------------------------------------------------------------------------------+\n";
}

void pencarianAdvanced(PackageNode* head) {
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                         PENCARIAN ADVANCED                                  |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    cout << "1. Cari berdasarkan Pengirim\n";
    cout << "2. Cari berdasarkan Penerima\n";
    cout << "3. Cari berdasarkan Kota\n";
    cout << "4. Cari berdasarkan Status\n";
    cout << "5. Cari berdasarkan Kategori\n";
    cout << "Pilih: ";
    
    int pilih;
    cin >> pilih;
    cin.ignore();
    
    string keyword;
    if (pilih >= 1 && pilih <= 5) {
        cout << "Masukkan kata kunci pencarian: ";
        getline(cin, keyword);
    }
    
    cout << "\nHasil Pencarian:\n";
    cout << "+------------------------------------------------------------------------------+\n";
    
    PackageNode* temp = head;
    int count = 0;
    
    while (temp != nullptr) {
        bool found = false;
        
        if (pilih == 1 && temp->data.getPengirim().find(keyword) != string::npos) {
            found = true;
        } else if (pilih == 2 && temp->data.getPenerima().find(keyword) != string::npos) {
            found = true;
        } else if (pilih == 3 && temp->data.getKotaTujuan().find(keyword) != string::npos) {
            found = true;
        } else if (pilih == 4 && temp->data.getStatusTerakhir().find(keyword) != string::npos) {
            found = true;
        } else if (pilih == 5 && temp->data.getKategori().find(keyword) != string::npos) {
            found = true;
        }
        
        if (found) {
            cout << "ID: " << temp->data.getID() << " | Penerima: " << temp->data.getPenerima() 
                 << " | Kota: " << temp->data.getKotaTujuan() << endl;
            count++;
        }
        
        temp = temp->next;
    }
    
    cout << "+------------------------------------------------------------------------------+\n";
    cout << "Total ditemukan: " << count << " paket\n";
}

PackageNode* cariPaketRekursif(PackageNode* node, const string& id) {
    if (node == nullptr) return nullptr;
    if (node->data.getID() == id) return node;
    return cariPaketRekursif(node->next, id);
}

void kelolaPaketRetur(PackageNode*& headPaket, int& jumlahPaket) {
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                       KELOLA PAKET RETUR                                    |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    
    string idPaket;
    cout << "Masukkan ID Paket untuk diretur: ";
    cin >> idPaket;
    cin.ignore();
    
    PackageNode* found = cariPaketRekursif(headPaket, idPaket);
    if (found != nullptr) {
        string penerima = found->data.getPenerima();
        string pengirim = found->data.getPengirim();
        string alasan, tindakan;
        cout << "Alasan Retur: ";
        getline(cin, alasan);
        cout << "Tindakan (Refund/Tukar/Perbaikan): ";
        getline(cin, tindakan);
        
        returStack.push(idPaket, penerima, pengirim, alasan, tindakan);
        paketQueue.removeById(idPaket); // keluarkan dari antrian bila sedang antre
        
        cout << "\nRetur berhasil dicatat!\n";
        notifikasiManager.tambahNotifikasi(
            "Paket " + idPaket + " diretur dengan alasan: " + alasan,
            "warning", pengirim);

        bool removed = hapusPackageById(headPaket, jumlahPaket, idPaket);
        if (removed) {
            cout << "Paket " << idPaket << " dihapus dari daftar pengiriman utama.\n";
        }
    } else {
        cout << "\nPaket tidak ditemukan!\n";
    }
}

void tampilkanRiwayatRetur() {
    returStack.display();
}

void tampilkanStatistikLengkap(PackageNode* headPaket, int jumlahPaket,
                               KendaraanNode* headKendaraan, int jumlahKendaraan,
                               ReviewNode* headReview) {
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                      STATISTIK LENGKAP SISTEM                               |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    
    double totalBiaya = 0;
    int paketDikirim = 0;
    int paketProses = 0;
    
    PackageNode* temp = headPaket;
    while (temp != nullptr) {
        totalBiaya += temp->data.getBiaya();
        string status = temp->data.getStatusTerakhir();
        if (status.find("diterima") != string::npos || status.find("sampai") != string::npos) {
            paketDikirim++;
        } else {
            paketProses++;
        }
        temp = temp->next;
    }
    
    double rataRating = 0;
    if (headReview != nullptr) {
        rataRating = hitungRataRating(headReview);
    }
    
    cout << "| Total Paket           : " << setw(54) << right << jumlahPaket << " |\n";
    cout << "| Paket Terkirim        : " << setw(54) << right << paketDikirim << " |\n";
    cout << "| Paket Dalam Proses    : " << setw(54) << right << paketProses << " |\n";
    cout << "| Total Biaya           : Rp " << setw(51) << right << (int)totalBiaya << " |\n";
    cout << "| Jumlah Kendaraan      : " << setw(54) << right << jumlahKendaraan << " |\n";
    cout << "| Rating Rata-rata      : " << setw(54) << right << fixed << setprecision(2) << rataRating << "/5 |\n";
    cout << "+------------------------------------------------------------------------------+\n";
}

void laporanHarianLengkap(PackageNode* headPaket, int jumlahPaket) {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    string tanggal = (ltm ? ( (ltm->tm_mday < 10 ? "0" : "") + to_string(ltm->tm_mday) + "-" +
                               (ltm->tm_mon + 1 < 10 ? "0" : "") + to_string(1 + ltm->tm_mon) + "-" +
                               to_string(1900 + ltm->tm_year)) : "-");

    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                       LAPORAN HARIAN PENGIRIMAN                             |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    cout << "Tanggal: " << tanggal << "\n";
    cout << "Total Pengiriman: " << jumlahPaket << " paket\n";
    cout << "+------------------------------------------------------------------------------+\n";
}

void laporanBulanan(PackageNode* headPaket) {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    string bulan = (ltm ? ( (ltm->tm_mon + 1 < 10 ? "0" : "") + to_string(1 + ltm->tm_mon) + "-" +
                             to_string(1900 + ltm->tm_year)) : "-");

    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                       LAPORAN BULANAN PENGIRIMAN                            |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    cout << "Bulan: " << bulan << "\n";
    cout << "+------------------------------------------------------------------------------+\n";
}

void exportDataPaket(PackageNode* head) {
    ofstream file("export_paket.csv");
    if (!file.is_open()) {
        cout << "\nGagal membuat file export!\n";
        return;
    }
    
    file << "ID Paket,Penerima,Pengirim,Kota,Berat,Biaya,Status\n";
    
    PackageNode* temp = head;
    while (temp != nullptr) {
        file << temp->data.getID() << ","
             << temp->data.getPenerima() << ","
             << temp->data.getPengirim() << ","
             << temp->data.getKotaTujuan() << ","
             << temp->data.getBerat() << ","
             << temp->data.getBiaya() << ","
             << temp->data.getStatusTerakhir() << "\n";
        temp = temp->next;
    }
    
    file.close();
    cout << "\nData berhasil diexport ke file export_paket.csv!\n";
}

void kelolaDataKendaraan(KendaraanNode*& head, int& jumlahKendaraan) {
    int pilih;
    do {
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                       KELOLA DATA KENDARAAN                                |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| 1. Tambah Kendaraan                                                        |\n";
        cout << "| 2. Tampilkan Semua Kendaraan                                               |\n";
        cout << "| 3. Cari Kendaraan                                                          |\n";
        cout << "| 4. Kembali                                                                 |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "Pilih: ";
        cin >> pilih;
        
        switch (pilih) {
            case 1: {
                Kendaraan kendaraanBaru;
                kendaraanBaru.inputData();
                tambahKendaraan(head, jumlahKendaraan, kendaraanBaru);
                break;
            }
            case 2:
                tampilSemuaKendaraan(head);
                break;
            case 3: {
                string plat;
                cout << "Masukkan nomor plat: ";
                cin.ignore();
                getline(cin, plat);
                KendaraanNode* found = cariKendaraan(head, plat);
                if (found != nullptr) {
                    found->data.tampilData();
                } else {
                    cout << "\nKendaraan tidak ditemukan!\n";
                }
                break;
            }
            case 4:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 4);
}

void kelolaDataCabang(CabangNode*& head, int& jumlahCabang) {
    int pilih;
    do {
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                       KELOLA DATA CABANG/GUDANG                             |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| 1. Tambah Cabang                                                           |\n";
        cout << "| 2. Tampilkan Semua Cabang                                                  |\n";
        cout << "| 3. Cari Cabang                                                             |\n";
        cout << "| 4. Kembali                                                                 |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "Pilih: ";
        cin >> pilih;
        
        switch (pilih) {
            case 1: {
                Cabang cabangBaru;
                cabangBaru.inputData();
                tambahCabang(head, jumlahCabang, cabangBaru);
                break;
            }
            case 2:
                tampilSemuaCabang(head);
                break;
            case 3: {
                string kode;
                cout << "Masukkan kode cabang: ";
                cin.ignore();
                getline(cin, kode);
                CabangNode* found = cariCabang(head, kode);
                if (found != nullptr) {
                    found->data.tampilData();
                } else {
                    cout << "\nCabang tidak ditemukan!\n";
                }
                break;
            }
            case 4:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 4);
}

void lihatSemuaUser() {
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                           DAFTAR SEMUA USER                                 |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    
    ifstream file("users.txt");
    string line;
    int nomor = 1;
    
    if (!file.is_open()) {
        cout << "|                       File user tidak ditemukan!                              |\n";
    } else {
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
                cout << "| " << setw(2) << nomor++ << ". " << setw(12) << left << fields[0]
                     << " | " << setw(10) << left << fields[2]
                     << " | " << setw(30) << left << fields[3] << " |\n";
            }
        }
        file.close();
    }
    
    cout << "+------------------------------------------------------------------------------+\n";
}

void tampilkanDataKurir() {
    cout << "\n+------------------------------------------------------------------------------+\n";
    cout << "|                        DAFTAR KURIR SISTEM                                  |\n";
    cout << "+------------------------------------------------------------------------------+\n";
    
    ifstream file("users.txt");
    string line;
    int nomor = 1;
    
    if (!file.is_open()) {
        cout << "|                       File user tidak ditemukan!                              |\n";
    } else {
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
            
            if (fieldCount >= 3 && fields[2] == "kurir") {
                cout << "| " << setw(2) << nomor++ << ". " << setw(30) << left << fields[3]
                     << " | " << setw(20) << left << fields[0] << " |\n";
            }
        }
        file.close();
    }
    
    cout << "+------------------------------------------------------------------------------+\n";
}

void inisialisasiKendaraan(KendaraanNode*& head, int& jumlahKendaraan) {
    Kendaraan kendaraan1("B 1001 AA", "Mobil Box", "Toyota", "2020", "Putih", "Bensin", 500, 150000);
    Kendaraan kendaraan2("B 1002 AA", "Mobil Box", "Honda", "2021", "Merah", "Bensin", 600, 160000);
    Kendaraan kendaraan3("B 1003 AA", "Motor", "Honda", "2022", "Hitam", "Bensin", 50, 50000);
    
    tambahKendaraan(head, jumlahKendaraan, kendaraan1);
    tambahKendaraan(head, jumlahKendaraan, kendaraan2);
    tambahKendaraan(head, jumlahKendaraan, kendaraan3);
}

void inisialisasiCabang(CabangNode*& head, int& jumlahCabang) {
    Cabang cabang1("CB001", "Cabang Jakarta Pusat", "Jl. Merdeka No. 1", "Jakarta", "021-1234567", "jakarta@jetexpress.com", "08:00-17:00", 1000);
    Cabang cabang2("CB002", "Cabang Surabaya", "Jl. Ahmad Yani No. 50", "Surabaya", "031-9876543", "surabaya@jetexpress.com", "08:00-17:00", 800);
    Cabang cabang3("CB003", "Cabang Bandung", "Jl. Diponegoro No. 100", "Bandung", "022-5555555", "bandung@jetexpress.com", "08:00-17:00", 600);
    
    tambahCabang(head, jumlahCabang, cabang1);
    tambahCabang(head, jumlahCabang, cabang2);
    tambahCabang(head, jumlahCabang, cabang3);
}

// ==================== FUNGSI-FUNGSI BARU ====================

// Fungsi untuk antrian paket
void tambahKeAntrian(PackageNode*& headPaket, PaketQueue& queue) {
    string idPaket;
    cout << "\nMasukkan ID Paket untuk ditambahkan ke antrian: ";
    cin >> idPaket;
    
    PackageNode* found = cariPaketRekursif(headPaket, idPaket);
    if (found != nullptr) {
        queue.enqueue(found->data.getID(), found->data.getPenerima(), 
                     found->data.getKotaTujuan(), found->data.getStatusTerakhir());
        cout << "\nPaket " << idPaket << " berhasil ditambahkan ke antrian!\n";
    } else {
        cout << "\nPaket tidak ditemukan!\n";
    }
}

void prosesAntrian(PaketQueue& queue) {
    if (queue.isEmpty()) {
        cout << "\nAntrian kosong!\n";
        return;
    }
    
    PaketQueue::QueueNode* front = queue.getFront();
    cout << "\n=== PROSES PAKET DARI ANTRIAN ===\n";
    cout << "ID Paket : " << front->idPaket << endl;
    cout << "Penerima : " << front->penerima << endl;
    cout << "Kota     : " << front->kotaTujuan << endl;
    cout << "Status   : " << front->status << endl;
    
    cout << "\nProses paket ini? (y/n): ";
    char konfirmasi;
    cin >> konfirmasi;
    
    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        queue.dequeue();
        cout << "\nPaket berhasil diproses dari antrian!\n";
    } else {
        cout << "\nProses antrian dibatalkan.\n";
    }
}

// Fungsi untuk batalkan retur
void batalkanReturTerakhir(PackageNode*& headPaket, int& jumlahPaket) {
    if (returStack.isEmpty()) {
        cout << "\nTidak ada retur yang dapat dibatalkan!\n";
        return;
    }
    
    ReturStack::ReturNode* returTerakhir = returStack.peek();
    
    cout << "\n=== BATAL RETUR TERAKHIR ===\n";
    cout << "ID Paket : " << returTerakhir->idPaket << endl;
    cout << "Penerima : " << returTerakhir->penerima << endl;
    cout << "Pengirim : " << returTerakhir->pengirim << endl;
    cout << "Alasan   : " << returTerakhir->alasan << endl;
    cout << "Tindakan : " << returTerakhir->tindakan << endl;
    
    cout << "\nBatalkan retur ini? (y/n): ";
    char konfirmasi;
    cin >> konfirmasi;
    
    if (konfirmasi == 'y' || konfirmasi == 'Y') {
        returStack.pop();
        cout << "\nRetur berhasil dibatalkan!\n";
    } else {
        cout << "\nPembatalan retur dibatalkan.\n";
    }
}

// Fungsi untuk demo Huffman Compression
void demoHuffmanCompression() {
    cout << "\n=== DEMO KOMPRESI DATA USER DENGAN HUFFMAN CODING ===\n";

    ifstream file("users.txt");
    if (!file.is_open()) {
        cout << "\nTidak bisa membuka users.txt. Tambahkan user terlebih dahulu.\n";
        return;
    }

    vector<string> rows;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            rows.push_back(line);
        }
    }
    file.close();

    if (rows.empty()) {
        cout << "\nBelum ada data user. Registrasi user dulu sebelum kompresi.\n";
        return;
    }

    string userData;
    for (size_t i = 0; i < rows.size(); ++i) {
        userData += rows[i];
        if (i + 1 < rows.size()) {
            userData += "\n";
        }
    }

    cout << "\nData user (" << rows.size() << " baris) akan dikompres.\n";
    cout << "Ukuran asli: " << userData.length() << " karakter = "
         << userData.length() * 8 << " bits\n";
    
    string compressed = huffmanCoder.compress(userData);
    
    cout << "\nUkuran terkompresi: " << compressed.length() << " bits\n";
    
    double ratio = huffmanCoder.getCompressionRatio(userData, compressed);
    cout << fixed << setprecision(2);
    cout << "Rasio kompresi: " << ratio << "%\n";
    cout << "Penghematan: " << (100 - ratio) << "%\n";
}

// Menu untuk fitur struktur data lanjutan
void menuAntrianPaket(PackageNode*& headPaket) {
    int pilih;
    do {
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                         MANAJEMEN ANTRIAN PAKET                           |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "| 1. Tambah Paket ke Antrian                                                 |\n";
        cout << "| 2. Tampilkan Antrian                                                       |\n";
        cout << "| 3. Proses Paket dari Antrian                                               |\n";
        cout << "| 4. Cari Paket dalam Antrian                                                |\n";
        cout << "| 5. Jumlah Paket dalam Antrian                                              |\n";
        cout << "| 6. Kembali                                                                 |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "Pilih: ";
        cin >> pilih;
        
        switch (pilih) {
            case 1:
                tambahKeAntrian(headPaket, paketQueue);
                break;
            case 2:
                paketQueue.displayQueue();
                break;
            case 3:
                prosesAntrian(paketQueue);
                break;
            case 4: {
                string id;
                cout << "Masukkan ID Paket: ";
                cin >> id;
                PaketQueue::QueueNode* found = paketQueue.findPackage(id);
                if (found != nullptr) {
                    cout << "\nPaket ditemukan:\n";
                    cout << "ID: " << found->idPaket << endl;
                    cout << "Penerima: " << found->penerima << endl;
                    cout << "Status: " << found->status << endl;
                } else {
                    cout << "\nPaket tidak ditemukan dalam antrian\n";
                }
                break;
            }
            case 5:
                cout << "\nJumlah paket dalam antrian: " << paketQueue.size() << endl;
                break;
            case 6:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 6);
}

void menuKelolaRetur(PackageNode*& headPaket, int& jumlahPaket) {
    int pilih;
    do {
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                     KELOLA PAKET RETUR & MANAJEMEN RETUR                  |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "| 1. Catat Retur Paket                                                      |\n";
        cout << "| 2. Tampilkan Stack Retur                                                  |\n";
        cout << "| 3. Batalkan Retur Terakhir                                                |\n";
        cout << "| 4. Status Stack Retur                                                     |\n";
        cout << "| 5. Kembali                                                                |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "Pilih: ";
        cin >> pilih;
        
        switch (pilih) {
            case 1:
                kelolaPaketRetur(headPaket, jumlahPaket);
                break;
            case 2:
                returStack.display();
                break;
            case 3:
                batalkanReturTerakhir(headPaket, jumlahPaket);
                break;
            case 4:
                cout << "\nUkuran Stack: " << returStack.size() << " retur\n";
                cout << "Stack " << (returStack.isEmpty() ? "kosong" : "ada isi") << endl;
                break;
            case 5:
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilih != 5);
}

// Fungsi untuk menu admin lengkap
void menuAdmin(PackageNode*& headPaket, int& jumlahPaket,
            User &user,
            KendaraanNode*& headKendaraan, int& jumlahKendaraan,
            CabangNode*& headCabang, int& jumlahCabang,
            ReviewNode*& headReview, int& jumlahReview) {
    int pilih;
    
    static bool sudahInisialisasi = false;
    if (!sudahInisialisasi) {
        inisialisasiKendaraan(headKendaraan, jumlahKendaraan);
        inisialisasiCabang(headCabang, jumlahCabang);
        sudahInisialisasi = true;
    }
    
    do {
        int notifBelumDibaca = notifikasiManager.hitungBelumDibaca(user.getUsername());
        
        cout << "\n+----------------------------------------------------------------------------+\n";
        cout << "|                           MENU ADMINISTRATOR                               |\n";
        if (notifBelumDibaca > 0) {
            cout << "|                     [" << notifBelumDibaca << " notifikasi baru]                                      |\n";
        }
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "| 1. Tambah Paket Baru                                                       |\n";
        cout << "| 2. Manajemen Paket Retur                                                   |\n";
        cout << "| 3. Daftar Semua Pengiriman                                                 |\n";
        cout << "| 4. Lacak & Cari Paket                                                      |\n";
        cout << "| 5. Pencarian Advanced                                                      |\n";
        cout << "| 6. Manajemen User, Kurir & Kendaraan                                       |\n";
        cout << "| 7. Manajemen Cabang/Gudang                                                 |\n";
        cout << "| 8. Laporan & Statistik                                                     |\n";
        cout << "| 9. Kalkulator Biaya                                                        |\n";
        cout << "| 10. Lihat Review & Rating                                                  |\n";
        cout << "| 11. Notifikasi                                                            |\n";
        cout << "| 12. Export Data                                                           |\n";
        cout << "| 13. Profil Saya                                                           |\n";
        cout << "| 14. Kompresi Huffman                                                      |\n";
        cout << "| 15. Logout                                                                |\n";
        cout << "+----------------------------------------------------------------------------+\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
        case 1: {
            Package paketBaru;
            paketBaru.inputData();
            tambahPackage(headPaket, jumlahPaket, paketBaru);
            paketQueue.enqueue(
                paketBaru.getID(),
                paketBaru.getPenerima(),
                paketBaru.getKotaTujuan(),
                paketBaru.getStatusTerakhir());

            cout << "\nPaket baru berhasil ditambahkan dan langsung masuk antrian!\n";
            notifikasiManager.tambahNotifikasi(
                "Paket baru " + paketBaru.getID() + " berhasil dibuat",
                "success", "all");
            break;
        }
        case 2: {
            menuKelolaRetur(headPaket, jumlahPaket);
            break;
        }
        case 3:
            if (jumlahPaket == 0) {
                cout << "\nBelum ada data pengiriman!\n";
            } else {
                cout << "\n+----------------------------------------------------------------------------+\n";
                cout << "|                         DAFTAR SEMUA PENGIRIMAN                            |\n";
                cout << "+----------------------------------------------------------------------------+\n";
                tampilSemuaPackageRekursif(headPaket, 1);
                cout << "+----------------------------------------------------------------------------+\n";
            }
            break;
        case 4: {
            string id;
            cout << "Masukkan ID Paket atau Nomor Resi: ";
            cin >> id;
            
            PackageNode* found = cariPackageRekursif(headPaket, id);
            if (found == nullptr) {
                PackageNode* temp = headPaket;
                while (temp != nullptr) {
                    if (temp->data.getNomorResi() == id) {
                        found = temp;
                        break;
                    }
                    temp = temp->next;
                }
            }
            
            if (found != nullptr) {
                found->data.tampilData();
            } else {
                cout << "\nPaket tidak ditemukan!\n";
            }
            break;
        }
        case 5: {
            pencarianAdvanced(headPaket);
            break;
        }
        case 6: {
            int pilihUser;
            do {
                cout << "\n+----------------------------------------------------------------------------+\n";
                cout << "|                   MANAJEMEN USER, KURIR & KENDARAAN                        |\n";
                cout << "+----------------------------------------------------------------------------+\n";
                cout << "| 1. Lihat Semua User                                                        |\n";
                cout << "| 2. Lihat Daftar Kurir                                                      |\n";
                cout << "| 3. Assign Paket ke Kurir                                                   |\n";
                cout << "| 4. Assign Kendaraan ke Kurir                                               |\n";
                cout << "| 5. Manajemen Kendaraan                                                     |\n";
                cout << "| 6. Kembali                                                                 |\n";
                cout << "+----------------------------------------------------------------------------+\n";
                cout << "Pilih menu: ";
                cin >> pilihUser;

                switch (pilihUser) {
                case 1:
                    lihatSemuaUser();
                    break;
                case 2:
                    tampilkanDataKurir();
                    break;
                case 3: {
                    if (jumlahPaket == 0) {
                        cout << "\nBelum ada data paket!\n";
                        break;
                    }
                    
                    string idPaket, namaKurir;
                    cout << "Masukkan ID Paket: ";
                    cin >> idPaket;
                    cout << "Masukkan Nama Kurir: ";
                    cin.ignore();
                    getline(cin, namaKurir);
                    
                    PackageNode* found = cariPackageRekursif(headPaket, idPaket);
                    if (found != nullptr) {
                        found->data.assignKurir(namaKurir);
                    } else {
                        cout << "\nPaket tidak ditemukan!\n";
                    }
                    break;
                }
                case 4: {
                    if (jumlahKendaraan == 0) {
                        cout << "\nBelum ada data kendaraan!\n";
                        break;
                    }

                    cout << "\n+----------------------------------------------------------------------------+\n";
                    cout << "|                         ASSIGN KENDARAAN KE KURIR                          |\n";
                    cout << "+----------------------------------------------------------------------------+\n";
                    tampilSemuaKendaraan(headKendaraan);

                    string plat, kurir;
                    cout << "Masukkan Nomor Plat: ";
                    cin.ignore();
                    getline(cin, plat);
                    cout << "Masukkan Nama Kurir: ";
                    getline(cin, kurir);

                    KendaraanNode* found = cariKendaraan(headKendaraan, plat);
                    if (found != nullptr) {
                        found->data.assignKurir(kurir);
                    } else {
                        cout << "\nKendaraan tidak ditemukan!\n";
                    }
                    break;
                }
                case 5: {
                    kelolaDataKendaraan(headKendaraan, jumlahKendaraan);
                    break;
                }
                case 6:
                    cout << "\nKembali ke menu utama...\n";
                    break;
                default:
                    cout << "\nPilihan tidak valid!\n";
                }
            } while (pilihUser != 6);
            break;
        }
        case 7: {
            kelolaDataCabang(headCabang, jumlahCabang);
            break;
        }
        case 8: {
            int pilihLaporan;
            do {
                cout << "\n+----------------------------------------------------------------------------+\n";
                cout << "|                             LAPORAN & STATISTIK                            |\n";
                cout << "+----------------------------------------------------------------------------+\n";
                cout << "| 1. Statistik Lengkap Sistem                                                |\n";
                cout << "| 2. Laporan Harian                                                          |\n";
                cout << "| 3. Laporan Bulanan                                                         |\n";
                cout << "| 4. Kembali                                                                 |\n";
                cout << "+----------------------------------------------------------------------------+\n";
                cout << "Pilih menu: ";
                cin >> pilihLaporan;

                switch (pilihLaporan) {
                case 1:
                    tampilkanStatistikLengkap(headPaket, jumlahPaket, headKendaraan, jumlahKendaraan, headReview);
                    break;
                case 2:
                    laporanHarianLengkap(headPaket, jumlahPaket);
                    break;
                case 3:
                    laporanBulanan(headPaket);
                    break;
                case 4:
                    cout << "\nKembali ke menu utama...\n";
                    break;
                default:
                    cout << "\nPilihan tidak valid!\n";
                }
            } while (pilihLaporan != 4);
            break;
        }
        case 9: {
            kalkulatorBiaya();
            break;
        }
        case 10: {
            cout << "\n+----------------------------------------------------------------------------+\n";
            cout << "|                          REVIEW & RATING                                   |\n";
            cout << "+----------------------------------------------------------------------------+\n";
            if (headReview == nullptr) {
                cout << "| Belum ada review dari customer!                                            |\n";
            } else {
                double rataRata = hitungRataRating(headReview);
                cout << "| Rata-rata Rating: " << setw(59) << left 
                     << (to_string(rataRata).substr(0, 3) + "/5 bintang") << "|\n";
                cout << "+----------------------------------------------------------------------------+\n";
                tampilSemuaReview(headReview);
            }
            cout << "+----------------------------------------------------------------------------+\n";
            break;
        }
        case 11: {
            notifikasiManager.tampilkanNotifikasi(user.getUsername());
            notifikasiManager.tandaiSudahDibaca(user.getUsername());
            break;
        }
        case 12: {
            int pilihExport;
            cout << "\n+----------------------------------------------------------------------------+\n";
            cout << "|                             EXPORT DATA                                    |\n";
            cout << "+----------------------------------------------------------------------------+\n";
            cout << "| 1. Export Data Paket (CSV)                                                 |\n";
            cout << "| 2. Kembali                                                                 |\n";
            cout << "+----------------------------------------------------------------------------+\n";
            cout << "Pilih: ";
            cin >> pilihExport;
            
            if (pilihExport == 1) {
                exportDataPaket(headPaket);
            }
            break;
        }
        case 13: {
            user.tampilProfil();
            break;
        }
        case 14: {
            demoHuffmanCompression();
            break;
        }
        case 15:
            cout << "\nLogout berhasil! Terima kasih, " << user.getNamaLengkap() << "!\n";
            return;

        default:
            cout << "\nPilihan tidak valid!\n";
        }
    } while (pilih != 15);
}

#endif
