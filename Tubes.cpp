#include "Tubes.h"
#include <iostream>

using namespace std;

void createListPenumpang(ListPenumpang& LP){
    LP.first = nullptr;
}

void createListMerah(ListMerah& LM){
    LM.first = nullptr;
}

void createListTerlarang(ListTerlarang& LT){
    LT.first = nullptr;
}

addressPenumpang allocatePenumpang(string id, string nama){
    addressPenumpang p = new Penumpang;
    p->id = id;
    p->nama = nama;
    p->firstKoper = nullptr;
    p->next = nullptr;

    return p;
}

addressKoper allocateKoper(string kode){
    addressKoper k = new Koper;
    k->kode = kode;
    k->firstBarang = nullptr;
    k->next = nullptr;

    return k;
}

addressBarang allocateBarang(string nama, int poin, string status, string pelanggaran){
    addressBarang b = new Barang;
    b->nama = nama;
    b->poin = poin;
    b->status = status;
    b->pelanggaran = pelanggaran;
    b->next = nullptr;

    return b;
}

addressMerah allocateMerah(addressBarang dataBarang){
    addressMerah m = new NodeMerah;
    m->data = dataBarang;
    m->next = nullptr;

    return m;
}

addressTerlarang allocateTerlarang(string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran){
    addressTerlarang t = new NodeTerlarang;
    t->idPenumpang = idPenumpang;
    t->namaPenumpang = namaPenumpang;
    t->kodeKoper = kodeKoper;
    t->namaBarang = namaBarang;
    t->poin = poin;
    t->pelanggaran = pelanggaran;
    t->next = nullptr;

    return t;
}

addressPenumpang findPenumpang(ListPenumpang LP, string id){
    addressPenumpang p = LP.first;
    while (p != nullptr) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

addressKoper findKoper(addressPenumpang p, string kode){
    if (p == nullptr) {
        return nullptr;
    }
    addressKoper k = p->firstKoper;
    while (k != nullptr) {
        if (k->kode == kode) {
            return k;
        }
        k = k->next;
    }
    return nullptr;
}

addressBarang findBarang(addressKoper k, string nama){
    if (k == nullptr) {
        return nullptr;
    }
    addressBarang b = k->firstBarang;
    while (b != nullptr) {
        if (b->nama == nama) {
            return b;
        }
        b = b->next;
    }
    return nullptr;
}

bool isInListMerah(ListMerah LM, addressBarang b){
    addressMerah m = LM.first;

    while (m != nullptr) {
        if (m->data == b) {
            return true;
        }
        m = m->next;
    }
    return false;
}

bool findPemilikBarang(ListPenumpang LP, addressBarang x, addressPenumpang& pemilikP, addressKoper& pemilikK){
    pemilikP = nullptr;
    pemilikK = nullptr;
    addressPenumpang p = LP.first;
    while (p != nullptr) {
        addressKoper k = p->firstKoper;
        while (k != nullptr) {
            addressBarang b = k->firstBarang;
            while (b != nullptr) {
                if (b == x) {
                    pemilikP = p;
                    pemilikK = k;
                    return true;
                }
                b = b->next;
            }
            k = k->next;
        }
        p = p->next;
    }
    return false;
}

bool insertPenumpang(ListPenumpang& LP, string id, string nama){
    if (findPenumpang(LP, id) != nullptr) {
        cout << "ID penumpang sudah terdaftar." << endl;
        return false;
    }

    addressPenumpang p = allocatePenumpang(id, nama);
    if (LP.first == nullptr) {
        LP.first = p;
    } else {
        addressPenumpang posisi = LP.first;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = p;
    }
    return true;
}

void showAllPenumpang(ListPenumpang LP){
    cout << "\nDaftar Penumpang:" << endl;
    if (LP.first == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressPenumpang p = LP.first;
    int no = 1;
    while (p != nullptr) {
        cout << no << ". " << p->id << " - " << p->nama << endl;
        p = p->next;
        no++;
    }
}

bool insertKoper(ListPenumpang& LP, string idPenumpang, string kodeKoper){
    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return false;
    }
    if (findKoper(p, kodeKoper) != nullptr) {
        cout << "Kode koper sudah ada." << endl;
        return false;
    }

    addressKoper k = allocateKoper(kodeKoper);
    if (p->firstKoper == nullptr) {
        p->firstKoper = k;
    } else {
        addressKoper posisi = p->firstKoper;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = k;
    }
    return true;
}

void showKoperPenumpang(ListPenumpang LP, string idPenumpang){
    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return;
    }

    cout << "\nDaftar Koper (" << p->nama << "):" << endl;
    if (p->firstKoper == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressKoper k = p->firstKoper;
    int no = 1;
    while (k != nullptr) {
        cout << no << ". " << k->kode << endl;
        k = k->next;
        no++;
    }
}

bool insertBarang(ListPenumpang& LP, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poin){
    if (poin < 1 || poin > 3) {
        cout << "Poin harus 1, 2, atau 3." << endl;
        return false;
    }

    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return false;
    }

    addressKoper k = findKoper(p, kodeKoper);
    if (k == nullptr) {
        cout << "Koper tidak ditemukan." << endl;
        return false;
    }

    if (findBarang(k, namaBarang) != nullptr) {
        cout << "Barang sudah ada di dalam koper." << endl;
        return false;
    }

    string status;
    string pelanggaran;

    if (poin == 1) {
        status = "Lampu Hijau";
        pelanggaran = "Aman";
    } else if (poin == 2) {
        status = "Kategori Merah";
        pelanggaran = "Sitaan";
    } else {
        status = "Kategori Merah";
        pelanggaran = "Terlarang";
    }

    addressBarang b = allocateBarang(namaBarang, poin, status, pelanggaran);

    if (k->firstBarang == nullptr) {
        k->firstBarang = b;
    } else {
        addressBarang posisi = k->firstBarang;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = b;
    }

    if (poin >= 2) {
        insertMerah(LM, b);
    }

    return true;
}

