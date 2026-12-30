#include "sistem.h"

// =====================================================================
//  Fungsi bantu input dan validasi
// =====================================================================

string rapikanTeks(string s) {
    // I.S. : s terdefinisi, mungkin diawali atau diakhiri spasi/tab/CR
    // F.S. : mengembalikan s tanpa spasi, tab, dan CR di awal maupun akhir
    int awal = 0;
    int akhir = (int) s.length() - 1;
    while (awal <= akhir && (s[awal] == ' ' || s[awal] == '\t' || s[awal] == '\r')) {
        awal++;
    }
    while (akhir >= awal && (s[akhir] == ' ' || s[akhir] == '\t' || s[akhir] == '\r')) {
        akhir--;
    }
    string hasil = "";
    if (awal <= akhir) {
        hasil = s.substr(awal, akhir - awal + 1);
    }
    return hasil;
}

string hurufBesar(string s) {
    // I.S. : s terdefinisi
    // F.S. : mengembalikan salinan s dengan semua huruf kecil diubah menjadi huruf besar
    int i = 0;
    while (i < (int) s.length()) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';
        }
        i++;
    }
    return s;
}

string bacaTeks(string prompt) {
    // I.S. : prompt terdefinisi
    // F.S. : mengembalikan satu baris input yang sudah dirapikan dan tidak kosong.
    //        Jika input habis (EOF), mengembalikan string kosong.
    string s = "";
    bool selesai = false;
    while (!selesai) {
        cout << prompt;
        if (!getline(cin, s)) {
            s = "";
            selesai = true;
        } else {
            s = rapikanTeks(s);
            if (s != "") {
                selesai = true;
            } else {
                cout << "  [!] Input tidak boleh kosong." << endl;
            }
        }
    }
    return s;
}

int bacaAngka(string prompt, int minimal, int maksimal) {
    // I.S. : prompt terdefinisi, minimal <= maksimal
    // F.S. : mengembalikan bilangan bulat dalam rentang [minimal, maksimal].
    //        Input diulang sampai sah. Jika input habis (EOF), mengembalikan minimal.
    int hasil = minimal;
    bool sah = false;
    bool habis = false;
    while (!sah && !habis) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) {
            habis = true;
        } else {
            s = rapikanTeks(s);
            bool digit = (s.length() > 0 && s.length() <= 6);
            int nilai = 0;
            int i = 0;
            while (digit && i < (int) s.length()) {
                if (s[i] >= '0' && s[i] <= '9') {
                    nilai = nilai * 10 + (s[i] - '0');
                } else {
                    digit = false;
                }
                i++;
            }
            if (!digit) {
                cout << "  [!] Masukkan angka bulat." << endl;
            } else if (nilai < minimal || nilai > maksimal) {
                cout << "  [!] Angka harus antara " << minimal << " dan " << maksimal << "." << endl;
            } else {
                hasil = nilai;
                sah = true;
            }
        }
    }
    return hasil;
}

int konversiJam(string s) {
    // I.S. : s terdefinisi, misalnya "07:30" atau "7:30"
    // F.S. : mengembalikan jumlah menit sejak 00:00 jika s berformat HH:MM atau H:MM
    //        dengan jam 0..23 dan menit 0..59. Jika tidak sah, mengembalikan -1.
    s = rapikanTeks(s);
    int hasil = -1;
    int posisi = (int) s.find(':');
    if (posisi == 1 || posisi == 2) {
        string bagianJam = s.substr(0, posisi);
        string bagianMenit = s.substr(posisi + 1);
        if (bagianMenit.length() == 2) {
            bool sah = true;
            int jam = 0;
            int menit = 0;
            int i = 0;
            while (sah && i < (int) bagianJam.length()) {
                if (bagianJam[i] >= '0' && bagianJam[i] <= '9') {
                    jam = jam * 10 + (bagianJam[i] - '0');
                } else {
                    sah = false;
                }
                i++;
            }
            i = 0;
            while (sah && i < (int) bagianMenit.length()) {
                if (bagianMenit[i] >= '0' && bagianMenit[i] <= '9') {
                    menit = menit * 10 + (bagianMenit[i] - '0');
                } else {
                    sah = false;
                }
                i++;
            }
            if (sah && jam <= 23 && menit <= 59) {
                hasil = jam * 60 + menit;
            }
        }
    }
    return hasil;
}

