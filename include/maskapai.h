#ifndef MASKAPAI_H
#define MASKAPAI_H

#include <string>
#include "penerbangan.h"

using namespace std;

struct infotypeMaskapai {
    string kodeMaskapai;
    string namaMaskapai;
    string negara;
};

typedef struct elmMaskapai *adrMaskapai;

struct elmMaskapai {
    infotypeMaskapai info;
    adrMaskapai next;
    adrPenerbangan firstChild;
};

struct ListMaskapai {
    adrMaskapai first;
};

void createListMaskapai(ListMaskapai &L);

adrMaskapai createMaskapai(infotypeMaskapai data);

void insertLastMaskapai(
    ListMaskapai &L,
    adrMaskapai P
);

adrMaskapai searchMaskapai(
    ListMaskapai L,
    string kodeMaskapai
);

void deleteMaskapai(
    ListMaskapai &L,
    string kodeMaskapai
);

void showMaskapai(ListMaskapai L);

void showAll(ListMaskapai L);

#endif