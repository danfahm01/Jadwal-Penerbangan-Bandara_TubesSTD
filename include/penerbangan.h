#ifndef PENERBANGAN_H
#define PENERBANGAN_H

#include <iostream>
#include <string>

using namespace std;

struct infotypeChild {
    string nomor;
    string tujuan;
    int jam;
    int kapasitas;
};

typedef struct elmChild *adrChild;

struct elmChild {
    infotypeChild info;
    adrChild next;
};

struct ListChild {
    adrChild first;
};

void createListChild(ListChild &LC);

adrChild createElmChild(infotypeChild x);

void insertFirstChild(ListChild &LC, adrChild C);

adrChild findChild(ListChild LC, string nomor);

void detachChild(ListChild &LC, string nomor, adrChild &C);

void deleteChild(ListChild &LC, string nomor);

int countChild(ListChild LC);

void showListChild(ListChild LC);

string formatJam(int menit);

#endif