int bacaJam() {
    // I.S. : -
    // F.S. : mengembalikan jam yang sah (0..1439 menit) dari input berformat HH:MM.
    //        Input diulang sampai sah. Jika input habis (EOF), mengembalikan 0.
    int hasil = -1;
    bool habis = false;
    while (hasil == -1 && !habis) {
        cout << "Jam (HH:MM, 00:00-23:59) : ";
        string s;
        if (!getline(cin, s)) {
            habis = true;
            hasil = 0;
        } else {
            hasil = konversiJam(s);
            if (hasil == -1) {
                cout << "  [!] Format jam salah. Contoh yang benar: 07:30" << endl;
            }
        }
    }
    return hasil;
}

// =====================================================================
//  Operasi gabungan MLL + BST
// =====================================================================

bool simpanPenerbangan(ListParent &L, adrNode &root, string kode, infotypeChild x) {
    // I.S. : L dan root terdefinisi (mungkin kosong), x berisi data penerbangan baru
    // F.S. : jika maskapai kode ada dan nomor x belum dipakai, penerbangan disimpan
    //        ke MLL (insert first pada child maskapai) lalu ke BST, dan mengembalikan true.
    //        Jika tidak, tidak ada yang berubah dan mengembalikan false.
    bool berhasil = false;
    adrParent P = findParent(L, kode);
    if (P == nullptr) {
        cout << "  [!] Maskapai " << kode << " tidak ditemukan." << endl;
    } else if (findParentOfChild(L, x.nomor) != nullptr) {
        cout << "  [!] Nomor penerbangan " << x.nomor << " sudah dipakai." << endl;
    } else if (x.jam < 0 || x.jam > 1439) {
        cout << "  [!] Jam keberangkatan tidak sah." << endl;
    } else {
        adrChild C = createElmChild(x);
        insertFirstChild(P->child, C);   // MLL dulu
        insertNode(root, C);             // baru BST
        berhasil = true;
    }
    return berhasil;
}

void isiDataAwal(ListParent &L, adrNode &root) {
    // I.S. : L dan root terdefinisi
    // F.S. : maskapai GA, JT, QG dan tujuh penerbangan data uji (bagian 7)
    //        masuk ke MLL dan BST sesuai urutan yang ditentukan
    infotypeParent p;
    p.kode = "GA"; p.nama = "Garuda Indonesia"; p.negara = "INDONESIA";
    if (findParent(L, p.kode) == nullptr) {
        insertLastParent(L, createElmParent(p));
    }
    p.kode = "JT"; p.nama = "Lion Air"; p.negara = "INDONESIA";
    if (findParent(L, p.kode) == nullptr) {
        insertLastParent(L, createElmParent(p));
    }
    p.kode = "QG"; p.nama = "Citilink"; p.negara = "INDONESIA";
    if (findParent(L, p.kode) == nullptr) {
        insertLastParent(L, createElmParent(p));
    }

    infotypeChild x;
    x.kapasitas = 180;
    x.nomor = "GA101"; x.tujuan = "BALI";     x.jam = 420; simpanPenerbangan(L, root, "GA", x);
    x.nomor = "JT501"; x.tujuan = "BALI";     x.jam = 440; simpanPenerbangan(L, root, "JT", x);
    x.nomor = "QG701"; x.tujuan = "BALI";     x.jam = 480; simpanPenerbangan(L, root, "QG", x);
    x.nomor = "GA202"; x.tujuan = "MEDAN";    x.jam = 600; simpanPenerbangan(L, root, "GA", x);
    x.nomor = "JT502"; x.tujuan = "MEDAN";    x.jam = 420; simpanPenerbangan(L, root, "JT", x);
    x.nomor = "GA303"; x.tujuan = "SURABAYA"; x.jam = 300; simpanPenerbangan(L, root, "GA", x);
    x.nomor = "QG702"; x.tujuan = "BALI";     x.jam = 450; simpanPenerbangan(L, root, "QG", x);

    cout << "Data awal dimuat: 3 maskapai, 7 penerbangan." << endl;
}

