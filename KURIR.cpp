#include "KURIR.h"

void createListKurir(ListKurir &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyKurir(ListKurir L) {
    return L.first == nullptr;
}

adrKurir createElmKurir(string id, string nama, string wilayah) {
    adrKurir p = new elmKurir;
    p->info.id = id;
    p->info.nama = nama;
    p->info.wilayah = wilayah;
    p->firstPaket = nullptr;
    p->lastPaket = nullptr;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void addKurir(ListKurir &L, adrKurir p) {
    if (p != nullptr) {
        if (isEmptyKurir(L)) {
            L.first = p;
            L.last = p;
        } else {
            p->next = L.first;
            L.first->prev = p;
            L.first = p;
        }
    }
}

adrKurir searchKurir(ListKurir L, string id) {
    adrKurir p = L.first;
    adrKurir ketemu = nullptr;
    bool stop = false;
    while (p != nullptr && !stop) {
        if (p->info.id == id) {
            ketemu = p;
            stop = true;
        } else {
            p = p->next;
        }
    }
    return ketemu;
}

void deleteNodeKurir(ListKurir &L, adrKurir &p) {
    if (p != nullptr && !isEmptyKurir(L)) {
        if (p == L.first && p == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (p == L.first) {
            L.first = p->next;
            L.first->prev = nullptr;
        } else if (p == L.last) {
            L.last = p->prev;
            L.last->next = nullptr;
        } else {
            p->prev->next = p->next;
            p->next->prev = p->prev;
        }
        delete p;
        p = nullptr;
    }
}

void displayListKurir(ListKurir L) {
    adrKurir p = L.first;
    while (p != nullptr) {
        cout << "- [" << p->info.id << "] " << p->info.nama
             << " (Wilayah: " << p->info.wilayah << ")" << endl;
        p = p->next;
    }
}
