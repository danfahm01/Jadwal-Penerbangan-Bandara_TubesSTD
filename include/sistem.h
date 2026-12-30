#ifndef SISTEM_H
#define SISTEM_H

// Modul sistem dan integrasi (Anggota 3)
// Menghubungkan MLL-00 (maskapai -> penerbangan) dengan BST jadwal.
// Urutan wajib: saat menambah MLL dulu baru BST, saat menghapus BST dulu baru MLL.

#include <iostream>
#include <string>
#include "penerbangan.h"
#include "maskapai.h"
#include "fitur_mll.h"
#include "bst.h"
#include "fitur_jadwal.h"

using namespace std;

// ---------- Fungsi yang disepakati di bagian 4 ----------
int  bacaJam();                                                     // input "07:30" -> 450
void isiDataAwal(ListParent &L, adrNode &root);
void tambahMaskapai(ListParent &L);
void tambahPenerbangan(ListParent &L, adrNode &root);
void hapusMaskapai(ListParent &L, adrNode &root, string kode);
void hapusRelasi(ListParent &L, adrNode &root, string kode, string nomor);
void batalkanPenerbangan(ListParent &L, adrNode &root, string nomor);
void delayPenerbangan(ListParent &L, adrNode &root, string nomor, int jamBaru);
void jalankanMenu(int pilihan, ListParent &L, adrNode &root);
void menuUtama(ListParent &L, adrNode &root);

// ---------- Fungsi bantu milik modul sistem ----------
string rapikanTeks(string s);                                       // buang spasi di awal dan akhir
string hurufBesar(string s);                                        // "bali" -> "BALI"
string bacaTeks(string prompt);                                     // satu baris, tidak boleh kosong
int    bacaAngka(string prompt, int minimal, int maksimal);
int    konversiJam(string s);                                       // "07:30" -> 450, tidak sah -> -1
bool   simpanPenerbangan(ListParent &L, adrNode &root, string kode, infotypeChild x);
void   tampilPenerbanganDiNode(adrNode N, ListParent L);

// ---------- Menu bertingkat: 1 = MLL, 2 = BST, 3 = Fitur ----------
void tampilMenuUtama();
void tampilMenuMLL();
void tampilMenuBST();
void tampilMenuFitur();
void jalankanMenuMLL(int pilihan, ListParent &L, adrNode &root);
void jalankanMenuBST(int pilihan, ListParent L, adrNode root);
void jalankanMenuFitur(int pilihan, ListParent &L, adrNode &root);
void menuMLL(ListParent &L, adrNode &root);
void menuBST(ListParent L, adrNode root);
void menuFitur(ListParent &L, adrNode &root);

#endif