void tambahMaskapai(ListParent &L) {
    // I.S. : L terdefinisi
    // F.S. : jika kode belum dipakai, maskapai baru masuk di akhir list (insert last).
    //        Jika kode sudah ada, L tidak berubah.
    cout << "\n--- Tambah Maskapai ---" << endl;
    infotypeParent x;
    x.kode = hurufBesar(bacaTeks("Kode maskapai : "));
    if (findParent(L, x.kode) != nullptr) {
        cout << "  [!] Kode maskapai " << x.kode << " sudah terdaftar." << endl;
    } else {
        x.nama = bacaTeks("Nama maskapai : ");
        x.negara = hurufBesar(bacaTeks("Negara        : "));
        insertLastParent(L, createElmParent(x));
        cout << "Maskapai " << x.kode << " (" << x.nama << ") berhasil ditambahkan." << endl;
    }
}

void tambahPenerbangan(ListParent &L, adrNode &root) {
    // I.S. : L dan root terdefinisi
    // F.S. : jika maskapai ada dan nomor belum dipakai, penerbangan baru masuk ke MLL
    //        lalu ke BST, kemudian diperiksa slot bentroknya (hanya peringatan)
    cout << "\n--- Tambah Penerbangan ---" << endl;
    if (L.first == nullptr) {
        cout << "  [!] Belum ada maskapai. Tambahkan maskapai dulu." << endl;
    } else {
        string kode = hurufBesar(bacaTeks("Kode maskapai     : "));
        if (findParent(L, kode) == nullptr) {
            cout << "  [!] Maskapai " << kode << " tidak ditemukan." << endl;
        } else {
            infotypeChild x;
            x.nomor = hurufBesar(bacaTeks("Nomor penerbangan : "));
            if (findParentOfChild(L, x.nomor) != nullptr) {
                cout << "  [!] Nomor penerbangan " << x.nomor << " sudah dipakai." << endl;
            } else {
                x.tujuan = hurufBesar(bacaTeks("Tujuan            : "));
                x.jam = bacaJam();
                x.kapasitas = bacaAngka("Kapasitas (1-1000) : ", 1, 1000);
                if (simpanPenerbangan(L, root, kode, x)) {
                    cout << "Penerbangan " << x.nomor << " ke " << x.tujuan
                         << " pukul " << formatJam(x.jam) << " berhasil ditambahkan." << endl;
                    adrChild C = findChild(findParent(L, kode)->child, x.nomor);
                    int bentrok = cekBentrok(root, C);
                    if (bentrok > 0) {
                        cout << "  [Peringatan] " << x.nomor << " bentrok dengan " << bentrok
                             << " penerbangan lain (selisih < 30 menit). Data tetap disimpan." << endl;
                    }
                }
            }
        }
    }
}

void hapusMaskapai(ListParent &L, adrNode &root, string kode) {
    // I.S. : L dan root terdefinisi, kode adalah kode maskapai yang ingin dihapus
    // F.S. : jika maskapai ada, semua penerbangannya dihapus dari BST lebih dulu,
    //        lalu maskapai beserta seluruh child-nya dihapus dari MLL
    adrParent P = findParent(L, kode);
    if (P == nullptr) {
        cout << "  [!] Maskapai " << kode << " tidak ditemukan." << endl;
    } else {
        int jumlah = countChild(P->child);
        adrChild C = P->child.first;
        while (C != nullptr) {
            deleteFlight(root, C);       // BST dulu
            C = C->next;
        }
        deleteParent(L, kode);           // baru MLL
        cout << "Maskapai " << kode << " dan " << jumlah
             << " penerbangannya dihapus dari MLL dan BST." << endl;
    }
}

