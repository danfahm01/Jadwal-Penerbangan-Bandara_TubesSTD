#include "../include/fitur_mll.h"

int hitungTujuan(ListParent L, string tujuan) {
    int jumlah = 0;
    adrParent P = L.first;

    while (P != NULL) {
        adrChild C = P->child.first;

        while (C != NULL) {
            if (C->info.tujuan == tujuan) {
                jumlah++;
            }

            C = C->next;
        }

        P = P->next;
    }

    return jumlah;
}

void maskapaiTerbanyak(ListParent L) {
    int maks = 0;
    adrParent P = L.first;

    while (P != NULL) {
        if (countChild(P->child) > maks) {
            maks = countChild(P->child);
        }

        P = P->next;
    }

    if (maks == 0) {
        cout << "Maskapai terbanyak : belum ada penerbangan." << endl;
    } else {
        cout << "Maskapai terbanyak (" << maks << " penerbangan):" << endl;
        P = L.first;

        while (P != NULL) {
            if (countChild(P->child) == maks) {
                cout << "  - " << P->info.nama
                     << " (" << P->info.kode << ")" << endl;
            }

            P = P->next;
        }
    }
}

void tujuanTerpopuler(ListParent L) {
    int maks = 0;
    string tujuan = "";
    adrParent P = L.first;

    while (P != NULL) {
        adrChild C = P->child.first;

        while (C != NULL) {
            int jumlah = hitungTujuan(L, C->info.tujuan);

            if (jumlah > maks) {
                maks = jumlah;
                tujuan = C->info.tujuan;
            }

            C = C->next;
        }

        P = P->next;
    }

    if (maks == 0) {
        cout << "Tujuan terpopuler  : belum ada penerbangan." << endl;
    } else {
        cout << "Tujuan terpopuler  : " << tujuan
             << " (" << maks << " penerbangan)" << endl;
    }
}

void cariAlternatif(ListParent L, string tujuan, string kodeAsal) {
    int jumlah = 0;
    adrParent P = L.first;

    cout << "Alternatif ke " << tujuan
         << " selain maskapai " << kodeAsal << ":" << endl;

    while (P != NULL) {
        if (P->info.kode != kodeAsal) {
            adrChild C = P->child.first;

            while (C != NULL) {
                if (C->info.tujuan == tujuan) {
                    cout << "  - " << C->info.nomor
                         << " | " << formatJam(C->info.jam)
                         << " | " << C->info.kapasitas << " kursi"
                         << " | " << P->info.nama << endl;

                    jumlah++;
                }

                C = C->next;
            }
        }

        P = P->next;
    }

    if (jumlah == 0) {
        cout << "  Tidak ada penerbangan alternatif." << endl;
    }
}
