#include "../include/maskapai.h"

void createListParent(ListParent &L) {
    L.first = NULL;
}

adrParent createElmParent(infotypeParent x) {
    adrParent P = new elmParent;

    P->info = x;
    createListChild(P->child);
    P->next = NULL;

    return P;
}

void insertLastParent(ListParent &L, adrParent P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrParent Q = L.first;

        while (Q->next != NULL) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

adrParent findParent(ListParent L, string kode) {
    adrParent P = L.first;

    while (P != NULL && P->info.kode != kode) {
        P = P->next;
    }

    return P;
}

void deleteParent(ListParent &L, string kode) {
    adrParent P = L.first;
    adrParent Q = NULL;

    while (P != NULL && P->info.kode != kode) {
        Q = P;
        P = P->next;
    }

    if (P != NULL) {
        while (P->child.first != NULL) {
            deleteChild(P->child, P->child.first->info.nomor);
        }

        if (Q == NULL) {
            L.first = P->next;
        } else {
            Q->next = P->next;
        }

        P->next = NULL;
        delete P;
    }
}

adrParent findParentOfChild(ListParent L, string nomor) {
    adrParent P = L.first;

    while (P != NULL && findChild(P->child, nomor) == NULL) {
        P = P->next;
    }

    return P;
}

bool isRelated(ListParent L, string kode, string nomor) {
    adrParent P = findParent(L, kode);

    return P != NULL && findChild(P->child, nomor) != NULL;
}

int countParentOfChild(ListParent L, string nomor) {
    int jumlah = 0;
    adrParent P = L.first;

    while (P != NULL) {
        if (findChild(P->child, nomor) != NULL) {
            jumlah++;
        }

        P = P->next;
    }

    return jumlah;
}

void showAllParent(ListParent L) {
    adrParent P = L.first;

    if (P == NULL) {
        cout << "Belum ada maskapai." << endl;
    }

    while (P != NULL) {
        cout << "[" << P->info.kode << "] " << P->info.nama
             << " (" << P->info.negara << ") - "
             << countChild(P->child) << " penerbangan" << endl;

        showListChild(P->child);

        P = P->next;
    }
}

void showAllChild(ListParent L) {
    int jumlah = 0;
    adrParent P = L.first;

    while (P != NULL) {
        adrChild C = P->child.first;

        while (C != NULL) {
            cout << "  - " << C->info.nomor
                 << " | " << C->info.tujuan
                 << " | " << formatJam(C->info.jam)
                 << " | " << C->info.kapasitas << " kursi"
                 << " | " << P->info.nama
                 << " (" << P->info.kode << ")" << endl;

            jumlah++;
            C = C->next;
        }

        P = P->next;
    }

    if (jumlah == 0) {
        cout << "Belum ada penerbangan." << endl;
    }
}