void hapusRelasi(ListParent &L, adrNode &root, string kode, string nomor) {
    // I.S. : L dan root terdefinisi, kode dan nomor terdefinisi
    // F.S. : jika nomor berelasi dengan kode, relasinya dilepas. Pengguna memilih:
    //        (1) penerbangan dipindah ke maskapai lain; BST tidak berubah karena
    //            pointer penerbangan tetap sama, atau
    //        (2) penerbangan dibatalkan; dihapus dari BST lalu dari MLL.
    //        Jika tidak berelasi atau dibatalkan pengguna, tidak ada yang berubah.
    if (!isRelated(L, kode, nomor)) {
        cout << "  [!] Penerbangan " << nomor << " tidak berelasi dengan maskapai " << kode << "." << endl;
    } else {
        cout << "Di MLL-00 setiap penerbangan wajib punya satu maskapai." << endl;
        cout << "  1. Pindahkan " << nomor << " ke maskapai lain" << endl;
        cout << "  2. Batalkan penerbangan " << nomor << endl;
        cout << "  0. Batal" << endl;
        int pilih = bacaAngka("Pilihan : ", 0, 2);
        if (pilih == 1) {
            string kodeBaru = hurufBesar(bacaTeks("Kode maskapai tujuan : "));
            adrParent PBaru = findParent(L, kodeBaru);
            if (PBaru == nullptr) {
                cout << "  [!] Maskapai " << kodeBaru << " tidak ditemukan." << endl;
            } else if (kodeBaru == kode) {
                cout << "  [!] Maskapai tujuan sama dengan maskapai asal." << endl;
            } else {
                adrChild C = nullptr;
                detachChild(findParent(L, kode)->child, nomor, C);
                insertFirstChild(PBaru->child, C);
                cout << "Relasi " << kode << " - " << nomor << " dihapus. "
                     << nomor << " sekarang dioperasikan " << kodeBaru << "." << endl;
            }
        } else if (pilih == 2) {
            batalkanPenerbangan(L, root, nomor);
        } else {
            cout << "Hapus relasi dibatalkan." << endl;
        }
    }
}

void batalkanPenerbangan(ListParent &L, adrNode &root, string nomor) {
    // I.S. : L dan root terdefinisi, nomor terdefinisi
    // F.S. : jika penerbangan ada, ia dihapus dari BST lebih dulu (penerbangan lain
    //        di jam yang sama tetap ada), lalu dihapus dari MLL dan memorinya dibebaskan
    adrParent P = findParentOfChild(L, nomor);
    if (P == nullptr) {
        cout << "  [!] Penerbangan " << nomor << " tidak ditemukan." << endl;
    } else {
        adrChild C = findChild(P->child, nomor);
        string jam = formatJam(C->info.jam);
        deleteFlight(root, C);           // BST dulu
        deleteChild(P->child, nomor);    // baru MLL
        cout << "Penerbangan " << nomor << " (" << P->info.kode << ", " << jam
             << ") dibatalkan dan dihapus dari MLL dan BST." << endl;
    }
}

void delayPenerbangan(ListParent &L, adrNode &root, string nomor, int jamBaru) {
    // I.S. : L dan root terdefinisi, nomor terdefinisi, jamBaru dalam menit
    // F.S. : jika penerbangan ada dan jamBaru lebih lambat dari jam lama pada hari yang
    //        sama, penerbangan dilepas dari node jam lama, jamnya diubah, lalu dimasukkan
    //        ke node jam baru di BST, kemudian diperiksa slot bentroknya.
    //        Jika tidak sah (termasuk melewati tengah malam), tidak ada yang berubah.
    adrParent P = findParentOfChild(L, nomor);
    if (P == nullptr) {
        cout << "  [!] Penerbangan " << nomor << " tidak ditemukan." << endl;
    } else {
        adrChild C = findChild(P->child, nomor);
        int jamLama = C->info.jam;
        if (jamBaru < 0 || jamBaru > 1439) {
            cout << "  [!] Jam baru tidak sah. Delay melewati tengah malam ditolak." << endl;
        } else if (jamBaru <= jamLama) {
            cout << "  [!] Jam baru harus lebih lambat dari " << formatJam(jamLama)
                 << ". Delay melewati tengah malam ditolak." << endl;
        } else {
            deleteFlight(root, C);       // selagi jamnya masih jam lama
            C->info.jam = jamBaru;
            insertNode(root, C);
            cout << "Penerbangan " << nomor << " ditunda dari " << formatJam(jamLama)
                 << " ke " << formatJam(jamBaru) << " (" << (jamBaru - jamLama) << " menit)." << endl;
            int bentrok = cekBentrok(root, C);
            if (bentrok > 0) {
                cout << "  [Peringatan] " << nomor << " bentrok dengan " << bentrok
                     << " penerbangan lain (selisih < 30 menit)." << endl;
            }
        }
    }
}

// =====================================================================
//  Tampilan dan menu
// =====================================================================