void showBarangKoper(ListPenumpang LP, string idPenumpang, string kodeKoper){
    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return;
    }

    addressKoper k = findKoper(p, kodeKoper);
    if (k == nullptr) {
        cout << "Koper tidak ditemukan." << endl;
        return;
    }

    cout << "\nIsi Koper " << k->kode << ":" << endl;
    if (k->firstBarang == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressBarang b = k->firstBarang;
    int no = 1;
    while (b != nullptr) {
        cout << no << ". " << b->nama << " (Poin " << b->poin << " - " << b->status << ", " << b->pelanggaran << ")" << endl;
        b = b->next;
        no++;
    }
}

void insertMerah(ListMerah& LM, addressBarang B){
    if (B == nullptr || isInListMerah(LM, B)) {
        return;
    }

    addressMerah m = allocateMerah(B);
    if (LM.first == nullptr) {
        LM.first = m;
    } else {
        addressMerah posisi = LM.first;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = m;
    }
}

void deleteMerahByBarang(ListMerah& LM, addressBarang B){
    if (LM.first == nullptr || B == nullptr) {
        return;
    }

    if (LM.first->data == B) {
        addressMerah del = LM.first;
        LM.first = del->next;
        delete del;
        return;
    }

    addressMerah prev = LM.first;
    addressMerah posisi = LM.first->next;
    while (posisi != nullptr) {
        if (posisi->data == B) {
            prev->next = posisi->next;
            delete posisi;
            return;
        }
        prev = posisi;
        posisi = posisi->next;
    }
}

