#ifndef KURIR_H_INCLUDED
#define KURIR_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct elmKurir *adrKurir;
typedef struct elmPaket *adrPaket;

struct Kurir {
    string id;
    string nama;
    string wilayah;
};

struct elmKurir {
    Kurir info;
    adrPaket firstPaket;
    adrPaket lastPaket;
    adrKurir next;
    adrKurir prev;
};

struct ListKurir {
    adrKurir first;
    adrKurir last;
};

/* I.S. L sembarang; F.S. L terinisialisasi kosong */
void createListKurir(ListKurir &L);

/* I.S. L terdefinisi; F.S. mengembalikan true jika L kosong */
bool isEmptyKurir(ListKurir L);

/* I.S. data kurir terdefinisi; F.S. mengembalikan alamat node kurir baru */
adrKurir createElmKurir(string id, string nama, string wilayah);

/* I.S. L dan p terdefinisi (insertFirst); F.S. p berada di awal list kurir */
void addKurir(ListKurir &L, adrKurir p);

/* I.S. L dan id terdefinisi; F.S. mengembalikan alamat kurir atau nullptr */
adrKurir searchKurir(ListKurir L, string id);

/* I.S. L dan p terdefinisi; F.S. node kurir p dilepas dari list (paketnya ditangani modul Paket) */
void deleteNodeKurir(ListKurir &L, adrKurir &p);

/* I.S. L terdefinisi; F.S. menampilkan daftar seluruh kurir */
void displayListKurir(ListKurir L);

#endif // KURIR_H_INCLUDED
