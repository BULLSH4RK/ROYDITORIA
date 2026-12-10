#include "ROYDITORIA.h"
#include <limits>
#include <cstdlib>

// Membaca input angka dengan aman
int inputInt(const string& prompt) {
    int nilai;

    while (true) {
        cout << prompt;
        cin >> nilai;

        if (cin.fail()) {
            if (cin.eof()) {
                // Input ditutup (Ctrl+Z / Ctrl+D), hindari loop tak berakhir
                cout << "\nInput ditutup. Program berhenti.\n";
                exit(0);
            }
            cin.clear();                                         // reset failbit
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buang sisa input
            cout << "Input harus berupa angka!\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buang sisa baris
            return nilai;
        }
    }
}

// Membuat Parent baru
Character* createParent(int id, string nama, int level) {
    Character* newParent = new Character;

    newParent->id = id;
    newParent->nama = nama;
    newParent->level = level;
    newParent->firstChild = nullptr;
    newParent->next = nullptr;

    return newParent;
}

// Menambahkan Parent
void insertParent(Character*& head, Character* newParent) {
    if (head == nullptr) {
        head = newParent;
    } else {
        Character* bantu = head;

        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }

        bantu->next = newParent;
    }

    cout << "Karakter berhasil ditambahkan!\n";
}

// Mencari Parent
Character* findParent(Character* head, int id) {
    Character* bantu = head;

    while (bantu != nullptr) {
        if (bantu->id == id) {
            return bantu;
        }

        bantu = bantu->next;
    }

    return nullptr;
}

// Menampilkan Parent
void printParent(Character* head) {
    if (head == nullptr) {
        cout << "Belum ada karakter!\n";
        return;
    }

    Character* bantu = head;

    cout << "\n===== DAFTAR KARAKTER =====\n";

    while (bantu != nullptr) {
        cout << "ID    : " << bantu->id << endl;
        cout << "Nama  : " << bantu->nama << endl;
        cout << "Level : " << bantu->level << endl;
        cout << "----------------------\n";

        bantu = bantu->next;
    }
}

// Menghapus Parent
void deleteParent(Character*& head, int id) {
    Character* bantu = head;
    Character* sebelum = nullptr;

    while (bantu != nullptr && bantu->id != id) {
        sebelum = bantu;
        bantu = bantu->next;
    }

    if (bantu == nullptr) {
        cout << "Karakter tidak ditemukan!\n";
        return;
    }

    // Menghapus Child milik Parent
    Inventory* item = bantu->firstChild;

    while (item != nullptr) {
        Inventory* hapus = item;
        item = item->next;
        delete hapus;
    }

    // Menghapus Parent pertama
    if (sebelum == nullptr) {
        head = bantu->next;
    } else {
        sebelum->next = bantu->next;
    }

    delete bantu;

    cout << "Karakter berhasil dihapus!\n";
}

// Membuat Child baru
Inventory* createChild(int id, string nama, int jumlah) {
    Inventory* newChild = new Inventory;

    newChild->idItem = id;
    newChild->namaItem = nama;
    newChild->jumlah = jumlah;
    newChild->next = nullptr;

    return newChild;
}

// Menambahkan Child
void insertChild(Character* parent, Inventory* newChild) {
    if (parent == nullptr) {
        cout << "Karakter tidak ditemukan!\n";
        delete newChild;
        return;
    }

    if (parent->firstChild == nullptr) {
        parent->firstChild = newChild;
    } else {
        Inventory* bantu = parent->firstChild;

        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }

        bantu->next = newChild;
    }

    cout << "Item berhasil ditambahkan!\n";
}

// Mencari Child
Inventory* findChild(Character* parent, int idItem) {
    if (parent == nullptr) {
        return nullptr;
    }

    Inventory* bantu = parent->firstChild;

    while (bantu != nullptr) {
        if (bantu->idItem == idItem) {
            return bantu;
        }

        bantu = bantu->next;
    }

    return nullptr;
}

// Menampilkan Child
void printChild(Character* parent) {
    if (parent == nullptr) {
        cout << "Karakter tidak ditemukan!\n";
        return;
    }

    cout << "\nInventory " << parent->nama << endl;

    if (parent->firstChild == nullptr) {
        cout << "Inventory masih kosong!\n";
        return;
    }

    Inventory* bantu = parent->firstChild;

    while (bantu != nullptr) {
        cout << "ID Item : " << bantu->idItem << endl;
        cout << "Nama    : " << bantu->namaItem << endl;
        cout << "Jumlah  : " << bantu->jumlah << endl;
        cout << "----------------------\n";

        bantu = bantu->next;
    }
}

// Menghapus Child
void deleteChild(Character* parent, int idItem) {
    if (parent == nullptr) {
        cout << "Karakter tidak ditemukan!\n";
        return;
    }

    Inventory* bantu = parent->firstChild;
    Inventory* sebelum = nullptr;

    while (bantu != nullptr && bantu->idItem != idItem) {
        sebelum = bantu;
        bantu = bantu->next;
    }

    if (bantu == nullptr) {
        cout << "Item tidak ditemukan!\n";
        return;
    }

    if (sebelum == nullptr) {
        parent->firstChild = bantu->next;
    } else {
        sebelum->next = bantu->next;
    }

    delete bantu;

    cout << "Item berhasil dihapus!\n";
}

// Menampilkan Parent beserta Child
void printAll(Character* head) {
    if (head == nullptr) {
        cout << "Data masih kosong!\n";
        return;
    }

    Character* bantu = head;

    cout << "\n===== SELURUH DATA ROYDITORIA =====\n";

    while (bantu != nullptr) {
        cout << "\nID Karakter : " << bantu->id << endl;
        cout << "Nama        : " << bantu->nama << endl;
        cout << "Level       : " << bantu->level << endl;

        printChild(bantu);

        bantu = bantu->next;
    }
}

// Menghapus seluruh data
void deleteAll(Character*& head) {
    while (head != nullptr) {
        Character* hapus = head;
        head = head->next;

        Inventory* item = hapus->firstChild;

        while (item != nullptr) {
            Inventory* hapusItem = item;
            item = item->next;
            delete hapusItem;
        }

        delete hapus;
    }
}

void fight(Character* player) {
    if (player == nullptr) {
        cout << "Karakter tidak ditemukan!\n";
        return;
    }

    int monsterHP = 50;
    int damage;

    cout << "\n===== MONSTER BATTLE =====\n";
    cout << "Monster muncul!\n";

    while (monsterHP > 0 && player->level > 0) {
        cout << "\nHP Monster : " << monsterHP << endl;
        cout << "1. Serang\n";
        cout << "0. Kabur\n";

        int pilihan = inputInt("Pilihan: ");

        if (pilihan == 1) {
            damage = player->level * 10;
            monsterHP -= damage;

            cout << "Kamu menyerang sebesar "
                 << damage << " damage!\n";

            if (monsterHP > 0) {
                cout << "Monster masih bertahan!\n";
            }
        }
        else if (pilihan == 0) {
            cout << "Kamu melarikan diri!\n";
            return;
        }
        else {
            cout << "Pilihan tidak valid!\n";
        }
    }

    if (monsterHP <= 0) {
        cout << "\nMONSTER BERHASIL DIKALAHKAN!\n";

        player->level++;

        cout << "Level meningkat menjadi "
             << player->level << "!\n";
    }
}
