#include "../include/penerbangan.h"

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

adrChild createElmChild(infotypeChild x) {
    adrChild C = new elmChild;

    C->info = x;
    C->next = NULL;

    return C;
}

void insertFirstChild(ListChild &LC, adrChild C) {
    C->next = LC.first;
    LC.first = C;
}

adrChild findChild(ListChild LC, string nomor) {
    adrChild C = LC.first;

    while (C != NULL && C->info.nomor != nomor) {
        C = C->next;
    }

    return C;
}

void detachChild(ListChild &LC, string nomor, adrChild &C) {
    adrChild Q = NULL;
    C = LC.first;

    while (C != NULL && C->info.nomor != nomor) {
        Q = C;
        C = C->next;
    }

    if (C != NULL) {
        if (Q == NULL) {
            LC.first = C->next;
        } else {
            Q->next = C->next;
        }

        C->next = NULL;
    }
}

void deleteChild(ListChild &LC, string nomor) {
    adrChild C = NULL;

    detachChild(LC, nomor, C);

    if (C != NULL) {
        delete C;
    }
}

int countChild(ListChild LC) {
    int jumlah = 0;
    adrChild C = LC.first;

    while (C != NULL) {
        jumlah++;
        C = C->next;
    }

    return jumlah;
}

void showListChild(ListChild LC) {
    adrChild C = LC.first;

    if (C == NULL) {
        cout << "  Belum ada penerbangan." << endl;
    }

    while (C != NULL) {
        cout << "  - " << C->info.nomor
             << " | " << C->info.tujuan
             << " | " << formatJam(C->info.jam)
             << " | " << C->info.kapasitas << " kursi" << endl;

        C = C->next;
    }
}

string formatJam(int menit) {
    int jam = menit / 60;
    int sisa = menit % 60;
    string hasil = "";

    if (jam < 10) {
        hasil = hasil + "0";
    }

    hasil = hasil + to_string(jam) + ":";

    if (sisa < 10) {
        hasil = hasil + "0";
    }

    hasil = hasil + to_string(sisa);

    return hasil;
}
