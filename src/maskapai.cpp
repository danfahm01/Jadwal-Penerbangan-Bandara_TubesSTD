#include "../include/penerbangan.h"
#include <iostream>

using namespace std;

adrPenerbangan createPenerbangan(infotypePenerbangan data) {
    adrPenerbangan P = new elmPenerbangan;

    P->info = data;
    P->next = NULL;

    return P;
}

void insertLastPenerbangan(
    adrPenerbangan &first,
    adrPenerbangan P
) {
    if (first == NULL) {
        first = P;
    } else {
        adrPenerbangan Q = first;

        while (Q->next != NULL) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

adrPenerbangan searchPenerbangan(
    adrPenerbangan first,
    string nomorPenerbangan
) {
    adrPenerbangan P = first;

    while (P != NULL) {
        if (P->info.nomorPenerbangan == nomorPenerbangan) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

void deletePenerbangan(
    adrPenerbangan &first,
    string nomorPenerbangan
) {
    adrPenerbangan P = first;
    adrPenerbangan Q = NULL;

    while (
        P != NULL &&
        P->info.nomorPenerbangan != nomorPenerbangan
    ) {
        Q = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "Penerbangan tidak ditemukan!" << endl;
        return;
    }

    if (P == first) {
        first = P->next;
    } else {
        Q->next = P->next;
    }

    P->next = NULL;
    delete P;

    cout << "Penerbangan berhasil dihapus!" << endl;
}

void showPenerbangan(adrPenerbangan first) {
    adrPenerbangan P = first;

    if (P == NULL) {
        cout << "Belum ada penerbangan." << endl;
        return;
    }

    while (P != NULL) {
        int jam = P->info.jamBerangkat / 60;
        int menit = P->info.jamBerangkat % 60;

        cout << "Nomor Penerbangan : "
             << P->info.nomorPenerbangan << endl;

        cout << "Tujuan           : "
             << P->info.tujuan << endl;

        cout << "Jam Berangkat    : "
             << jam << ":"
             << (menit < 10 ? "0" : "")
             << menit << endl;

        cout << "Kapasitas        : "
             << P->info.kapasitas << endl;

        cout << "-----------------------------" << endl;

        P = P->next;
    }
}