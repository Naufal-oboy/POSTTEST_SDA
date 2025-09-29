#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Item {
    int id;               
    string namaItem;
    int jumlah;
    string tipe;
    Item* next;
    Item* prev; 
};

const int JUMLAH_AWAL = 49;
const int POSISI_SISIP = 10;

Item* head = nullptr;
Item* tail = nullptr; 
int autoIncrementID = 1;   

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
    cout << "║ 5. Tampilkan Inventory (Depan → Belakang)                            ║\n";
    cout << "║ 6. Tampilkan Inventory (Belakang → Depan)                            ║\n"; 
    cout << "║ 7. Cari Item (berdasarkan ID / Nama)                                 ║\n"; 
    cout << "║ 0. Keluar                                                            ║\n";
    cout << "╚══════════════════════════════════════════════════════════════════════╝\n";
    cout << "Pilih menu: ";
}

int hitungJumlahNode() {
    int count = 0;
    Item* current = head;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

void tambahItemBaru() {
    Item* newItem = new Item;
    newItem->id = autoIncrementID++;
    cout << "\n=== TAMBAH ITEM BARU ===\n";
    cout << "Nama Item: ";
    cin.ignore();
    getline(cin, newItem->namaItem);

    cout << "Tipe Item (Sword/Potion/Armor/etc): ";
    getline(cin, newItem->tipe);

    newItem->jumlah = JUMLAH_AWAL;
    newItem->next = nullptr;
    newItem->prev = nullptr;

    if (head == nullptr) {
        head = tail = newItem;
    } else {
        tail->next = newItem;
        newItem->prev = tail;
        tail = newItem;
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
    newItem->id = autoIncrementID++;
    cout << "\n=== SISIPKAN ITEM (Posisi " << POSISI_SISIP << ") ===\n";
    cout << "Nama Item: ";
    cin.ignore();
    getline(cin, newItem->namaItem);

    cout << "Tipe Item (Sword/Potion/Armor/etc): ";
    getline(cin, newItem->tipe);

    newItem->jumlah = JUMLAH_AWAL;
    newItem->next = nullptr;
    newItem->prev = nullptr;

    if (POSISI_SISIP == 1) {
        newItem->next = head;
        if (head) head->prev = newItem;
        head = newItem;
        if (tail == nullptr) tail = newItem;
    } else {
        Item* current = head;
        for (int i = 1; i < POSISI_SISIP - 1; i++) {
            current = current->next;
        }
        newItem->next = current->next;
        newItem->prev = current;
        if (current->next) current->next->prev = newItem;
        current->next = newItem;
        if (newItem->next == nullptr) tail = newItem;
    }

    cout << " Item '" << newItem->namaItem << "' berhasil disisipkan di posisi " << POSISI_SISIP << "!\n";
}

void hapusItemTerakhir() {
    if (tail == nullptr) {
        cout << "\n Inventory kosong! Tidak ada item untuk dihapus.\n";
        return;
    }

    cout << "\n  Item '" << tail->namaItem << "' berhasil dihapus dari inventory!\n";
    Item* temp = tail;
    if (tail->prev) {
        tail = tail->prev;
        tail->next = nullptr;
    } else {
        head = tail = nullptr;
    }
    delete temp;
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

    Item* current = head;
    while (current != nullptr) {
        if (current->namaItem == namaItem) {
            current->jumlah--;
            cout << " Menggunakan '" << namaItem << "'! Sisa: " << current->jumlah << "\n";

            if (current->jumlah == 0) {
                cout << "  Item '" << namaItem << "' telah habis dan dihapus dari inventory!\n";
                if (current->prev) current->prev->next = current->next;
                else head = current->next;
                if (current->next) current->next->prev = current->prev;
                else tail = current->prev;
                delete current;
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
    cout << "║ No. │ ID │ Nama Item              │ Tipe           │ Jumlah           ║\n";
    cout << "╠═════┼════┼════════════════════════┼════════════════┼══════════════════╣\n";

    Item* current = head;
    int no = 1;
    while (current != nullptr) {
        cout << "║ " << setw(3) << no << " │ "
            << setw(2) << current->id << " │ "
            << setw(22) << left << current->namaItem << " │ "
            << setw(14) << left << current->tipe << " │ "
            << setw(16) << right << current->jumlah << " ║\n";
        current = current->next;
        no++;
    }

    cout << "╚═════╧════╧════════════════════════╧════════════════╧══════════════════╝\n";
    cout << "Total items: " << (no - 1) << "\n";
}


void tampilkanInventoryBelakang() {
    if (tail == nullptr) {
        cout << "\n Inventory kosong!\n";
        return;
    }

    cout << "\n╔══════════════════════════════════════════════════════════════════════╗\n";
    cout << "║                 INVENTORY ITEMS (Belakang → Depan)                   ║\n";
    cout << "╠══════════════════════════════════════════════════════════════════════╣\n";
    cout << "║ No. │ ID │ Nama Item              │ Tipe           │ Jumlah           ║\n";
    cout << "╠═════┼════┼════════════════════════┼════════════════┼══════════════════╣\n";

    Item* current = tail;
    int no = 1;
    while (current != nullptr) {
        cout << "║ " << setw(3) << no << " │ "
            << setw(2) << current->id << " │ "
            << setw(22) << left << current->namaItem << " │ "
            << setw(14) << left << current->tipe << " │ "
            << setw(16) << right << current->jumlah << " ║\n";
        current = current->prev;
        no++;
    }

    cout << "╚═════╧════╧════════════════════════╧════════════════╧══════════════════╝\n";
    cout << "Total items: " << (no - 1) << "\n";
}

void cariItem() {
    if (head == nullptr) {
        cout << "\n Inventory kosong! Tidak ada item yang bisa dicari.\n";
        return;
    }

    cout << "\n=== CARI ITEM ===\n";
    cout << "Cari berdasarkan:\n";
    cout << "1. ID\n";
    cout << "2. Nama\n";
    cout << "Pilihan: ";
    int opsi;
    cin >> opsi;

    Item* current = head;
    bool ditemukan = false;

    if (opsi == 1) {
        int idCari;
        cout << "Masukkan ID: ";
        cin >> idCari;

        while (current != nullptr) {
            if (current->id == idCari) {
                cout << "\n>>> ITEM DITEMUKAN <<<\n";
                cout << "ID     : " << current->id << "\n";
                cout << "Nama   : " << current->namaItem << "\n";
                cout << "Tipe   : " << current->tipe << "\n";
                cout << "Jumlah : " << current->jumlah << "\n";
                ditemukan = true;
                break;
            }
            current = current->next;
        }
    } else if (opsi == 2) {
        string namaCari;
        cin.ignore();
        cout << "Masukkan Nama: ";
        getline(cin, namaCari);

        while (current != nullptr) {
            if (current->namaItem == namaCari) {
                cout << "\n>>> ITEM DITEMUKAN <<<\n";
                cout << "ID     : " << current->id << "\n";
                cout << "Nama   : " << current->namaItem << "\n";
                cout << "Tipe   : " << current->tipe << "\n";
                cout << "Jumlah : " << current->jumlah << "\n";
                ditemukan = true;
                break;
            }
            current = current->next;
        }
    } else {
        cout << "Pilihan tidak valid!\n";
        return;
    }

    if (!ditemukan) {
        cout << " Item tidak ditemukan!\n";
    }
}

void hapusSemuaItem() {
    Item* current = head;
    while (current != nullptr) {
        Item* temp = current;
        current = current->next;
        delete temp;
    }
    head = tail = nullptr;
}

int main() {
    int pilihan;

    cout << " Selamat datang di Game Inventory Management System!\n";
    cout << "     Personalisasi berdasarkan NIM 049:\n";
    cout << "     • Jumlah item awal: 49\n";
    cout << "     • Posisi sisip item: 10\n";

    do {
        tampilkanHeader();
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tambahItemBaru();
                break;
            case 2:
                sisipkanItem();
                break;
            case 3:
                hapusItemTerakhir();
                break;
            case 4:
                gunakanItem();
                break;
            case 5:
                tampilkanInventory();
                break;
            case 6:
                tampilkanInventoryBelakang();
                break;
            case 7:
                cariItem();
                break;
            case 0:
                cout << "\n Terima kasih telah menggunakan Game Inventory Management!\n";
                cout << "   Sampai jumpa, " << "Muhamad Naufal Adi Brata" << "!\n";
                hapusSemuaItem();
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