#ifndef KURIR_H
#define KURIR_H

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <fstream>
#include "admin.h"

using namespace std;

// =====================================================================
// MANAJEMEN KURIR DAN ANTRIAN PENGIRIMAN
// =====================================================================
//
// STRUKTUR DATA SINGLE LINKED LIST:
//
// 1. DeliveryTask + DeliveryQueue:
//    - Struktur: packageId, penerima, alamat, kotaTujuan -> next
//    - Fungsi: Antrian pengiriman yang dikelola kurir
//    - Operasi: Enqueue, Dequeue, Find, Sort, Reverse
//
// 2. PriorityNode + PriorityList:
//    - Struktur: packageId, priority, reason -> next
//    - Fungsi: Daftar paket prioritas tinggi/mendesak
//    - Operasi: Add (sorted), Remove, Display
//
// 3. RiwayatPengantaranNode [BARU]:
//    - Struktur: packageId, status, waktu, catatan -> next
//    - Fungsi: Riwayat pengantaran kurir
//
// =====================================================================

// ==================== DELIVERY TASK QUEUE (SINGLE LINKED LIST) ====================
// Node untuk antrian pengiriman
class DeliveryTask {
public:
    string packageId;       // ID paket yang akan dikirim
    string penerima;        // Nama penerima
    string alamat;          // Alamat pengiriman
    string kotaTujuan;      // Kota tujuan
    string status;          // Status pengiriman saat ini
    double jarak;           // [BARU] Estimasi jarak pengiriman (km)
    DeliveryTask* next;     // Pointer ke tugas pengiriman berikutnya
    
    DeliveryTask(string id, string nama, string addr, string kota, double jr = 0) {
        packageId = id;
        penerima = nama;
        alamat = addr;
        kotaTujuan = kota;
        status = "Menunggu";
        jarak = jr;
        next = nullptr;
    }
};

// Queue untuk manajemen antrian pengiriman (Single Linked List)
class DeliveryQueue {
private:
    DeliveryTask* head;     // Pointer ke tugas pertama dalam antrian
    int count;
    
public:
    DeliveryQueue() : head(nullptr), count(0) {}
    
    ~DeliveryQueue() {
        clearQueue();
    }
    
    void enqueue(string packageId, string penerima, string alamat, string kotaTujuan, double jarak = 0) {
        DeliveryTask* newNode = new DeliveryTask(packageId, penerima, alamat, kotaTujuan, jarak);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            DeliveryTask* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        count++;
    }
    
    DeliveryTask* dequeue() {
        if (head == nullptr) return nullptr;
        
        DeliveryTask* temp = head;
        head = head->next;
        
        count--;
        return temp;
    }
    
    void displayQueue() {
        if (head == nullptr) {
            cout << "\n+----------------------------------------------------------------------------------+\n";
            cout << "|                       ANTRIAN PENGIRIMAN KOSONG                                  |\n";
            cout << "+----------------------------------------------------------------------------------+\n";
            return;
        }
        
        cout << "\n+----------------------------------------------------------------------------------+\n";
        cout << "|                     ANTRIAN PENGIRIMAN (" << setw(2) << count << " PAKET)                                |\n";
        cout << "|----------------------------------------------------------------------------------|\n";
        cout << "|  No   |  ID Paket    |      Penerima       |  Kota Tujuan   |      Status        |\n";
        cout << "|-------+--------------+---------------------+----------------+--------------------|\n";
        
        DeliveryTask* current = head;
        int pos = 1;
        while (current != nullptr) {
            cout << "| " << setw(5) << right << pos++ 
                 << " | " << setw(12) << left << current->packageId
                 << " | " << setw(19) << left << 
                    (current->penerima.length() > 19 ? current->penerima.substr(0, 16) + "..." : current->penerima)
                 << " | " << setw(14) << left << 
                    (current->kotaTujuan.length() > 14 ? current->kotaTujuan.substr(0, 11) + "..." : current->kotaTujuan)
                 << " | " << setw(18) << left << current->status
                 << " |\n";
            
            if (current->next != nullptr) {
                cout << "|-------+--------------+---------------------+----------------+--------------------|\n";
            }
            current = current->next;
        }
        cout << "+----------------------------------------------------------------------------------+\n";
    }
    
