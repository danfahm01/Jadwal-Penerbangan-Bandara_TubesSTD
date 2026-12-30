#include "sistem.h"

int main() {
    // I.S. : -
    // F.S. : MLL maskapai dan BST jadwal dibuat kosong, data awal dimuat bila diminta,
    //        lalu menu utama berjalan sampai pengguna memilih keluar
    ListParent L;
    adrNode root;
    createListParent(L);
    createTree(root);

    cout << "==================================================" << endl;
    cout << "     AIRPORT MANAGEMENT SYSTEM - JADWAL BANDARA" << endl;
    cout << "==================================================" << endl;
    cout << "Muat data awal untuk uji dan demo?" << endl;
    cout << "  1. Ya" << endl;
    cout << "  0. Tidak, mulai dari kosong" << endl;
    int muat = bacaAngka("Pilihan : ", 0, 1);
    if (muat == 1) {
        isiDataAwal(L, root);
    }

    menuUtama(L, root);
    return 0;
}