void tampilPenerbanganDiNode(adrNode N, ListParent L) {
    // I.S. : N menunjuk node BST (tidak nullptr), L terdefinisi
    // F.S. : semua penerbangan pada jam node N tampil beserta nama maskapainya
    cout << "Penerbangan pukul " << formatJam(N->info.key) << ":" << endl;
    adrRef R = N->info.firstRef;
    while (R != nullptr) {
        adrChild C = R->flight;
        adrParent P = findParentOfChild(L, C->info.nomor);
        string maskapai = "-";
        if (P != nullptr) {
            maskapai = P->info.nama;
        }
        cout << "  " << C->info.nomor << "  " << C->info.tujuan
             << "  (" << maskapai << ", kapasitas " << C->info.kapasitas << ")" << endl;
        R = R->next;
    }
}

void tampilMenuUtama() {
    // I.S. : -
    // F.S. : daftar menu utama tampil di layar
    cout << "\n==================================================" << endl;
    cout << "     AIRPORT MANAGEMENT SYSTEM - JADWAL BANDARA" << endl;
    cout << "==================================================" << endl;
    cout << "  1. DATA MASKAPAI & PENERBANGAN (MLL)" << endl;
    cout << "  2. JADWAL (BST)" << endl;
    cout << "  3. FITUR" << endl;
    cout << "  0. Keluar" << endl;
    cout << "--------------------------------------------------" << endl;
}

void tampilMenuMLL() {
    // I.S. : -
    // F.S. : daftar submenu MLL tampil di layar
    cout << "\n======= DATA MASKAPAI & PENERBANGAN (MLL) ========" << endl;
    cout << "  1. Tambah maskapai" << endl;
    cout << "  2. Tambah penerbangan" << endl;
    cout << "  3. Tampilkan maskapai beserta penerbangannya" << endl;
    cout << "  4. Tampilkan penerbangan beserta maskapainya" << endl;
    cout << "  5. Cari maskapai" << endl;
    cout << "  6. Cari penerbangan" << endl;
    cout << "  7. Cek relasi maskapai - penerbangan" << endl;
    cout << "  0. Kembali ke menu utama" << endl;
    cout << "--------------------------------------------------" << endl;
}

void tampilMenuBST() {
    // I.S. : -
    // F.S. : daftar submenu BST tampil di layar
    cout << "\n================== JADWAL (BST) ==================" << endl;
    cout << "  1. Jadwal keberangkatan terurut" << endl;
    cout << "  2. Penerbangan dalam rentang jam" << endl;
    cout << "  3. Cari jadwal berdasarkan jam" << endl;
    cout << "  4. Traversal in-order, pre-order, post-order" << endl;
    cout << "  5. Statistik BST (min, max, tinggi, jumlah node)" << endl;
    cout << "  0. Kembali ke menu utama" << endl;
    cout << "--------------------------------------------------" << endl;
}

void tampilMenuFitur() {
    // I.S. : -
    // F.S. : daftar submenu fitur tampil di layar
    cout << "\n===================== FITUR ======================" << endl;
    cout << "  1. Maskapai terbanyak & tujuan terpopuler" << endl;
    cout << "  2. Penerbangan alternatif dari maskapai lain" << endl;
    cout << "  3. Cek slot bentrok sebuah penerbangan" << endl;
    cout << "  4. Delay penerbangan" << endl;
    cout << "  5. Batalkan / hapus penerbangan" << endl;
    cout << "  6. Hapus relasi maskapai - penerbangan" << endl;
    cout << "  7. Hapus maskapai" << endl;
    cout << "  0. Kembali ke menu utama" << endl;
    cout << "--------------------------------------------------" << endl;
}

