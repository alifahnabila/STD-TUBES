#include "PAKET.h"

bool isEmptyPaket(adrKurir p) {
    return p == nullptr || p->firstPaket == nullptr;
}

adrPaket createElmPaket(string noResi, string penerima, string alamat, double berat, string status, adrKurir k) {
    adrPaket q = new elmPaket;
    q->info.noResi = noResi;
    q->info.penerima = penerima;
    q->info.alamat = alamat;
    q->info.berat = berat;
    q->info.status = status;
    q->kurir = k;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void addPaket(adrKurir p, adrPaket q) {
    if (p != nullptr && q != nullptr) {
        q->kurir = p;
        q->next = nullptr;
        q->prev = nullptr;
        if (isEmptyPaket(p)) {
            p->firstPaket = q;
            p->lastPaket = q;
        } else {
            p->lastPaket->next = q;
            q->prev = p->lastPaket;
            p->lastPaket = q;
        }
    }
}

adrPaket searchPaketDiKurir(adrKurir p, string noResi) {
    adrPaket q = (p != nullptr) ? p->firstPaket : nullptr;
    adrPaket ketemu = nullptr;
    bool stop = false;
    while (q != nullptr && !stop) {
        if (q->info.noResi == noResi) {
            ketemu = q;
            stop = true;
        } else {
            q = q->next;
        }
    }
    return ketemu;
}

void searchPaketGlobal(ListKurir L, string noResi, adrKurir &kOut, adrPaket &qOut) {
    adrKurir p = L.first;
    adrPaket q;
    bool stop = false;
    kOut = nullptr;
    qOut = nullptr;

    while (p != nullptr && !stop) {
        q = p->firstPaket;
        while (q != nullptr && !stop) {
            if (q->info.noResi == noResi) {
                kOut = p;
                qOut = q;
                stop = true;
            } else {
                q = q->next;
            }
        }
        if (!stop) {
            p = p->next;
        }
    }
}

void deletePaket(adrKurir p, adrPaket &q) {
    if (p != nullptr && q != nullptr && !isEmptyPaket(p)) {
        if (q == p->firstPaket && q == p->lastPaket) {
            p->firstPaket = nullptr;
            p->lastPaket = nullptr;
        } else if (q == p->firstPaket) {
            p->firstPaket = q->next;
            p->firstPaket->prev = nullptr;
        } else if (q == p->lastPaket) {
            p->lastPaket = q->prev;
            p->lastPaket->next = nullptr;
        } else {
            q->prev->next = q->next;
            q->next->prev = q->prev;
        }
        delete q;
        q = nullptr;
    }
}

void deleteKurirBesertaPaket(ListKurir &L, adrKurir &p) {
    adrPaket q, qNext;
    if (p != nullptr) {
        q = p->firstPaket;
        while (q != nullptr) {
            qNext = q->next;
            delete q;
            q = qNext;
        }
        p->firstPaket = nullptr;
        p->lastPaket = nullptr;
        deleteNodeKurir(L, p);
    }
}

void displayKurirDanPaket(ListKurir L) {
    adrKurir p = L.first;
    adrPaket q;
    while (p != nullptr) {
        cout << "Kurir: " << p->info.nama << " (" << p->info.id << ") - Wilayah: " << p->info.wilayah << endl;
        cout << "Paket: ";
        q = p->firstPaket;
        while (q != nullptr) {
            cout << q->info.noResi << " [" << q->info.status << ", " << q->info.berat << "kg], ";
            q = q->next;
        }
        cout << endl << endl;
        p = p->next;
    }
}

void displayPaketDanKurir(ListKurir L) {
    adrKurir p = L.first;
    adrPaket q;
    while (p != nullptr) {
        q = p->firstPaket;
        while (q != nullptr) {
            cout << "Paket: " << q->info.noResi << " (" << q->info.status << ") -> Kurir: "
                 << q->kurir->info.nama << " (" << q->kurir->info.id << ")" << endl;
            q = q->next;
        }
        p = p->next;
    }
}

void infoRelasi(ListKurir L, string id, string noResi) {
    adrKurir p = searchKurir(L, id);
    adrPaket q;
    int jmlChild = 0;
    int jmlParent = 0;

    if (p != nullptr) {
        q = p->firstPaket;
        while (q != nullptr) {
            jmlChild++;
            q = q->next;
        }
        cout << "Jumlah paket kurir " << id << ": " << jmlChild << endl;
        if (searchPaketDiKurir(p, noResi) != nullptr) {
            jmlParent = 1;
            cout << "Relasi " << id << " & " << noResi << ": Ada" << endl;
        } else {
            cout << "Relasi " << id << " & " << noResi << ": Tidak ada" << endl;
        }
        cout << "Jumlah kurir pembawa paket " << noResi << " (pada kurir " << id << "): " << jmlParent << endl;
    } else {
        cout << "Kurir tidak ditemukan!" << endl;
    }
}

void displayKurirTerberat(ListKurir L) {
    adrKurir p = L.first;
    adrKurir terbaik = nullptr;
    adrPaket q;
    double maxBerat = -1.0;
    double total;

    while (p != nullptr) {
        total = 0.0;
        q = p->firstPaket;
        while (q != nullptr) {
            total += q->info.berat;
            q = q->next;
        }
        if (total > maxBerat) {
            maxBerat = total;
            terbaik = p;
        }
        p = p->next;
    }

    if (terbaik != nullptr) {
        cout << "Kurir total berat terbesar: " << terbaik->info.nama << " (" << terbaik->info.id
             << ") = " << maxBerat << " kg" << endl;
    } else {
        cout << "Belum ada data kurir." << endl;
    }
}

void alihkanPaketKurir(ListKurir &L, string idAsal, string idTujuan) {
    adrKurir pAsal = searchKurir(L, idAsal);
    adrKurir pTuj = searchKurir(L, idTujuan);
    adrPaket q, qNext;

    if (pAsal == nullptr || pTuj == nullptr || pAsal == pTuj) {
        cout << "Kurir asal atau tujuan tidak valid!" << endl;
    } else if (pAsal->info.wilayah != pTuj->info.wilayah) {
        cout << "Wilayah berbeda, paket tidak dialihkan!" << endl;
    } else {
        q = pAsal->firstPaket;
        pAsal->firstPaket = nullptr;
        pAsal->lastPaket = nullptr;
        while (q != nullptr) {
            qNext = q->next;
            addPaket(pTuj, q);
            q = qNext;
        }
        cout << "Semua paket dari " << idAsal << " berhasil dialihkan ke " << idTujuan << "." << endl;
    }
}

double hitungOngkir(double berat, double tarif) {
    double hasil = 0.0;
    if (berat > 0.0 && tarif > 0.0) {
        hasil = berat * tarif;
    }
    return hasil;
}
