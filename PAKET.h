#ifndef PAKET_H_INCLUDED
#define PAKET_H_INCLUDED

#include "KURIR.h"

struct Paket {
    string noResi;
    string penerima;
    string alamat;
    double berat;
    string status; // "diproses", "dikirim", "diterima"
};

struct elmPaket {
    Paket info;
    adrKurir kurir;
    adrPaket next;
    adrPaket prev;
};

/* I.S. p terdefinisi; F.S. true jika kurir p belum membawa paket */
bool isEmptyPaket(adrKurir p);

/* I.S. data paket & kurir k terdefinisi; F.S. mengembalikan alamat node paket baru */
adrPaket createElmPaket(string noResi, string penerima, string alamat, double berat, string status, adrKurir k);

/* I.S. p dan q terdefinisi (insertLast); F.S. paket q masuk ke akhir list paket kurir p */
void addPaket(adrKurir p, adrPaket q);

/* I.S. p dan noResi terdefinisi; F.S. mengembalikan alamat paket di kurir p atau nullptr */
adrPaket searchPaketDiKurir(adrKurir p, string noResi);

/* I.S. L dan noResi terdefinisi; F.S. kOut & qOut terisi alamat kurir & paket jika ketemu */
void searchPaketGlobal(ListKurir L, string noResi, adrKurir &kOut, adrPaket &qOut);

/* I.S. p dan q terdefinisi; F.S. paket q dilepas dari list paket kurir p & didealokasi */
void deletePaket(adrKurir p, adrPaket &q);

/* I.S. L dan p terdefinisi; F.S. seluruh paket pada p dihapus lalu kurir p dihapus */
void deleteKurirBesertaPaket(ListKurir &L, adrKurir &p);

/* I.S. L terdefinisi; F.S. menampilkan seluruh kurir beserta paketnya */
void displayKurirDanPaket(ListKurir L);

/* I.S. L terdefinisi; F.S. menampilkan seluruh paket beserta kurirnya */
void displayPaketDanKurir(ListKurir L);

/* I.S. L, id, noResi terdefinisi; F.S. menampilkan jumlah child/parent & cek relasi */
void infoRelasi(ListKurir L, string id, string noResi);

/* I.S. L terdefinisi; F.S. menampilkan kurir dengan total berat paket terbesar */
void displayKurirTerberat(ListKurir L);

/* I.S. L, idAsal, idTujuan terdefinisi; F.S. mengalihkan semua paket jika wilayah sama */
void alihkanPaketKurir(ListKurir &L, string idAsal, string idTujuan);

/* I.S. berat dan tarif terdefinisi; F.S. mengembalikan estimasi ongkir */
double hitungOngkir(double berat, double tarif);

#endif // PAKET_H_INCLUDED