void jalankanMenuMLL(int pilihan, ListParent &L, adrNode &root) {
    // I.S. : pilihan adalah nomor submenu 0..7, L dan root terdefinisi
    // F.S. : aksi MLL sesuai pilihan dijalankan; L dan root mungkin berubah
    if (pilihan == 1) {
        tambahMaskapai(L);

    } else if (pilihan == 2) {
        tambahPenerbangan(L, root);

    } else if (pilihan == 3) {
        cout << "\n--- Maskapai beserta Penerbangannya ---" << endl;
        showAllParent(L);

    } else if (pilihan == 4) {
        cout << "\n--- Penerbangan beserta Maskapainya ---" << endl;
        showAllChild(L);

    } else if (pilihan == 5) {
        string kode = hurufBesar(bacaTeks("Kode maskapai : "));
        adrParent P = findParent(L, kode);
        if (P == nullptr) {
            cout << "  [!] Maskapai " << kode << " tidak ditemukan." << endl;
        } else {
            cout << "Kode   : " << P->info.kode << endl;
            cout << "Nama   : " << P->info.nama << endl;
            cout << "Negara : " << P->info.negara << endl;
            cout << "Jumlah penerbangan : " << countChild(P->child) << endl;
            showListChild(P->child);
        }

    } else if (pilihan == 6) {
        string nomor = hurufBesar(bacaTeks("Nomor penerbangan : "));
        adrParent P = findParentOfChild(L, nomor);
        if (P == nullptr) {
            cout << "  [!] Penerbangan " << nomor << " tidak ditemukan." << endl;
        } else {
            adrChild C = findChild(P->child, nomor);
            cout << "Nomor     : " << C->info.nomor << endl;
            cout << "Tujuan    : " << C->info.tujuan << endl;
            cout << "Jam       : " << formatJam(C->info.jam) << endl;
            cout << "Kapasitas : " << C->info.kapasitas << endl;
            cout << "Maskapai  : " << P->info.kode << " - " << P->info.nama << endl;
            cout << "Jumlah maskapai yang mengoperasikan : "
                 << countParentOfChild(L, nomor) << endl;
        }

    } else if (pilihan == 7) {
        string kode = hurufBesar(bacaTeks("Kode maskapai     : "));
        string nomor = hurufBesar(bacaTeks("Nomor penerbangan : "));
        if (isRelated(L, kode, nomor)) {
            cout << nomor << " dioperasikan oleh " << kode << " (berelasi)." << endl;
        } else {
            cout << nomor << " tidak dioperasikan oleh " << kode << " (tidak berelasi)." << endl;
        }
    }
}

void jalankanMenuBST(int pilihan, ListParent L, adrNode root) {
    // I.S. : pilihan adalah nomor submenu 0..5, L dan root terdefinisi
    // F.S. : aksi BST sesuai pilihan dijalankan; L dan root tidak berubah
    if (pilihan == 1) {
        cout << "\n--- Jadwal Keberangkatan Terurut ---" << endl;
        tampilJadwal(root, L);

    } else if (pilihan == 2) {
        cout << "Jam awal." << endl;
        int awal = bacaJam();
        cout << "Jam akhir." << endl;
        int akhir = bacaJam();
        if (awal > akhir) {
            cout << "  [!] Jam awal harus lebih kecil atau sama dengan jam akhir." << endl;
        } else {
            cout << "\n--- Penerbangan " << formatJam(awal) << " s.d. " << formatJam(akhir) << " ---" << endl;
            tampilRentang(root, L, awal, akhir);
        }

    } else if (pilihan == 3) {
        int jam = bacaJam();
        adrNode N = findNode(root, jam);
        if (N == nullptr) {
            cout << "Tidak ada penerbangan pukul " << formatJam(jam) << "." << endl;
        } else {
            tampilPenerbanganDiNode(N, L);
        }

    } else if (pilihan == 4) {
        if (root == nullptr) {
            cout << "Jadwal masih kosong." << endl;
        } else {
            cout << "In-order   : "; inOrder(root);   cout << endl;
            cout << "Pre-order  : "; preOrder(root);  cout << endl;
            cout << "Post-order : "; postOrder(root); cout << endl;
        }

    } else if (pilihan == 5) {
        if (root == nullptr) {
            cout << "Jadwal masih kosong. Tinggi 0, jumlah node 0." << endl;
        } else {
            cout << "Paling awal (min)  : " << formatJam(findMin(root)->info.key) << endl;
            cout << "Paling akhir (max) : " << formatJam(findMax(root)->info.key) << endl;
            cout << "Tinggi pohon       : " << treeHeight(root) << endl;
            cout << "Jumlah node (jam)  : " << countNode(root) << endl;
        }
    }
}

