#ifndef FITUR_JADWAL_H
#define FITUR_JADWAL_H

// Modul fitur jadwal penerbangan
// Dibuat oleh: Dimas

#include "bst.h"
#include "maskapai.h"

void tampilJadwal(adrNode root, ListParent L);                     // L dipakai untuk nama maskapai
void tampilRentang(adrNode root, ListParent L, int awal, int akhir);
int  cekBentrok(adrNode root, adrChild C);                         // jumlah penerbangan yang bentrok

// Pembantu
string kolomJadwal(string s, int lebar);                             // rata kiri selebar kolom
void cetakHeaderJadwal();
int  cetakBarisJadwal(adrNode root, ListParent L, int awal, int akhir);
int  hitungBentrok(adrNode root, adrChild C);

#endif
