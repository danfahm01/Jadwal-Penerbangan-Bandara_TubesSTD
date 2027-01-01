#ifndef MASKAPAI_H
#define MASKAPAI_H

#include <iostream>
#include <string>
#include "penerbangan.h"

using namespace std;

struct infotypeParent {
    string kode;
    string nama;
    string negara;
};

typedef struct elmParent *adrParent;

struct elmParent {
    infotypeParent info;
    ListChild child;
    adrParent next;
};

struct ListParent {
    adrParent first;
};

void createListParent(ListParent &L);

adrParent createElmParent(infotypeParent x);

void insertLastParent(ListParent &L, adrParent P);

adrParent findParent(ListParent L, string kode);

void deleteParent(ListParent &L, string kode);

adrParent findParentOfChild(ListParent L, string nomor);

bool isRelated(ListParent L, string kode, string nomor);

int countParentOfChild(ListParent L, string nomor);

void showAllParent(ListParent L);

void showAllChild(ListParent L);

#endif
