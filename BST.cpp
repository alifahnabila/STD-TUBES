#include "BST.h"

void createTree(adrNodeBST &root) {
    root = nullptr;
}

adrNodeBST createNodeBST(string noResi, string idKurir, string status, double berat) {
    adrNodeBST p = new NodeBST;
    p->info.noResi = noResi;
    p->info.idKurir = idKurir;
    p->info.status = status;
    p->info.berat = berat;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertNodeBST(adrNodeBST &root, adrNodeBST p) {
    if (p != nullptr) {
        if (root == nullptr) {
            root = p;
        } else if (p->info.noResi < root->info.noResi) {
            insertNodeBST(root->left, p);
        } else if (p->info.noResi > root->info.noResi) {
            insertNodeBST(root->right, p);
        } else {
            root->info = p->info;
            delete p;
        }
    }
}

adrNodeBST searchNodeBST(adrNodeBST root, string noResi) {
    adrNodeBST hasil = nullptr;
    if (root != nullptr) {
        if (noResi == root->info.noResi) {
            hasil = root;
        } else if (noResi < root->info.noResi) {
            hasil = searchNodeBST(root->left, noResi);
        } else {
            hasil = searchNodeBST(root->right, noResi);
        }
    }
    return hasil;
}

adrNodeBST cariMinNode(adrNodeBST root) {
    adrNodeBST curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

void deleteNodeBST(adrNodeBST &root, string noResi) {
    adrNodeBST pengganti;
    if (root != nullptr) {
        if (noResi < root->info.noResi) {
            deleteNodeBST(root->left, noResi);
        } else if (noResi > root->info.noResi) {
            deleteNodeBST(root->right, noResi);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                pengganti = root->right;
                delete root;
                root = pengganti;
            } else if (root->right == nullptr) {
                pengganti = root->left;
                delete root;
                root = pengganti;
            } else {
                pengganti = cariMinNode(root->right);
                root->info = pengganti->info;
                deleteNodeBST(root->right, pengganti->info.noResi);
            }
        }
    }
}

void displayInOrder(adrNodeBST root) {
    if (root != nullptr) {
        displayInOrder(root->left);
        cout << root->info.noResi << " (" << root->info.status << "), ";
        displayInOrder(root->right);
    }
}

void displayPreOrder(adrNodeBST root) {
    if (root != nullptr) {
        cout << root->info.noResi << ", ";
        displayPreOrder(root->left);
        displayPreOrder(root->right);
    }
}

void displayPostOrder(adrNodeBST root) {
    if (root != nullptr) {
        displayPostOrder(root->left);
        displayPostOrder(root->right);
        cout << root->info.noResi << ", ";
    }
}

int countNodesBST(adrNodeBST root) {
    int jml = 0;
    if (root != nullptr) {
        jml = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return jml;
}

int heightBST(adrNodeBST root) {
    int h = 0;
    int hL, hR;
    if (root != nullptr) {
        hL = heightBST(root->left);
        hR = heightBST(root->right);
        h = 1 + ((hL > hR) ? hL : hR);
    }
    return h;
}

string getMinResi(adrNodeBST root) {
    adrNodeBST mn = cariMinNode(root);
    return (mn != nullptr) ? mn->info.noResi : "-";
}

string getMaxResi(adrNodeBST root) {
    adrNodeBST mx = root;
    while (mx != nullptr && mx->right != nullptr) {
        mx = mx->right;
    }
    return (mx != nullptr) ? mx->info.noResi : "-";
}
