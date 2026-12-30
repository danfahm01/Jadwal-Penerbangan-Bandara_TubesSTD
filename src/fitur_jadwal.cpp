#include "fitur_jadwal.h"

string kolomJadwal(string s, int lebar) {
    // I.S. : s sembarang, lebar >= 0
    // F.S. : mengembalikan s yang ditambah spasi di kanan sampai panjangnya minimal lebar
    while ((int) s.length() < lebar) {
        s += " ";
    }
    return s;
}

void cetakHeaderJadwal() {
    // I.S. : -
    // F.S. : judul kolom tabel jadwal tampil di layar
    cout << kolomJadwal("Jam", 7) << kolomJadwal("Nomor", 8) << kolomJadwal("Tujuan", 12)
         << kolomJadwal("Kursi", 7) << "Maskapai" << endl;
    cout << "---------------------------------------------------" << endl;
}

int cetakBarisJadwal(adrNode root, ListParent L, int awal, int akhir) {
    // I.S. : root mungkin kosong, 0 <= awal <= akhir <= 1439
    // F.S. : semua penerbangan dengan jam di [awal, akhir] tampil terurut naik (in-order);
    //        mengembalikan jumlah penerbangan yang ditampilkan
    if (root == nullptr) {
        return 0;
    }
    int n = 0;
    if (root->info.key > awal) {
        n += cetakBarisJadwal(root->left, L, awal, akhir);
    }
    if (root->info.key >= awal && root->info.key <= akhir) {
        adrRef R = root->info.firstRef;
        while (R != nullptr) {
            adrChild C = R->flight;
            adrParent P = findParentOfChild(L, C->info.nomor);
            cout << kolomJadwal(formatJam(root->info.key), 7)
                 << kolomJadwal(C->info.nomor, 8)
                 << kolomJadwal(C->info.tujuan, 12)
                 << kolomJadwal(to_string(C->info.kapasitas), 7);
            if (P != nullptr) {
                cout << P->info.nama;
            } else {
                cout << "-";
            }
            cout << endl;
            n++;
            R = R->next;
        }
    }
    if (root->info.key < akhir) {
        n += cetakBarisJadwal(root->right, L, awal, akhir);
    }
    return n;
}

void tampilJadwal(adrNode root, ListParent L) {
    // I.S. : root mungkin kosong, L terdefinisi
    // F.S. : seluruh jadwal keberangkatan tampil terurut berdasarkan jam
    cetakHeaderJadwal();
    int n = cetakBarisJadwal(root, L, 0, 1439);
    if (n == 0) {
        cout << "(jadwal kosong)" << endl;
    } else {
        cout << "Total: " << n << " penerbangan" << endl;
    }
}

void tampilRentang(adrNode root, ListParent L, int awal, int akhir) {
    // I.S. : root mungkin kosong, L terdefinisi, awal <= akhir
    // F.S. : penerbangan dengan jam di antara awal dan akhir (inklusif) tampil terurut
    cetakHeaderJadwal();
    int n = cetakBarisJadwal(root, L, awal, akhir);
    if (n == 0) {
        cout << "(tidak ada penerbangan di rentang ini)" << endl;
    } else {
        cout << "Total: " << n << " penerbangan" << endl;
    }
}

int hitungBentrok(adrNode root, adrChild C) {
    // I.S. : root mungkin kosong, C menunjuk penerbangan yang sudah ada di BST
    // F.S. : setiap penerbangan lain yang selisih jamnya kurang dari 30 menit dari C
    //        tampil sebagai peringatan; mengembalikan jumlahnya
    if (root == nullptr) {
        return 0;
    }
    int n = 0;
    int jam = C->info.jam;
    if (root->info.key > jam - 30) {
        n += hitungBentrok(root->left, C);
    }
    int selisih = root->info.key - jam;
    if (selisih < 0) {
        selisih = -selisih;
    }
    if (selisih < 30) {
        adrRef R = root->info.firstRef;
        while (R != nullptr) {
            if (R->flight != C) {
                cout << "  - " << C->info.nomor << " bentrok dengan " << R->flight->info.nomor
                     << " pukul " << formatJam(root->info.key)
                     << " (selisih " << selisih << " menit)" << endl;
                n++;
            }
            R = R->next;
        }
    }
    if (root->info.key < jam + 30) {
        n += hitungBentrok(root->right, C);
    }
    return n;
}

int cekBentrok(adrNode root, adrChild C) {
    // I.S. : root mungkin kosong, C menunjuk penerbangan yang sudah ada di BST
    // F.S. : rincian penerbangan yang selisihnya kurang dari 30 menit dari C tampil,
    //        lalu mengembalikan jumlahnya. Ringkasannya ditampilkan oleh modul sistem
    return hitungBentrok(root, C);
}
