#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Item {
    string namaItem;
    int jumlah;
    string tipe;
    Item* next;
};

class GameInventory {
private:
    Item* head;
    const int JUMLAH_AWAL = 49; 
    const int POSISI_SISIP = 10; 

public:
    GameInventory() {
        head = nullptr;
    }

    ~GameInventory() {
        while (head != nullptr) {
            Item* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void tampilkanHeader() {
        cout << "\n";
        cout << "╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << "║                    GAME INVENTORY MANAGEMENT                         ║\n";
        cout << "║              [ Muhamad Naufal Adi Brata - 049 ]                      ║\n";
        cout << "╠══════════════════════════════════════════════════════════════════════╣\n";
        cout << "║ 1. Tambah Item Baru                                                  ║\n";
        cout << "║ 2. Sisipkan Item                                                     ║\n";
        cout << "║ 3. Hapus Item Terakhir                                               ║\n";
        cout << "║ 4. Gunakan Item                                                      ║\n";
        cout << "║ 5. Tampilkan Inventory                                               ║\n";
        cout << "║ 0. Keluar                                                            ║\n";
        cout << "╚══════════════════════════════════════════════════════════════════════╝\n";
        cout << "Pilih menu: ";
    }

    void tambahItemBaru() {
        Item* newItem = new Item;
        
        cout << "\n=== TAMBAH ITEM BARU ===\n";
        cout << "Nama Item: ";
        cin.ignore();
        getline(cin, newItem->namaItem);
        
        cout << "Tipe Item (Sword/Potion/Armor/etc): ";
        getline(cin, newItem->tipe);
        
        newItem->jumlah = JUMLAH_AWAL; 
        newItem->next = nullptr;

        if (head == nullptr) {
            head = newItem;
        } else {
            Item* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newItem;
        }

        cout << " Item '" << newItem->namaItem << "' berhasil ditambahkan dengan jumlah " << JUMLAH_AWAL << "!\n";
    }

    void sisipkanItem() {
        if (hitungJumlahNode() < POSISI_SISIP - 1) {
            cout << "\n Inventory belum memiliki cukup item untuk menyisip di posisi " << POSISI_SISIP << "!\n";
            cout << "   Minimal harus ada " << (POSISI_SISIP - 1) << " item terlebih dahulu.\n";
            return;
        }

        Item* newItem = new Item;
        
        cout << "\n=== SISIPKAN ITEM (Posisi " << POSISI_SISIP << ") ===\n";
        cout << "Nama Item: ";
        cin.ignore();
        getline(cin, newItem->namaItem);
        
        cout << "Tipe Item (Sword/Potion/Armor/etc): ";
        getline(cin, newItem->tipe);
        
        newItem->jumlah = JUMLAH_AWAL;

        if (POSISI_SISIP == 1) {
            newItem->next = head;
            head = newItem;
        } else {
            Item* current = head;
            for (int i = 1; i < POSISI_SISIP - 1; i++) {
                current = current->next;
            }
            newItem->next = current->next;
            current->next = newItem;
        }

        cout << " Item '" << newItem->namaItem << "' berhasil disisipkan di posisi " << POSISI_SISIP << "!\n";
    }

    void hapusItemTerakhir() {
        if (head == nullptr) {
            cout << "\n Inventory kosong! Tidak ada item untuk dihapus.\n";
            return;
        }

        if (head->next == nullptr) {
            cout << "\n  Item '" << head->namaItem << "' berhasil dihapus dari inventory!\n";
            delete head;
            head = nullptr;
            return;
        }

        Item* current = head;
        while (current->next->next != nullptr) {
            current = current->next;
        }

        cout << "\n  Item '" << current->next->namaItem << "' berhasil dihapus dari inventory!\n";
        delete current->next;
        current->next = nullptr;
    }

    void gunakanItem() {
        if (head == nullptr) {
            cout << "\n Inventory kosong! Tidak ada item yang bisa digunakan.\n";
            return;
        }

        string namaItem;
        cout << "\n=== GUNAKAN ITEM ===\n";
        cout << "Masukkan nama item yang ingin digunakan: ";
        cin.ignore();
        getline(cin, namaItem);

        if (head->namaItem == namaItem) {
            head->jumlah--;
            cout << " Menggunakan '" << namaItem << "'! Sisa: " << head->jumlah << "\n";
            
            if (head->jumlah == 0) {
                cout << "  Item '" << namaItem << "' telah habis dan dihapus dari inventory!\n";
                Item* temp = head;
                head = head->next;
                delete temp;
            }
            return;
        }

        Item* current = head;
        while (current->next != nullptr) {
            if (current->next->namaItem == namaItem) {
                current->next->jumlah--;
                cout << " Menggunakan '" << namaItem << "'! Sisa: " << current->next->jumlah << "\n";
                
                if (current->next->jumlah == 0) {
                    cout << "  Item '" << namaItem << "' telah habis dan dihapus dari inventory!\n";
                    Item* temp = current->next;
                    current->next = current->next->next;
                    delete temp;
                }
                return;
            }
            current = current->next;
        }

        cout << " Item '" << namaItem << "' tidak ditemukan dalam inventory!\n";
    }

    void tampilkanInventory() {
        if (head == nullptr) {
            cout << "\n Inventory kosong!\n";
            return;
        }

        cout << "\n╔══════════════════════════════════════════════════════════════════════╗\n";
        cout << "║                           INVENTORY ITEMS                            ║\n";
        cout << "╠══════════════════════════════════════════════════════════════════════╣\n";
        cout << "║ No. │ Nama Item              │ Tipe           │ Jumlah           ║\n";
        cout << "╠═════┼════════════════════════┼════════════════┼══════════════════╣\n";

        Item* current = head;
        int no = 1;
        while (current != nullptr) {
            cout << "║ " << setw(3) << no << " │ " 
                << setw(22) << left << current->namaItem << " │ "
                << setw(14) << left << current->tipe << " │ "
                << setw(16) << right << current->jumlah << " ║\n";
            current = current->next;
            no++;
        }
        
        cout << "╚═════╧════════════════════════╧════════════════╧══════════════════╝\n";
        cout << "Total items: " << (no - 1) << "\n";
    }

private:
    int hitungJumlahNode() {
        int count = 0;
        Item* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }
};

int main() {
    GameInventory inventory;
    int pilihan;

    cout << " Selamat datang di Game Inventory Management System!\n";
    cout << "     Personalisasi berdasarkan NIM 049:\n";
    cout << "     • Jumlah item awal: 49\n";
    cout << "     • Posisi sisip item: 10\n";

    do {
        inventory.tampilkanHeader();
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                inventory.tambahItemBaru();
                break;
            case 2:
                inventory.sisipkanItem();
                break;
            case 3:
                inventory.hapusItemTerakhir();
                break;
            case 4:
                inventory.gunakanItem();
                break;
            case 5:
                inventory.tampilkanInventory();
                break;
            case 0:
                cout << "\n Terima kasih telah menggunakan Game Inventory Management!\n";
                cout << "   Sampai jumpa, " << "Muhamad Naufal Adi Brata" << "!\n";
                break;
            default:
                cout << "\n Pilihan tidak valid! Silakan pilih menu yang tersedia.\n";
        }

        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
        }

    } while (pilihan != 0);

    return 0;
}