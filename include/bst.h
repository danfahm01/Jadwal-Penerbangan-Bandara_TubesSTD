#ifndef BST_H
#define BST_H

// Modul Binary Search Tree (BST), key = jam keberangkatan
// Dibuat oleh: Dimas

#include "penerbangan.h"

typedef struct elmRef *adrRef;

struct elmRef {
    adrChild flight;    // menunjuk ke data di MLL
    adrRef next;
};

struct infotypeBST {
    int key;            // menit sejak 00:00
    adrRef firstRef;    // penerbangan di jam ini
};

typedef struct elmNode *adrNode;

struct elmNode {
    infotypeBST info;
    adrNode left;
    adrNode right;
};

void    createTree(adrNode &root);
void    insertNode(adrNode &root, adrChild C);       // key = C->info.jam
adrNode findNode(adrNode root, int key);
void    deleteNode(adrNode &root, int key);          // daun, satu anak, dua anak
void    deleteFlight(adrNode &root, adrChild C);     // hapus satu penerbangan saja
void    inOrder(adrNode root);
void    preOrder(adrNode root);
void    postOrder(adrNode root);
adrNode findMin(adrNode root);                       // nullptr jika pohon kosong
adrNode findMax(adrNode root);
int     treeHeight(adrNode root);                    // pohon kosong = 0
int     countNode(adrNode root);                     // jumlah jam berbeda
int     countFlightBST(adrNode root);                // jumlah penerbangan di seluruh BST
void    hapusDaftarRef(adrRef &R);                   // bebaskan daftar pointer sebuah node

#endif
