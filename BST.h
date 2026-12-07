#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct NodeBST *adrNodeBST;

struct InfoBST {
    string noResi;
    string idKurir;
    string status;
    double berat;
};

struct NodeBST {
    InfoBST info;
    adrNodeBST left;
    adrNodeBST right;
};

/* I.S. root sembarang; F.S. root = nullptr */
void createTree(adrNodeBST &root);

/* I.S. data BST terdefinisi; F.S. mengembalikan node BST baru */
adrNodeBST createNodeBST(string noResi, string idKurir, string status, double berat);

/* I.S. root dan p terdefinisi; F.S. p masuk ke BST sesuai key noResi */
void insertNodeBST(adrNodeBST &root, adrNodeBST p);

/* I.S. root dan noResi terdefinisi; F.S. mengembalikan node BST atau nullptr */
adrNodeBST searchNodeBST(adrNodeBST root, string noResi);

/* I.S. root dan noResi terdefinisi; F.S. node dihapus (0, 1, atau 2 anak) */
void deleteNodeBST(adrNodeBST &root, string noResi);

/* I.S. root terdefinisi; F.S. menampilkan traversal in-order, pre-order, post-order */
void displayInOrder(adrNodeBST root);
void displayPreOrder(adrNodeBST root);
void displayPostOrder(adrNodeBST root);

/* I.S. root terdefinisi; F.S. mengembalikan jumlah node, tinggi, min, dan max */
int countNodesBST(adrNodeBST root);
int heightBST(adrNodeBST root);
string getMinResi(adrNodeBST root);
string getMaxResi(adrNodeBST root);

#endif // BST_H_INCLUDED
