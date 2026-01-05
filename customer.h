#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include "admin.h"

using namespace std;

// =====================================================================
// PORTAL CUSTOMER - PELACAKAN DAN RIWAYAT PENGIRIMAN
// =====================================================================
//
// Single Linked List Structures:
// - Semua menu customer menggunakan PackageNode (dari admin.h)
// - Pencarian dan navigasi paket menggunakan struktur single linked list
//
// FITUR BARU:
// - Estimasi biaya pengiriman
// - Rating & Review pengiriman
// - Notifikasi status paket
// - Riwayat pengiriman lengkap
//
// =====================================================================

// FUNGSI MENU CUSTOMER
void menuCustomer(PackageNode* headPaket, User &user, ReviewNode*& headReview, int& jumlahReview) {
    int pilih;
    
    do {
        // Tampilkan notifikasi
        int notifBelumDibaca = notifikasiManager.hitungBelumDibaca(user.getUsername());
        
        cout << "\n+------------------------------------------------------------------------------+\n";
        cout << "|                       MENU CUSTOMER (" << setw(25) << left << user.getUsername() << ")              |\n";
        if (notifBelumDibaca > 0) {
            cout << "|                          [" << notifBelumDibaca << " notifikasi baru]                                |\n";
        }
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "| 1. Lacak Pengiriman Saya                                                     |\n";
        cout << "| 2. Tampilkan Semua Pengiriman Saya                                           |\n";
        cout << "| 3. Estimasi Biaya Pengiriman                                                 |\n";
        cout << "| 4. Berikan Rating & Review                                                   |\n";
        cout << "| 5. Lihat Review Saya                                                         |\n";
        cout << "| 6. Notifikasi                                                                |\n";
        cout << "| 7. Statistik Pengiriman Saya                                                 |\n";
        cout << "| 8. Profil Saya                                                               |\n";
        cout << "| 9. Logout                                                                    |\n";
        cout << "+------------------------------------------------------------------------------+\n";
        cout << "Pilih menu: ";
        cin >> pilih;

        switch (pilih) {
            case 1: {
                string id;
                cout << "Masukkan ID Paket atau Nomor Resi: ";
                cin >> id;
                
                // Cari berdasarkan ID
                PackageNode* foundNode = cariPaketRekursif(headPaket, id);
                
                // Jika tidak ditemukan, cari berdasarkan nomor resi
                if (foundNode == nullptr) {
                    foundNode = headPaket;
                    while (foundNode != nullptr) {
                        if (foundNode->data.getNomorResi() == id) {
                            break;
                        }
                        foundNode = foundNode->next;
                    }
                }
                
                if (foundNode != nullptr && 
                    (foundNode->data.getPenerima() == user.getUsername() || 
                     foundNode->data.getPengirim() == user.getUsername() ||
                     foundNode->data.getPenerima() == user.getNamaLengkap() ||
                     foundNode->data.getPengirim() == user.getNamaLengkap())) {
                    foundNode->data.tampilData();
                } else {
                    cout << "\n Paket tidak ditemukan atau bukan milik Anda!\n";
                }
                break;
            }

            case 2: {
                bool found = false;
                int totalPaket = 0;
                double totalBiaya = 0;
                
                cout << "\n+------------------------------------------------------------------------------+\n";
                cout << "|                         PENGIRIMAN MILIK " << setw(25) << left << user.getUsername() << " |\n";
                cout << "+------------------------------------------------------------------------------+\n";
                
                PackageNode* temp = headPaket;
                while (temp != nullptr) {
                    if (temp->data.getPenerima() == user.getUsername() || 
                        temp->data.getPengirim() == user.getUsername() ||
                        temp->data.getPenerima() == user.getNamaLengkap() ||
                        temp->data.getPengirim() == user.getNamaLengkap()) {
                        temp->data.tampilDataSingkat();
                        found = true;
                        totalPaket++;
                        totalBiaya += temp->data.getBiaya();
                    }
                    temp = temp->next;
                }
                
                if (!found) {
                    cout << "|                      Tidak ada paket yang ditemukan!                         |\n";
                    cout << "+------------------------------------------------------------------------------+\n";
                } else {
                    cout << "+------------------------------------------------------------------------------+\n";
                    cout << "| Total Paket: " << setw(4) << totalPaket 
                         << " | Total Biaya: Rp " << setw(40) << left << (int)totalBiaya << "|\n";
                    cout << "+------------------------------------------------------------------------------+\n";
                }
                
                break;
            }
            
            case 3: {
                // Kalkulator estimasi biaya
                kalkulatorBiaya();
                break;
            }
            
            case 4: {
                // Rating & Review
                cout << "\n+------------------------------------------------------------------------------+\n";
                cout << "|                        BERIKAN RATING & REVIEW                               |\n";
                cout << "+------------------------------------------------------------------------------+\n";
                
                // Tampilkan paket yang bisa direview (sudah diterima)
                cout << "Paket yang dapat direview (status: diterima):\n";
                cout << "+------------------------------------------------------------------------------+\n";
                
                PackageNode* temp = headPaket;
                bool adaPaket = false;
                while (temp != nullptr) {
                    string status = temp->data.getStatusTerakhir();
                    if ((temp->data.getPenerima() == user.getUsername() ||
                         temp->data.getPenerima() == user.getNamaLengkap()) &&
                        (status.find("diterima") != string::npos) &&
                        !temp->data.isSudahDirating()) {
                        cout << "ID: " << temp->data.getID() 
                             << " | Dari: " << temp->data.getPengirim()
                             << " | Kurir: " << temp->data.getKurirAssigned() << endl;
                        adaPaket = true;
                    }
                    temp = temp->next;
                }
                
                if (!adaPaket) {
                    cout << "Tidak ada paket yang dapat direview saat ini.\n";
                    cout << "(Paket harus sudah diterima dan belum pernah direview)\n";
                    break;
                }
                
                cout << "+------------------------------------------------------------------------------+\n";
                
                string idPaket;
                cout << "Masukkan ID Paket yang akan direview: ";
                cin >> idPaket;
                
                PackageNode* foundPaket = cariPaketRekursif(headPaket, idPaket);
                if (foundPaket != nullptr && 
                    (foundPaket->data.getPenerima() == user.getUsername() ||
                     foundPaket->data.getPenerima() == user.getNamaLengkap()) &&
                    !foundPaket->data.isSudahDirating()) {
                    
                    Review reviewBaru;
                    reviewBaru.inputData(idPaket, user.getUsername());
                    tambahReview(headReview, jumlahReview, reviewBaru);
                    foundPaket->data.setSudahDirating(true);
                    
                    // Kirim notifikasi ke kurir
                    notifikasiManager.tambahNotifikasi(
                        "Anda mendapat review baru untuk paket " + idPaket,
                        "info", foundPaket->data.getKurirAssigned());
                    
                } else {
                    cout << "\nPaket tidak dapat direview!\n";
                }
                break;
            }
            
            case 5: {
                // Lihat review saya
                cout << "\n+------------------------------------------------------------------------------+\n";
                cout << "|                           REVIEW SAYA                                        |\n";
                cout << "+------------------------------------------------------------------------------+\n";
                
                ReviewNode* temp = headReview;
                bool ada = false;
                while (temp != nullptr) {
                    if (temp->data.getUsername() == user.getUsername()) {
                        temp->data.tampilData();
                        ada = true;
                    }
                    temp = temp->next;
                }
                
                if (!ada) {
                    cout << "| Anda belum memberikan review apapun.                                         |\n";
                    cout << "+------------------------------------------------------------------------------+\n";
                }
                break;
            }
            
            case 6: {
                // Notifikasi
                notifikasiManager.tampilkanNotifikasi(user.getUsername());
                notifikasiManager.tandaiSudahDibaca(user.getUsername());
                break;
            }
            
            case 7: {
                // Statistik pengiriman customer
                cout << "\n+------------------------------------------------------------------------------+\n";
                cout << "|                      STATISTIK PENGIRIMAN SAYA                               |\n";
                cout << "+------------------------------------------------------------------------------+\n";
                
                int totalPaket = 0;
                int paketDikirim = 0;  // Sebagai pengirim
                int paketDiterima = 0; // Sebagai penerima
                int paketSampai = 0;
                int paketProses = 0;
                double totalBiaya = 0;
                
                PackageNode* temp = headPaket;
                while (temp != nullptr) {
                    bool milikUser = false;
                    
                    if (temp->data.getPengirim() == user.getUsername() ||
                        temp->data.getPengirim() == user.getNamaLengkap()) {
                        paketDikirim++;
                        milikUser = true;
                    }
                    
                    if (temp->data.getPenerima() == user.getUsername() ||
                        temp->data.getPenerima() == user.getNamaLengkap()) {
                        paketDiterima++;
                        milikUser = true;
                    }
                    
                    if (milikUser) {
                        totalPaket++;
                        totalBiaya += temp->data.getBiaya();
                        
                        string status = temp->data.getStatusTerakhir();
                        if (status.find("diterima") != string::npos || 
                            status.find("sampai") != string::npos) {
                            paketSampai++;
                        } else {
                            paketProses++;
                        }
                    }
                    
                    temp = temp->next;
                }
                
                cout << "| Total Paket Terkait     : " << setw(50) << right << totalPaket << " paket |\n";
                cout << "| Sebagai Pengirim        : " << setw(50) << right << paketDikirim << " paket |\n";
                cout << "| Sebagai Penerima        : " << setw(50) << right << paketDiterima << " paket |\n";
                cout << "| Paket Sampai/Diterima   : " << setw(50) << right << paketSampai << " paket |\n";
                cout << "| Paket Dalam Proses      : " << setw(50) << right << paketProses << " paket |\n";
                cout << "| Total Biaya Pengiriman  : " << setw(44) << right << "Rp " << (int)totalBiaya << "       |\n";
                cout << "+------------------------------------------------------------------------------+\n";
                break;
            }

            case 8:
                user.tampilProfil();
                break;

            case 9:
                cout << "\n Logout berhasil! Terima kasih, " << user.getNamaLengkap() << "!\n";
                break;

            default:
                cout << "\n Pilihan tidak valid!\n";
        }
    } while (pilih != 9);
}

#endif