    // Find package by ID
    DeliveryTask* findPackage(string packageId) {
        DeliveryTask* current = head;
        while (current != nullptr) {
            if (current->packageId == packageId) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    // Remove specific package
    bool removePackage(string packageId) {
        DeliveryTask* current = head;
        DeliveryTask* prev = nullptr;
        
        while (current != nullptr) {
            if (current->packageId == packageId) {
                if (prev == nullptr) {
                    head = current->next;
                } else {
                    prev->next = current->next;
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
    
    // Update package status
    bool updateStatus(string packageId, string newStatus) {
        DeliveryTask* package = findPackage(packageId);
        if (package != nullptr) {
            package->status = newStatus;
            return true;
        }
        return false;
    }
    
    // Sort queue by city
    void sortByCity() {
        if (!head || !head->next) return;
        
        bool swapped;
        do {
            swapped = false;
            DeliveryTask* current = head;
            DeliveryTask* prev = nullptr;
            
            while (current->next != nullptr) {
                if (current->kotaTujuan > current->next->kotaTujuan) {
                    // Swap data instead of nodes
                    swap(current->packageId, current->next->packageId);
                    swap(current->penerima, current->next->penerima);
                    swap(current->alamat, current->next->alamat);
                    swap(current->kotaTujuan, current->next->kotaTujuan);
                    swap(current->status, current->next->status);
                    swap(current->jarak, current->next->jarak);
                    swapped = true;
                }
                prev = current;
                current = current->next;
            }
        } while (swapped);
    }
    
    // Sort queue by distance 
    void sortByDistance() {
        if (!head || !head->next) return;
        
        bool swapped;
        do {
            swapped = false;
            DeliveryTask* current = head;
            
            while (current->next != nullptr) {
                if (current->jarak > current->next->jarak) {
                    // Swap data
                    swap(current->packageId, current->next->packageId);
                    swap(current->penerima, current->next->penerima);
                    swap(current->alamat, current->next->alamat);
                    swap(current->kotaTujuan, current->next->kotaTujuan);
                    swap(current->status, current->next->status);
                    swap(current->jarak, current->next->jarak);
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);
    }
    
    // Reverse the queue
    void reverseQueue() {
        DeliveryTask* prev = nullptr;
        DeliveryTask* current = head;
        DeliveryTask* next = nullptr;
        
        while (current != nullptr) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        
        head = prev;
    }
    
    void clearQueue() {
        while (head != nullptr) {
            DeliveryTask* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }
    
    bool isEmpty() { return head == nullptr; }
    int getCount() { return count; }
    DeliveryTask* getFront() { return head; }
    
    // Hitung total jarak
    double getTotalJarak() {
        double total = 0;
        DeliveryTask* current = head;
        while (current != nullptr) {
            total += current->jarak;
            current = current->next;
        }
        return total;
    }
};

// ==================== PRIORITY DELIVERY LIST (SINGLE LINKED LIST) ====================
// Node untuk daftar paket prioritas
class PriorityNode {
public:
    string packageId;           // ID paket yang menjadi prioritas
    int priority;               // Tingkat prioritas: 1=Tinggi, 2=Sedang, 3=Rendah
    string reason;              // Alasan paket diprioritaskan
    PriorityNode* next;         // Pointer ke paket prioritas berikutnya

    
    PriorityNode(string id, int prio, string reasonText) {
        packageId = id;
        priority = prio;
        reason = reasonText;
        next = nullptr;
    }
};

class PriorityList {
private:
    PriorityNode* head;
    int count;
    
public:
    PriorityList() : head(nullptr), count(0) {}
    
    ~PriorityList() {
        clearList();
    }
    
    void addPriority(string packageId, int priority, string reason) {
        PriorityNode* newNode = new PriorityNode(packageId, priority, reason);
        
        // Insert based on priority (1 = highest)
        if (head == nullptr || head->priority > priority) {
            newNode->next = head;
            head = newNode;
        } else {
            PriorityNode* current = head;
            while (current->next != nullptr && current->next->priority <= priority) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
        count++;
    }
    
    void displayPriorities() {
        if (head == nullptr) {
            cout << "\n+----------------------------------------------------------------------------------+\n";
            cout << "|                         DAFTAR PRIORITAS KOSONG                                  |\n";
            cout << "+----------------------------------------------------------------------------------+\n";
            return;
        }
        
        cout << "\n+----------------------------------------------------------------------------------+\n";
        cout << "|                        DAFTAR PRIORITAS PENGIRIMAN                               |\n";
        cout << "|----------------------------------------------------------------------------------|\n";
        cout << "| Prio |  ID Paket    |                      Alasan                               |\n";
        cout << "|------+--------------+-----------------------------------------------------------|\n";
        
        PriorityNode* current = head;
        while (current != nullptr) {
            string priorityText;
            switch (current->priority) {
                case 1: priorityText = "Tinggi"; break;
                case 2: priorityText = "Sedang"; break;
                case 3: priorityText = "Rendah"; break;
                default: priorityText = "Unknown";
            }
            
            cout << "| " << setw(4) << left << priorityText
                 << " | " << setw(12) << left << current->packageId
                 << " | " << setw(57) << left << 
                    (current->reason.length() > 57 ? current->reason.substr(0, 54) + "..." : current->reason)
                 << " |\n";
            
            if (current->next != nullptr) {
                cout << "|------+--------------+-----------------------------------------------------------|\n";
            }
            current = current->next;
        }
        cout << "+----------------------------------------------------------------------------------+\n";
    }
    
    bool removePriority(string packageId) {
        PriorityNode* current = head;
        PriorityNode* prev = nullptr;
        
        while (current != nullptr) {
            if (current->packageId == packageId) {
                if (prev == nullptr) {
                    head = current->next;
                } else {
                    prev->next = current->next;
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
    
    PriorityNode* getHighestPriority() {
        return head;
    }
    
    void clearList() {
        while (head != nullptr) {
            PriorityNode* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }
    
    int getCount() { return count; }
    PriorityNode* getHead() { return head; }
};

// ==================== RIWAYAT PENGANTARAN ====================
struct RiwayatPengantaranNode {
    string packageId;
    string status;
    string waktu;
    string catatan;
    RiwayatPengantaranNode* next;
    
    RiwayatPengantaranNode(string id, string st, string wkt, string cat) 
        : packageId(id), status(st), waktu(wkt), catatan(cat), next(nullptr) {}
};

class RiwayatPengantaran {
private:
    RiwayatPengantaranNode* head;
    int count;
    
public:
    RiwayatPengantaran() : head(nullptr), count(0) {}
    
    ~RiwayatPengantaran() {
        RiwayatPengantaranNode* current = head;
        while (current != nullptr) {
            RiwayatPengantaranNode* next = current->next;
            delete current;
            current = next;
        }
    }
    
    void tambahRiwayat(string packageId, string status, string catatan = "") {
        time_t now = time(0);
        string waktu = ctime(&now);
        if (waktu.length() > 0) {
            waktu = waktu.substr(0, waktu.length() - 1);
        }
        
        RiwayatPengantaranNode* newNode = new RiwayatPengantaranNode(packageId, status, waktu, catatan);
        newNode->next = head;  // Tambah di depan (terbaru di atas)
        head = newNode;
        count++;
    }
    
    void tampilRiwayat() {
        if (head == nullptr) {
            cout << "\n+----------------------------------------------------------------------------------+\n";
            cout << "|                      BELUM ADA RIWAYAT PENGANTARAN                               |\n";
            cout << "+----------------------------------------------------------------------------------+\n";
            return;
        }
        
        cout << "\n+----------------------------------------------------------------------------------+\n";
        cout << "|                         RIWAYAT PENGANTARAN                                      |\n";
        cout << "|----------------------------------------------------------------------------------|\n";
        
        RiwayatPengantaranNode* current = head;
        int nomor = 1;
        while (current != nullptr && nomor <= 10) {  // Tampilkan 10 terbaru
            cout << "| " << setw(3) << nomor++ << ". " << setw(12) << current->packageId 
                 << " | " << setw(20) << current->status << " | " << current->waktu << " |\n";
            if (current->catatan != "") {
                cout << "|      Catatan: " << setw(63) << left << current->catatan << " |\n";
            }
            cout << "|----------------------------------------------------------------------------------|\n";
            current = current->next;
        }
        cout << "| Total riwayat: " << setw(62) << left << count << " |\n";
        cout << "+----------------------------------------------------------------------------------+\n";
    }
    
    int getCount() { return count; }
};

// Global instances
DeliveryQueue deliveryQueue;
PriorityList priorityList;
RiwayatPengantaran riwayatPengantaran;

// ==================== STATISTIK KURIR ====================
void tampilkanStatistikKurir(PackageNode* headPaket, const string& namaKurir) {
    cout << "\n+----------------------------------------------------------------------------------+\n";
    cout << "|                         STATISTIK PENGIRIMAN ANDA                                |\n";
    cout << "+----------------------------------------------------------------------------------+\n";
    
    int totalPaket = 0;
    int paketTerkirim = 0;
    int paketProses = 0;
    int paketGagal = 0;
    double totalBerat = 0;
    
    PackageNode* temp = headPaket;
    while (temp != nullptr) {
        if (temp->data.getKurirAssigned() == namaKurir) {
            totalPaket++;
            totalBerat += temp->data.getBerat();
            
            string status = temp->data.getStatusTerakhir();
            if (status.find("diterima") != string::npos || status.find("sampai") != string::npos) {
                paketTerkirim++;
            } else if (status.find("Gagal") != string::npos) {
                paketGagal++;
            } else {
                paketProses++;
            }
        }
        temp = temp->next;
    }
    
    double persentaseSukses = totalPaket > 0 ? (double)paketTerkirim / totalPaket * 100 : 0;
    
    cout << "| Total Paket Ditugaskan  : " << setw(52) << right << totalPaket << " paket |\n";
    cout << "| Paket Terkirim          : " << setw(52) << right << paketTerkirim << " paket |\n";
    cout << "| Paket Dalam Proses      : " << setw(52) << right << paketProses << " paket |\n";
    cout << "| Paket Gagal Kirim       : " << setw(52) << right << paketGagal << " paket |\n";
    cout << "| Total Berat Diangkut    : " << setw(52) << right << totalBerat << " kg    |\n";
    cout << "| Persentase Sukses       : " << setw(52) << right 
         << (to_string((int)persentaseSukses) + "%") << "       |\n";
    cout << "| Dalam Antrian           : " << setw(52) << right << deliveryQueue.getCount() << " paket |\n";
    cout << "| Prioritas Pending       : " << setw(52) << right << priorityList.getCount() << " paket |\n";
    cout << "+----------------------------------------------------------------------------------+\n";
}

// FUNGSI MENU KURIR DENGAN FOKUS SINGLE LINKED LIST
void menuKurir(PackageNode*& headPaket, User &user, ReviewNode*& headReview, int& jumlahReview) {
    int pilih;
    
    // Otomatis menambahkan paket yang ditugaskan ke kurir ke dalam antrian
    PackageNode* temp = headPaket;
    while (temp != nullptr) {
        if (temp->data.getKurirAssigned() == user.getNamaLengkap() && 
            deliveryQueue.findPackage(temp->data.getID()) == nullptr) {
            // Estimasi jarak random untuk demo
            double jarakEstimasi = (rand() % 50) + 1;
            deliveryQueue.enqueue(temp->data.getID(), 
                                temp->data.getPenerima(), 
                                temp->data.getPenerima(),
                                temp->data.getKotaTujuan(),
                                jarakEstimasi);
        }
        temp = temp->next;
    }
    
    do {
        // Tampilkan notifikasi
        int notifBelumDibaca = notifikasiManager.hitungBelumDibaca(user.getNamaLengkap());
        
        cout << "\n+----------------------------------------------------------------------------------+\n";
        cout << "|                      MENU KURIR (" << setw(25) << left << user.getUsername() << ")                      |\n";
        if (notifBelumDibaca > 0) {
            cout << "|                          [" << notifBelumDibaca << " notifikasi baru]                                     |\n";
        }
        cout << "+----------------------------------------------------------------------------------+\n";
        cout << "| 1. Tampilkan Paket Saya                                                          |\n";
        cout << "| 2. Update Status Paket                                                           |\n";
        cout << "| 3. Manajemen Antrian Pengiriman                                                  |\n";
        cout << "| 4. Manajemen Daftar Prioritas                                                    |\n";
        cout << "| 5. Statistik Pengiriman Saya                                                     |\n";
        cout << "| 6. Riwayat Pengantaran                                                           |\n";
        cout << "| 7. Notifikasi                                                                    |\n";
        cout << "| 8. Profil Saya                                                                   |\n";
        cout << "| 9. Logout                                                                        |\n";
        cout << "+----------------------------------------------------------------------------------+\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1: {
                bool found = false;
                cout << "\n+----------------------------------------------------------------------------------+\n";
                cout << "|                     PAKET YANG DITUGASKAN KE " << setw(25) << left << user.getNamaLengkap() << "           |\n";
                cout << "+----------------------------------------------------------------------------------+\n";
                
                PackageNode* tempPaket = headPaket;
                while (tempPaket != nullptr) {
                    if (tempPaket->data.getKurirAssigned() == user.getNamaLengkap()) {
                        tempPaket->data.tampilDataSingkat();
                        found = true;
                    }
                    tempPaket = tempPaket->next;
                }
                
                if (!found) {
                    cout << "\n+----------------------------------------------------------------------------------+\n";
                    cout << "|             Tidak ada paket yang ditugaskan kepada Anda!                         |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                }
                
                break;
            }

            case 2: {
                string id;
                cout << "\n+----------------------------------------------------------------------------------+\n";
                cout << "|                           UPDATE STATUS PAKET                                    |\n";
                cout << "+----------------------------------------------------------------------------------+\n";
                cout << "Masukkan ID Paket: ";
                cin >> id;
                
                PackageNode* foundPaket = cariPaketRekursif(headPaket, id);
                if (foundPaket != nullptr && foundPaket->data.getKurirAssigned() == user.getNamaLengkap()) {
                    string statusSebelum = foundPaket->data.getStatusTerakhir();
                    foundPaket->data.updateStatus();
                    string statusSesudah = foundPaket->data.getStatusTerakhir();
                    
                    // Tambah ke riwayat pengantaran
                    riwayatPengantaran.tambahRiwayat(id, statusSesudah, "Update oleh " + user.getNamaLengkap());
                    
                    // Jika paket sudah diterima, keluarkan dari antrian/prioritas saja
                    if (statusSesudah.find("diterima") != string::npos || 
                        statusSesudah.find("sampai") != string::npos) {
                        deliveryQueue.removePackage(id);
                        priorityList.removePriority(id);
                        paketQueue.removeById(id);
                    }
                    
                    // Update status di delivery queue
                    deliveryQueue.updateStatus(id, statusSesudah);
                    
                    cout << "\n+----------------------------------------------------------------------------------+\n";
                    cout << "|                    STATUS BERHASIL DIPERBARUI                                    |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                } else {
                    cout << "\n+----------------------------------------------------------------------------------+\n";
                    cout << "|         Paket tidak ditemukan atau bukan tanggung jawab Anda!                    |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                }
                break;
            }

            case 3: {
                int pilihAntrian;
                do {
                    cout << "\n+----------------------------------------------------------------------------------+\n";
                    cout << "|                MANAJEMEN ANTRIAN PENGIRIMAN                                      |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                    cout << "| 1. Tampilkan Antrian Pengiriman                                                  |\n";
                    cout << "| 2. Proses Paket Berikutnya                                                       |\n";
                    cout << "| 3. Cari Paket dalam Antrian                                                      |\n";
                    cout << "| 4. Hapus Paket dari Antrian                                                      |\n";
                    cout << "| 5. Urutkan berdasarkan Kota                                                      |\n";
                    cout << "| 6. Urutkan berdasarkan Jarak (Terdekat)                                          |\n";
                    cout << "| 7. Balik Urutan Antrian                                                          |\n";
                    cout << "| 8. Total Paket dalam Antrian                                                     |\n";
                    cout << "| 9. Kembali                                                                       |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                    cout << "Pilih: ";
                    cin >> pilihAntrian;
                    
                    switch (pilihAntrian) {
                        case 1:
                            deliveryQueue.displayQueue();
                            break;
                        case 2: {
                            DeliveryTask* processed = deliveryQueue.dequeue();
                            if (processed != nullptr) {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                      PAKET BERHASIL DIPROSES                                     |\n";
                                cout << "|----------------------------------------------------------------------------------|\n";
                                cout << "| ID Paket    : " << setw(64) << left << processed->packageId << "|\n";
                                cout << "| Penerima    : " << setw(64) << left << processed->penerima << "|\n";
                                cout << "| Kota Tujuan : " << setw(64) << left << processed->kotaTujuan << "|\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                                
                                riwayatPengantaran.tambahRiwayat(processed->packageId, "Diproses dari antrian", "");
                                delete processed;
                            } else {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                      Tidak ada paket dalam antrian!                              |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            }
                            break;
                        }
                        case 3: {
                            string searchId;
                            cout << "\nMasukkan ID Paket yang dicari: ";
                            cin >> searchId;
                            DeliveryTask* found = deliveryQueue.findPackage(searchId);
                            if (found != nullptr) {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                          PAKET DITEMUKAN                                         |\n";
                                cout << "|----------------------------------------------------------------------------------|\n";
                                cout << "| ID Paket    : " << setw(64) << left << found->packageId << "|\n";
                                cout << "| Penerima    : " << setw(64) << left << found->penerima << "|\n";
                                cout << "| Alamat      : " << setw(64) << left << found->alamat << "|\n";
                                cout << "| Kota Tujuan : " << setw(64) << left << found->kotaTujuan << "|\n";
                                cout << "| Status      : " << setw(64) << left << found->status << "|\n";
                                cout << "| Jarak       : " << setw(64) << left << (to_string((int)found->jarak) + " km") << "|\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            } else {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                      Paket tidak ditemukan dalam antrian!                        |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            }
                            break;
                        }
                        case 4: {
                            string removeId;
                            cout << "\nMasukkan ID Paket yang akan dihapus: ";
                            cin >> removeId;
                            if (deliveryQueue.removePackage(removeId)) {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                    Paket berhasil dihapus dari antrian!                          |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            } else {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                    Paket tidak ditemukan dalam antrian!                          |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            }
                            break;
                        }
                        case 5:
                            deliveryQueue.sortByCity();
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "|                    Antrian berhasil diurutkan berdasarkan kota!                  |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                            deliveryQueue.displayQueue();
                            break;
                        case 6:
                            deliveryQueue.sortByDistance();
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "|                    Antrian berhasil diurutkan berdasarkan jarak!                 |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                            deliveryQueue.displayQueue();
                            break;
                        case 7:
                            deliveryQueue.reverseQueue();
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "|                    Urutan antrian berhasil dibalik!                              |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                            deliveryQueue.displayQueue();
                            break;
                        case 8:
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "| Total Paket dalam Antrian : " << setw(45) << left << deliveryQueue.getCount() << "    |\n";
                            cout << "| Total Estimasi Jarak      : " << setw(45) << left 
                                 << (to_string((int)deliveryQueue.getTotalJarak()) + " km") << "    |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                            break;
                        case 9:
                            break;
                        default:
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "|                          Pilihan tidak valid!                                    |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                    }
                } while (pilihAntrian != 9);
                break;
            }

            case 4: {
                int pilihPrioritas;
                do {
                    cout << "\n+----------------------------------------------------------------------------------+\n";
                    cout << "|               MANAJEMEN DAFTAR PRIORITAS                                         |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                    cout << "| 1. Tampilkan Daftar Prioritas                                                    |\n";
                    cout << "| 2. Tambah Paket Prioritas                                                        |\n";
                    cout << "| 3. Hapus Paket dari Daftar Prioritas                                             |\n";
                    cout << "| 4. Proses Prioritas Tertinggi                                                    |\n";
                    cout << "| 5. Total Paket Prioritas                                                         |\n";
                    cout << "| 6. Kembali                                                                       |\n";
                    cout << "+----------------------------------------------------------------------------------+\n";
                    cout << "Pilih: ";
                    cin >> pilihPrioritas;
                    
                    switch (pilihPrioritas) {
                        case 1:
                            priorityList.displayPriorities();
                            break;
                        case 2: {
                            string id, reason;
                            int priority;
                            cout << "\nMasukkan ID Paket: ";
                            cin >> id;
                            cout << "Masukkan Prioritas (1=Tinggi, 2=Sedang, 3=Rendah): ";
                            cin >> priority;
                            cin.ignore();
                            cout << "Masukkan Alasan Prioritas: ";
                            getline(cin, reason);
                            
                            priorityList.addPriority(id, priority, reason);
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "|                     PAKET PRIORITAS BERHASIL DITAMBAHKAN                         |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                            break;
                        }
                        case 3: {
                            string removeId;
                            cout << "\nMasukkan ID Paket yang akan dihapus: ";
                            cin >> removeId;
                            if (priorityList.removePriority(removeId)) {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|               Paket berhasil dihapus dari daftar prioritas!                      |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            } else {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|               Paket tidak ditemukan dalam daftar prioritas!                      |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            }
                            break;
                        }
                        case 4: {
                            PriorityNode* highest = priorityList.getHighestPriority();
                            if (highest != nullptr) {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                    PROSES PAKET PRIORITAS TERTINGGI                              |\n";
                                cout << "|----------------------------------------------------------------------------------|\n";
                                cout << "| ID Paket : " << setw(66) << left << highest->packageId << "|\n";
                                cout << "| Prioritas: " << setw(66) << left << highest->priority << "|\n";
                                cout << "| Alasan   : " << setw(66) << left << highest->reason << "|\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                                
                                riwayatPengantaran.tambahRiwayat(highest->packageId, "Diproses sebagai prioritas", highest->reason);
                                priorityList.removePriority(highest->packageId);
                            } else {
                                cout << "\n+----------------------------------------------------------------------------------+\n";
                                cout << "|                      Tidak ada paket prioritas!                                  |\n";
                                cout << "+----------------------------------------------------------------------------------+\n";
                            }
                            break;
                        }
                        case 5:
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "| Total Paket Prioritas: " << setw(54) << left << priorityList.getCount() << "|\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                            break;
                        case 6:
                            break;
                        default:
                            cout << "\n+----------------------------------------------------------------------------------+\n";
                            cout << "|                          Pilihan tidak valid!                                    |\n";
                            cout << "+----------------------------------------------------------------------------------+\n";
                    }
                } while (pilihPrioritas != 6);
                break;
            }
            
            case 5:
                tampilkanStatistikKurir(headPaket, user.getNamaLengkap());
                break;
                
            case 6:
                riwayatPengantaran.tampilRiwayat();
                break;
                
            case 7:
                notifikasiManager.tampilkanNotifikasi(user.getNamaLengkap());
                notifikasiManager.tandaiSudahDibaca(user.getNamaLengkap());
                break;

            case 8:
                user.tampilProfil();
                break;

            case 9: {
                string logoutMsg = "Kurir " + user.getNamaLengkap() + " (" + user.getUsername() + ") logout dari sistem";
                cout << "\n+----------------------------------------------------------------------------------+\n";
                cout << "|    Logout berhasil! Terima kasih, " << setw(34) << left << user.getNamaLengkap() << "             |\n";
                cout << "+----------------------------------------------------------------------------------+\n";
                return;
            }

            default:
                cout << "\n+----------------------------------------------------------------------------------+\n";
                cout << "|                          Pilihan tidak valid!                                    |\n";
                cout << "+----------------------------------------------------------------------------------+\n";
        }
    } while (pilih != 9);
}

#endif
