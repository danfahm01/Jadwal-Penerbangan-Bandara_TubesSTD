#ifndef PENERBANGAN_H
#define PENERBANGAN_H

#include <string>

using namespace std;

struct infotypePenerbangan {
    string nomorPenerbangan;
    string tujuan;
    int jamBerangkat;
    int kapasitas;
};

typedef struct elmPenerbangan *adrPenerbangan;

struct elmPenerbangan {
    infotypePenerbangan info;
    adrPenerbangan next;
};

adrPenerbangan createPenerbangan(infotypePenerbangan data);

void insertLastPenerbangan(
    adrPenerbangan &first,
    adrPenerbangan P
);

adrPenerbangan searchPenerbangan(
    adrPenerbangan first,
    string nomorPenerbangan
);

void deletePenerbangan(
    adrPenerbangan &first,
    string nomorPenerbangan
);

void showPenerbangan(adrPenerbangan first);

#endif