void jalankanMenuFitur(int pilihan, ListParent &L, adrNode &root) {
    // I.S. : pilihan adalah nomor submenu 0..7, L dan root terdefinisi
    // F.S. : fitur sesuai pilihan dijalankan; L dan root mungkin berubah
    if (pilihan == 1) {
        maskapaiTerbanyak(L);
        tujuanTerpopuler(L);

    } else if (pilihan == 2) {
        string tujuan = hurufBesar(bacaTeks("Tujuan                    : "));
        string kodeAsal = hurufBesar(bacaTeks("Kode maskapai yang dihindari : "));
        cariAlternatif(L, tujuan, kodeAsal);

    } else if (pilihan == 3) {
        string nomor = hurufBesar(bacaTeks("Nomor penerbangan : "));
        adrParent P = findParentOfChild(L, nomor);
        if (P == nullptr) {
            cout << "  [!] Penerbangan " << nomor << " tidak ditemukan." << endl;
        } else {
            int bentrok = cekBentrok(root, findChild(P->child, nomor));
            if (bentrok == 0) {
                cout << nomor << " tidak bentrok dengan penerbangan lain." << endl;
            } else {
                cout << nomor << " bentrok dengan " << bentrok << " penerbangan (selisih < 30 menit)." << endl;
            }
        }

    } else if (pilihan == 4) {
        string nomor = hurufBesar(bacaTeks("Nomor penerbangan yang ditunda : "));
        if (findParentOfChild(L, nomor) == nullptr) {
            cout << "  [!] Penerbangan " << nomor << " tidak ditemukan." << endl;
        } else {
            cout << "Masukkan jam keberangkatan baru." << endl;
            int jamBaru = bacaJam();
            delayPenerbangan(L, root, nomor, jamBaru);
        }

    } else if (pilihan == 5) {
        string nomor = hurufBesar(bacaTeks("Nomor penerbangan yang dibatalkan : "));
        batalkanPenerbangan(L, root, nomor);

    } else if (pilihan == 6) {
        string kode = hurufBesar(bacaTeks("Kode maskapai     : "));
        string nomor = hurufBesar(bacaTeks("Nomor penerbangan : "));
        hapusRelasi(L, root, kode, nomor);

    } else if (pilihan == 7) {
        string kode = hurufBesar(bacaTeks("Kode maskapai yang dihapus : "));
        hapusMaskapai(L, root, kode);
    }
}

void menuMLL(ListParent &L, adrNode &root) {
    // I.S. : L dan root terdefinisi
    // F.S. : submenu tampil berulang sampai pengguna memilih 0 (kembali ke menu utama)
    int pilihan = 0;
    do {
        tampilMenuMLL();
        pilihan = bacaAngka("Pilih menu MLL (0-7) : ", 0, 7);
        jalankanMenuMLL(pilihan, L, root);
    } while (pilihan != 0);
}

void menuBST(ListParent L, adrNode root) {
    // I.S. : L dan root terdefinisi
    // F.S. : submenu tampil berulang sampai pengguna memilih 0 (kembali ke menu utama)
    int pilihan = 0;
    do {
        tampilMenuBST();
        pilihan = bacaAngka("Pilih menu BST (0-5) : ", 0, 5);
        jalankanMenuBST(pilihan, L, root);
    } while (pilihan != 0);
}

void menuFitur(ListParent &L, adrNode &root) {
    // I.S. : L dan root terdefinisi
    // F.S. : submenu tampil berulang sampai pengguna memilih 0 (kembali ke menu utama)
    int pilihan = 0;
    do {
        tampilMenuFitur();
        pilihan = bacaAngka("Pilih menu Fitur (0-7) : ", 0, 7);
        jalankanMenuFitur(pilihan, L, root);
    } while (pilihan != 0);
}

void jalankanMenu(int pilihan, ListParent &L, adrNode &root) {
    // I.S. : pilihan adalah nomor menu utama 0..3, L dan root terdefinisi
    // F.S. : submenu sesuai pilihan dijalankan; L dan root mungkin berubah
    if (pilihan == 1) {
        menuMLL(L, root);
    } else if (pilihan == 2) {
        menuBST(L, root);
    } else if (pilihan == 3) {
        menuFitur(L, root);
    } else if (pilihan == 0) {
        cout << "Terima kasih. Program selesai." << endl;
    }
}

void menuUtama(ListParent &L, adrNode &root) {
    // I.S. : L dan root terdefinisi
    // F.S. : menu utama tampil berulang sampai pengguna memilih 0 (keluar)
    int pilihan = 0;
    do {
        tampilMenuUtama();
        pilihan = bacaAngka("Pilih menu (0-3) : ", 0, 3);
        jalankanMenu(pilihan, L, root);
    } while (pilihan != 0);
}
