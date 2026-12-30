#include "bst.h"

void createTree(adrNode &root) {
    // I.S. : root sembarang
    // F.S. : root terdefinisi sebagai pohon kosong
    root = nullptr;
}

void insertNode(adrNode &root, adrChild C) {
    // I.S. : root mungkin kosong, C menunjuk penerbangan di MLL yang belum ada di BST
    // F.S. : C tercatat di node berkey C->info.jam. Jika node itu belum ada, node baru dibuat;
    //        jika sudah ada, C ditambahkan di akhir daftar penerbangan node tersebut
    if (root == nullptr) {
        root = new elmNode;
        root->info.key = C->info.jam;
        root->info.firstRef = new elmRef;
        root->info.firstRef->flight = C;
        root->info.firstRef->next = nullptr;
        root->left = nullptr;
        root->right = nullptr;
    } else if (C->info.jam < root->info.key) {
        insertNode(root->left, C);
    } else if (C->info.jam > root->info.key) {
        insertNode(root->right, C);
    } else {
        adrRef R = new elmRef;
        R->flight = C;
        R->next = nullptr;
        adrRef Q = root->info.firstRef;
        if (Q == nullptr) {
            root->info.firstRef = R;
        } else {
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = R;
        }
    }
}

adrNode findNode(adrNode root, int key) {
    // I.S. : root mungkin kosong
    // F.S. : mengembalikan node berkey `key`, atau nullptr jika tidak ada
    if (root == nullptr || root->info.key == key) {
        return root;
    } else if (key < root->info.key) {
        return findNode(root->left, key);
    } else {
        return findNode(root->right, key);
    }
}

void hapusDaftarRef(adrRef &R) {
    // I.S. : R adalah awal daftar referensi (mungkin kosong)
    // F.S. : semua elemen daftar referensi dihapus dari memori (data MLL tidak disentuh)
    while (R != nullptr) {
        adrRef hapus = R;
        R = R->next;
        delete hapus;
    }
}

void deleteNode(adrNode &root, int key) {
    // I.S. : root mungkin kosong
    // F.S. : node berkey `key` dihapus dari pohon (jika ada) dan sifat BST tetap terjaga.
    //        Kasus daun dan satu anak: node diganti anaknya. Kasus dua anak: isi node diganti
    //        dengan successor (minimum subpohon kanan), lalu successor dihapus dari kanan
    if (root != nullptr) {
        if (key < root->info.key) {
            deleteNode(root->left, key);
        } else if (key > root->info.key) {
            deleteNode(root->right, key);
        } else if (root->left != nullptr && root->right != nullptr) {
            adrNode S = findMin(root->right);
            hapusDaftarRef(root->info.firstRef);
            root->info = S->info;
            S->info.firstRef = nullptr;   // daftar sudah dipindah ke root
            deleteNode(root->right, S->info.key);
        } else {
            adrNode hapus = root;
            if (root->left != nullptr) {
                root = root->left;
            } else {
                root = root->right;
            }
            hapusDaftarRef(hapus->info.firstRef);
            delete hapus;
        }
    }
}

void deleteFlight(adrNode &root, adrChild C) {
    // I.S. : root mungkin kosong, C menunjuk penerbangan dengan jam yang masih lama
    // F.S. : C tidak ada lagi di BST, penerbangan lain di jam yang sama tetap ada.
    //        Jika node menjadi kosong, node tersebut dihapus dengan deleteNode
    adrNode N = findNode(root, C->info.jam);
    if (N != nullptr) {
        adrRef prev = nullptr;
        adrRef R = N->info.firstRef;
        while (R != nullptr && R->flight != C) {
            prev = R;
            R = R->next;
        }
        if (R != nullptr) {
            if (prev == nullptr) {
                N->info.firstRef = R->next;
            } else {
                prev->next = R->next;
            }
            delete R;
        }
        if (N->info.firstRef == nullptr) {
            deleteNode(root, C->info.jam);
        }
    }
}

void inOrder(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : jam setiap node tampil dengan urutan kiri - akar - kanan (terurut naik)
    if (root != nullptr) {
        inOrder(root->left);
        cout << formatJam(root->info.key) << "  ";
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : jam setiap node tampil dengan urutan akar - kiri - kanan
    if (root != nullptr) {
        cout << formatJam(root->info.key) << "  ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : jam setiap node tampil dengan urutan kiri - kanan - akar
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << formatJam(root->info.key) << "  ";
    }
}

adrNode findMin(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : mengembalikan node dengan key terkecil, atau nullptr jika pohon kosong
    if (root != nullptr) {
        while (root->left != nullptr) {
            root = root->left;
        }
    }
    return root;
}

adrNode findMax(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : mengembalikan node dengan key terbesar, atau nullptr jika pohon kosong
    if (root != nullptr) {
        while (root->right != nullptr) {
            root = root->right;
        }
    }
    return root;
}

int treeHeight(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : mengembalikan tinggi pohon (pohon kosong = 0, satu node = 1)
    if (root == nullptr) {
        return 0;
    }
    int kiri = treeHeight(root->left);
    int kanan = treeHeight(root->right);
    if (kiri > kanan) {
        return kiri + 1;
    }
    return kanan + 1;
}

int countNode(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : mengembalikan jumlah node (jumlah jam keberangkatan yang berbeda)
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNode(root->left) + countNode(root->right);
}

int countFlightBST(adrNode root) {
    // I.S. : root mungkin kosong
    // F.S. : mengembalikan jumlah penerbangan yang tercatat di seluruh BST
    if (root == nullptr) {
        return 0;
    }
    int n = 0;
    adrRef R = root->info.firstRef;
    while (R != nullptr) {
        n++;
        R = R->next;
    }
    return n + countFlightBST(root->left) + countFlightBST(root->right);
}
