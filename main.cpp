#include <iostream>

using namespace std;

#include "ROYDITORIA.h"

int main() {

    Character* head = nullptr;


    int pilihan;

    do {
        cout << "\n================================\n";
        cout << "          ROYDITORIA\n";
        cout << "================================\n";
        cout << "1. Tambah Karakter\n";
        cout << "2. Hapus Karakter\n";
        cout << "3. Cari Karakter\n";
        cout << "4. Tampilkan Karakter\n";
        cout << "5. Tambah Item\n";
        cout << "6. Hapus Item\n";
        cout << "7. Cari Item\n";
        cout << "8. Tampilkan Inventory\n";
        cout << "9. Tampilkan Semua Data\n";
        cout << "10. Fight Monster\n";
        cout << "0. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;

        int id, level, jumlah;
        string nama;

        Character* parent;
        Inventory* item;

        if (pilihan == 1) {

            cout << "ID Karakter: ";
            cin >> id;

            if (findParent(head, id) != nullptr) {
                cout << "ID sudah digunakan!\n";
            } else {
                cout << "Nama Karakter: ";
                cin >> nama;

                cout << "Level: ";
                cin >> level;

                insertParent(head, createParent(id, nama, level));
            }

        } else if (pilihan == 2) {

            cout << "ID Karakter yang dihapus: ";
            cin >> id;

            deleteParent(head, id);

        } else if (pilihan == 3) {

            cout << "ID Karakter yang dicari: ";
            cin >> id;

            parent = findParent(head, id);

            if (parent != nullptr) {
                cout << "Karakter ditemukan!\n";
                cout << "Nama  : " << parent->nama << endl;
                cout << "Level : " << parent->level << endl;
            } else {
                cout << "Karakter tidak ditemukan!\n";
            }

        } else if (pilihan == 4) {

            printParent(head);

        } else if (pilihan == 5) {

            cout << "ID Karakter pemilik: ";
            cin >> id;

            parent = findParent(head, id);

            if (parent != nullptr) {
                cout << "ID Item: ";
                cin >> id;

                cout << "Nama Item: ";
                cin >> nama;

                cout << "Jumlah: ";
                cin >> jumlah;

                insertChild(parent, createChild(id, nama, jumlah));
            } else {
                cout << "Karakter tidak ditemukan!\n";
            }

        } else if (pilihan == 6) {

            cout << "ID Karakter pemilik: ";
            cin >> id;

            parent = findParent(head, id);

            if (parent != nullptr) {
                cout << "ID Item yang dihapus: ";
                cin >> id;

                deleteChild(parent, id);
            } else {
                cout << "Karakter tidak ditemukan!\n";
            }

        } else if (pilihan == 7) {

            cout << "ID Karakter pemilik: ";
            cin >> id;

            parent = findParent(head, id);

            if (parent != nullptr) {
                cout << "ID Item yang dicari: ";
                cin >> id;

                item = findChild(parent, id);

                if (item != nullptr) {
                    cout << "Item ditemukan!\n";
                    cout << "Nama   : " << item->namaItem << endl;
                    cout << "Jumlah : " << item->jumlah << endl;
                } else {
                    cout << "Item tidak ditemukan!\n";
                }
            } else {
                cout << "Karakter tidak ditemukan!\n";
            }

        } else if (pilihan == 8) {

            cout << "ID Karakter: ";
            cin >> id;

            parent = findParent(head, id);

            printChild(parent);

        } else if (pilihan == 9) {

            printAll(head);



        }

        else if (pilihan == 10) {
    cout << "ID Karakter: ";
    cin >> id;

    parent = findParent(head, id);

    fight(parent);
}
        else if (pilihan == 0) {

            cout << "Terima kasih telah bermain ROYDITORIA!\n";

        } else {

            cout << "Pilihan tidak valid!\n";

        }

    } while (pilihan != 0);

    deleteAll(head);

    return 0;
}