void showListMerah(ListPenumpang LP, ListMerah LM){
    cout << "\nList Kategori Merah:" << endl;
    if (LM.first == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressMerah m = LM.first;
    int no = 1;
    while (m != nullptr) {
        addressPenumpang pemilikP = nullptr;
        addressKoper pemilikK = nullptr;
        findPemilikBarang(LP, m->data, pemilikP, pemilikK);

        cout << no << ". " << m->data->nama << " (Poin " << m->data->poin << " - " << m->data->pelanggaran << ")";
        if (pemilikP != nullptr && pemilikK != nullptr) {
            cout << " - Pemilik: " << pemilikP->nama << " (" << pemilikK->kode << ")";
        }
        cout << endl;
        m = m->next;
        no++;
    }
}

void insertTerlarang(ListTerlarang& LT, string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran){
    addressTerlarang t = allocateTerlarang(idPenumpang, namaPenumpang, kodeKoper, namaBarang, poin, pelanggaran);
    if (LT.first == nullptr) {
        LT.first = t;
    } else {
        addressTerlarang posisi = LT.first;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = t;
    }
}

void showListTerlarang(ListTerlarang LT){
    cout << "\nList Barang Terlarang (Dihapus):" << endl;
    if (LT.first == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressTerlarang t = LT.first;
    int no = 1;
    while (t != nullptr) {
        cout << no << ". " << t->namaBarang << " (Poin " << t->poin << " - " << t->pelanggaran << ")"
             << " - Pemilik: " << t->namaPenumpang << " [" << t->idPenumpang << "] (" << t->kodeKoper << ")" << endl;
        t = t->next;
        no++;
    }
}

bool pindahStatusKeMerah(ListPenumpang& LP, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poinBaru){
    if (poinBaru < 2 || poinBaru > 3) {
        cout << "Poin kategori merah harus 2 atau 3." << endl;
        return false;
    }

    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return false;
    }

    addressKoper k = findKoper(p, kodeKoper);
    if (k == nullptr) {
        cout << "Koper tidak ditemukan." << endl;
        return false;
    }

    addressBarang b = findBarang(k, namaBarang);
    if (b == nullptr) {
        cout << "Barang tidak ditemukan." << endl;
        return false;
    }

    b->poin = poinBaru;
    b->status = "Kategori Merah";
    if (poinBaru == 3) {
        b->pelanggaran = "Terlarang";
    } else {
        b->pelanggaran = "Sitaan";
    }
    insertMerah(LM, b);

    cout << "Barang dipindahkan ke List Merah (Poin " << poinBaru << ")." << endl;
    return true;
}

bool kembalikanBarang(ListPenumpang& LP, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang){
    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return false;
    }

    addressKoper k = findKoper(p, kodeKoper);
    if (k == nullptr) {
        cout << "Koper tidak ditemukan." << endl;
        return false;
    }

    addressBarang b = findBarang(k, namaBarang);
    if (b == nullptr) {
        cout << "Barang tidak ditemukan." << endl;
        return false;
    }

    if (b->poin == 2) {
        deleteMerahByBarang(LM, b);
        b->poin = 1;
        b->status = "Lampu Hijau";
        b->pelanggaran = "Aman";
        cout << "Barang dikembalikan ke pemilik koper." << endl;
        return true;
    } else if (b->poin == 3) {
        cout << "Barang terlarang tidak bisa dikembalikan." << endl;
        return false;
    } else {
        cout << "Barang sudah aman." << endl;
        return false;
    }
}

bool deleteBarang(addressKoper K, addressBarang B){
    if (K == nullptr || K->firstBarang == nullptr || B == nullptr) {
        return false;
    }

    if (K->firstBarang == B) {
        K->firstBarang = B->next;
        delete B;
        return true;
    }

    addressBarang prev = K->firstBarang;
    addressBarang posisi = K->firstBarang->next;
    while (posisi != nullptr) {
        if (posisi == B) {
            prev->next = posisi->next;
            delete posisi;
            return true;
        }
        prev = posisi;
        posisi = posisi->next;
    }
    return false;
}

void sitaBarang(ListPenumpang& LP, ListMerah& LM, ListTerlarang& LT, string idPenumpang, string kodeKoper, string namaBarang){
    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return;
    }

    addressKoper k = findKoper(p, kodeKoper);
    if (k == nullptr) {
        cout << "Koper tidak ditemukan." << endl;
        return;
    }

    addressBarang b = findBarang(k, namaBarang);
    if (b == nullptr) {
        cout << "Barang tidak ditemukan." << endl;
        return;
    }

    if (b->poin == 3) {
        insertTerlarang(LT, p->id, p->nama, k->kode, b->nama, b->poin, b->pelanggaran);
        deleteMerahByBarang(LM, b);
        deleteBarang(k, b);
        cout << "Barang terlarang dihapus dan dipindahkan ke List Terlarang." << endl;
    } else if (b->poin == 2) {
        insertMerah(LM, b);
        cout << "Barang sitaan tetap di List Merah (bisa dikembalikan)." << endl;
    } else {
        cout << "Barang aman, tidak dihapus." << endl;
    }
}

void showAllData(ListPenumpang LP){
    cout << "\nSeluruh Data:" << endl;
    if (LP.first == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressPenumpang p = LP.first;
    while (p != nullptr) {
        cout << p->id << " - " << p->nama << endl;
        addressKoper k = p->firstKoper;
        if (k == nullptr) {
            cout << "  (Belum ada koper)" << endl;
        }
        while (k != nullptr) {
            cout << "  Koper: " << k->kode << endl;
            addressBarang b = k->firstBarang;
            if (b == nullptr) {
                cout << "    (Kosong)" << endl;
            }
            while (b != nullptr) {
                cout << "    - " << b->nama << " (Poin " << b->poin << " - " << b->status << ", " << b->pelanggaran << ")" << endl;
                b = b->next;
            }
            k = k->next;
        }
        p = p->next;
    }
}
