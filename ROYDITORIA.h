#ifndef ROYDITORIA_H_INCLUDED
#define ROYDITORIA_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Struktur Child
struct Inventory {
    int idItem;
    string namaItem;
    int jumlah;
    Inventory* next;
};

// Struktur Parent
struct Character {
    int id;
    string nama;
    int level;

    Inventory* firstChild;
    Character* next;
};

// Input angka yang aman (tidak loop tak berakhir saat input bukan angka)
int inputInt(const string& prompt);

// Operasi Parent List
Character* createParent(int id, string nama, int level);
void insertParent(Character*& head, Character* newParent);
void deleteParent(Character*& head, int id);
Character* findParent(Character* head, int id);
void printParent(Character* head);

void fight(Character* player);

// Operasi Child List
Inventory* createChild(int id, string nama, int jumlah);
void insertChild(Character* parent, Inventory* newChild);
void deleteChild(Character* parent, int idItem);
Inventory* findChild(Character* parent, int idItem);
void printChild(Character* parent);

// Menampilkan seluruh MLL
void printAll(Character* head);

// Menghapus seluruh data
void deleteAll(Character*& head);

#endif
