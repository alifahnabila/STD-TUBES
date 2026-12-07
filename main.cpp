#include <iostream>
#include "KURIR.h"
#include "PAKET.h"
#include "BST.h"

using namespace std;

int main() {
    ListKurir L;
    adrNodeBST rootBST;
    int pilih = -1;
    bool jalan = true;

    createListKurir(L);
    createTree(rootBST);

    addKurir(L, createElmKurir("K01", "Rama", "Utara"));
    addKurir(L, createElmKurir("K02", "Nadia", "Utara"));
    addKurir(L, createElmKurir("K03", "Bima", "Selatan"));

    adrKurir k1 = searchKurir(L, "K01");
    addPaket(k1, createElmPaket("R102", "Siti", "Jl. A1", 3.5, "diproses", k1));
    insertNodeBST(rootBST, createNodeBST("R102", "K01", "diproses", 3.5));

    addPaket(k1, createElmPaket("R105", "Andi", "Jl. A2", 6.0, "dikirim", k1));
    insertNodeBST(rootBST, createNodeBST("R105", "K01", "dikirim", 6.0));

    adrKurir k2 = searchKurir(L, "K02");
    addPaket(k2, createElmPaket("R101", "Dina", "Jl. A3", 2.0, "diproses", k2));
    insertNodeBST(rootBST, createNodeBST("R101", "K02", "diproses", 2.0));

    while (jalan) {
        cout << "\n[1] Tambah Kurir  [2] Tambah Paket  [3] Lacak Resi (BST)  [4] Ubah Status\n"
             << "[5] Alihkan Paket [6] Kurir Terberat [7] Tampil MLL & Relasi [8] Info BST\n"
             << "[9] Hapus Paket/Kurir  [10] Ongkir  [0] Keluar\nPilih: ";
        cin >> pilih;

        if (pilih == 0) {
            jalan = false;
        } else if (pilih == 1) {
            string id, nama, wil;
            cout << "ID Nama Wilayah: ";
            cin >> id >> nama >> wil;
            addKurir(L, createElmKurir(id, nama, wil));
        } else if (pilih == 2) {
            string idK, resi, pen, alm, st;
            double brt;
            cout << "IDKurir Resi Penerima Alamat Berat Status: ";
            cin >> idK >> resi >> pen >> alm >> brt >> st;
            adrKurir pk = searchKurir(L, idK);
            if (pk != nullptr) {
                addPaket(pk, createElmPaket(resi, pen, alm, brt, st, pk));
                insertNodeBST(rootBST, createNodeBST(resi, idK, st, brt));
            } else {
                cout << "Kurir tidak ditemukan!" << endl;
            }
        } else if (pilih == 3) {
            string resi;
            cout << "Masukkan Nomor Resi: ";
            cin >> resi;
            adrNodeBST n = searchNodeBST(rootBST, resi);
            adrKurir pem;
            adrPaket ch;
            if (n != nullptr) {
                searchPaketGlobal(L, resi, pem, ch);
                cout << "Resi: " << n->info.noResi << " | Status: " << n->info.status
                     << " | Berat: " << n->info.berat << " kg";
                if (pem != nullptr) {
                    cout << " | Kurir: " << pem->info.nama << " (" << pem->info.id << ")";
                }
                cout << endl;
            } else {
                cout << "Resi tidak ditemukan di BST!" << endl;
            }
        } else if (pilih == 4) {
            string resi, stBaru;
            cout << "Resi StatusBaru (diproses/dikirim/diterima): ";
            cin >> resi >> stBaru;
            adrKurir pem;
            adrPaket ch;
            searchPaketGlobal(L, resi, pem, ch);
            if (pem != nullptr && ch != nullptr) {
                if (stBaru == "diterima") {
                    deleteNodeBST(rootBST, resi);
                    deletePaket(pem, ch);
                    cout << "Paket diterima dan dihapus dari daftar kurir." << endl;
                } else if (stBaru == "diproses" || stBaru == "dikirim") {
                    ch->info.status = stBaru;
                    adrNodeBST n = searchNodeBST(rootBST, resi);
                    if (n != nullptr) {
                        n->info.status = stBaru;
                    }
                    cout << "Status diperbarui." << endl;
                } else {
                    cout << "Status tidak valid!" << endl;
                }
            } else {
                cout << "Paket tidak ditemukan!" << endl;
            }
        } else if (pilih == 5) {
            string asal, tuj;
            cout << "IDAsal IDTujuan: ";
            cin >> asal >> tuj;
            alihkanPaketKurir(L, asal, tuj);
            adrKurir pT = searchKurir(L, tuj);
            adrPaket q = (pT != nullptr) ? pT->firstPaket : nullptr;
            while (q != nullptr) {
                adrNodeBST n = searchNodeBST(rootBST, q->info.noResi);
                if (n != nullptr) {
                    n->info.idKurir = tuj;
                }
                q = q->next;
            }
        } else if (pilih == 6) {
            displayKurirTerberat(L);
        } else if (pilih == 7) {
            string idK, resi;
            displayKurirDanPaket(L);
            displayPaketDanKurir(L);
            cout << "Cek relasi -> IDKurir Resi: ";
            cin >> idK >> resi;
            infoRelasi(L, idK, resi);
        } else if (pilih == 8) {
            cout << "In-Order: "; displayInOrder(rootBST); cout << endl;
            cout << "Pre-Order: "; displayPreOrder(rootBST); cout << endl;
            cout << "Post-Order: "; displayPostOrder(rootBST); cout << endl;
            cout << "Jumlah Node: " << countNodesBST(rootBST)
                 << " | Tinggi: " << heightBST(rootBST)
                 << " | Min: " << getMinResi(rootBST)
                 << " | Max: " << getMaxResi(rootBST) << endl;
        } else if (pilih == 9) {
            int sub;
            string idK, resi;
            cout << "1. Hapus Paket  2. Hapus Kurir: ";
            cin >> sub;
            if (sub == 1) {
                cout << "IDKurir Resi: ";
                cin >> idK >> resi;
                adrKurir pk = searchKurir(L, idK);
                adrPaket qk = searchPaketDiKurir(pk, resi);
                if (pk != nullptr && qk != nullptr) {
                    deleteNodeBST(rootBST, resi);
                    deletePaket(pk, qk);
                }
            } else if (sub == 2) {
                cout << "IDKurir: ";
                cin >> idK;
                adrKurir pk = searchKurir(L, idK);
                adrPaket q = (pk != nullptr) ? pk->firstPaket : nullptr;
                while (q != nullptr) {
                    deleteNodeBST(rootBST, q->info.noResi);
                    q = q->next;
                }
                deleteKurirBesertaPaket(L, pk);
            }
        } else if (pilih == 10) {
            double b, t;
            cout << "Berat Tarif/kg: ";
            cin >> b >> t;
            cout << "Estimasi Ongkir: " << hitungOngkir(b, t) << endl;
        }
    }
    return 0;
}
