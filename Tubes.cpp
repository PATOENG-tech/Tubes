#include "Tubes.h"
#include <iostream>

using namespace std;

void createListPenumpang(ListPenumpang& LP){
    LP.first = nullptr;
}

void createListOrange(ListOrange& LO){
    LO.first = nullptr;
}

void createListMerah(ListMerah& LM){
    LM.first = nullptr;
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

addressOrange allocateOrange(string idPenumpang, string namaPenumpang, string kodeKoper, addressBarang dataBarang){
    addressOrange o = new NodeOrange;
    o->idPenumpang = idPenumpang;
    o->namaPenumpang = namaPenumpang;
    o->kodeKoper = kodeKoper;
    o->data = dataBarang;
    o->next = nullptr;

    return o;
}

addressMerah allocateMerah(string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran){
    addressMerah m = new NodeMerah;
    m->idPenumpang = idPenumpang;
    m->namaPenumpang = namaPenumpang;
    m->kodeKoper = kodeKoper;
    m->namaBarang = namaBarang;
    m->poin = poin;
    m->pelanggaran = pelanggaran;
    m->next = nullptr;

    return m;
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

addressOrange findOrange(ListOrange LO, string idPenumpang, string kodeKoper, string namaBarang){
    addressOrange o = LO.first;
    while (o != nullptr) {
        if (o->idPenumpang == idPenumpang && o->kodeKoper == kodeKoper && o->data != nullptr && o->data->nama == namaBarang) {
            return o;
        }
        o = o->next;
    }
    return nullptr;
}

bool isInListMerah(ListMerah LM, string idPenumpang, string kodeKoper, string namaBarang){
    addressMerah m = LM.first;
    while (m != nullptr) {
        if (m->idPenumpang == idPenumpang && m->kodeKoper == kodeKoper && m->namaBarang == namaBarang) {
            return true;
        }
        m = m->next;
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

void cariPenumpang(ListPenumpang LP, string id){
    addressPenumpang p = findPenumpang(LP, id);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return;
    }

    cout << "\nPenumpang ditemukan: " << p->id << " - " << p->nama << endl;
    cout << "Daftar Koper:" << endl;
    if (p->firstKoper == nullptr) {
        cout << "  (Belum ada koper)" << endl;
        return;
    }

    addressKoper k = p->firstKoper;
    int no = 1;
    while (k != nullptr) {
        cout << "  " << no << ". " << k->kode << endl;
        k = k->next;
        no++;
    }
}

bool deletePenumpang(ListPenumpang& LP, ListOrange& LO, string idPenumpang){
    addressPenumpang prevP = nullptr;
    addressPenumpang p = LP.first;
    while (p != nullptr && p->id != idPenumpang) {
        prevP = p;
        p = p->next;
    }

    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return false;
    }

    addressKoper k = p->firstKoper;
    while (k != nullptr) {
        addressKoper nextK = k->next;
        addressBarang b = k->firstBarang;
        while (b != nullptr) {
            addressBarang nextB = b->next;
            delete b;
            b = nextB;
        }
        delete k;
        k = nextK;
    }
    p->firstKoper = nullptr;

    deleteOrangeByPenumpang(LO, idPenumpang);

    string namaHapus = p->nama;
    if (prevP == nullptr) {
        LP.first = p->next;
    } else {
        prevP->next = p->next;
    }
    delete p;

    cout << "Penumpang " << idPenumpang << " - " << namaHapus << " berhasil dihapus." << endl;
    return true;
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

void cariKoper(ListPenumpang LP, string kodeKoper){
    addressPenumpang p = LP.first;
    bool ditemukan = false;

    while (p != nullptr) {
        addressKoper k = findKoper(p, kodeKoper);
        if (k != nullptr) {
            ditemukan = true;
            cout << "\nKoper ditemukan: " << k->kode << " - Pemilik: " << p->nama << " [" << p->id << "]" << endl;
            addressBarang b = k->firstBarang;
            if (b == nullptr) {
                cout << "  Isi koper: (Kosong)" << endl;
            } else {
                int no = 1;
                while (b != nullptr) {
                    cout << "  " << no << ". " << b->nama << " (Poin " << b->poin << " - " << b->status << ", " << b->pelanggaran << ")" << endl;
                    b = b->next;
                    no++;
                }
            }
        }
        p = p->next;
    }

    if (!ditemukan) {
        cout << "Koper tidak ditemukan." << endl;
    }
}

bool deleteKoper(ListPenumpang& LP, ListOrange& LO, string idPenumpang, string kodeKoper){
    addressPenumpang p = findPenumpang(LP, idPenumpang);
    if (p == nullptr) {
        cout << "Penumpang tidak ditemukan." << endl;
        return false;
    }

    addressKoper prevK = nullptr;
    addressKoper k = p->firstKoper;
    while (k != nullptr && k->kode != kodeKoper) {
        prevK = k;
        k = k->next;
    }

    if (k == nullptr) {
        cout << "Koper tidak ditemukan." << endl;
        return false;
    }

    addressBarang b = k->firstBarang;
    while (b != nullptr) {
        addressBarang nextB = b->next;
        delete b;
        b = nextB;
    }
    k->firstBarang = nullptr;

    deleteOrangeByKoper(LO, idPenumpang, kodeKoper);

    if (prevK == nullptr) {
        p->firstKoper = k->next;
    } else {
        prevK->next = k->next;
    }
    delete k;

    cout << "Koper " << kodeKoper << " milik " << p->nama << " berhasil dihapus." << endl;
    return true;
}

void attachBarang(addressKoper K, addressBarang B){
    if (K == nullptr || B == nullptr) {
        return;
    }
    B->next = nullptr;
    if (K->firstBarang == nullptr) {
        K->firstBarang = B;
    } else {
        addressBarang posisi = K->firstBarang;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = B;
    }
}

bool detachBarang(addressKoper K, addressBarang B){
    if (K == nullptr || K->firstBarang == nullptr || B == nullptr) {
        return false;
    }

    if (K->firstBarang == B) {
        K->firstBarang = B->next;
        B->next = nullptr;
        return true;
    }

    addressBarang prev = K->firstBarang;
    addressBarang posisi = K->firstBarang->next;
    while (posisi != nullptr) {
        if (posisi == B) {
            prev->next = posisi->next;
            B->next = nullptr;
            return true;
        }
        prev = posisi;
        posisi = posisi->next;
    }
    return false;
}

bool insertBarang(ListPenumpang& LP, ListOrange& LO, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poin){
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

    if (findBarang(k, namaBarang) != nullptr || findOrange(LO, idPenumpang, kodeKoper, namaBarang) != nullptr) {
        cout << "Barang sudah tercatat di koper atau List Orange." << endl;
        return false;
    }

    if (poin == 1) {
        addressBarang b = allocateBarang(namaBarang, 1, "Lampu Hijau", "Aman");
        attachBarang(k, b);
    } else if (poin == 2) {
        addressBarang b = allocateBarang(namaBarang, 2, "Kategori Orange", "Sitaan");
        insertOrange(LO, p->id, p->nama, k->kode, b);
        cout << "Barang kategori orange (sitaan) langsung dipindahkan ke List Orange." << endl;
    } else {
        insertMerah(LM, p->id, p->nama, k->kode, namaBarang, 3, "Terlarang");
        cout << "Barang kategori merah (terlarang) langsung disita dan dipindahkan ke List Merah." << endl;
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

void cariBarang(ListPenumpang LP, ListOrange LO, ListMerah LM, string namaBarang){
    bool ditemukan = false;
    cout << "\nHasil Pencarian Barang (" << namaBarang << "):" << endl;

    addressPenumpang p = LP.first;
    while (p != nullptr) {
        addressKoper k = p->firstKoper;
        while (k != nullptr) {
            addressBarang b = findBarang(k, namaBarang);
            if (b != nullptr) {
                ditemukan = true;
                cout << "- Ditemukan di Koper " << k->kode << " milik " << p->nama << " [" << p->id << "]"
                     << " (Poin " << b->poin << " - " << b->status << ", " << b->pelanggaran << ")" << endl;
            }
            k = k->next;
        }
        p = p->next;
    }

    addressOrange o = LO.first;
    while (o != nullptr) {
        if (o->data != nullptr && o->data->nama == namaBarang) {
            ditemukan = true;
            cout << "- Ditemukan di List Orange (asal Koper " << o->kodeKoper << " milik " << o->namaPenumpang << " [" << o->idPenumpang << "])"
                 << " (Poin " << o->data->poin << " - " << o->data->status << ", " << o->data->pelanggaran << ")" << endl;
        }
        o = o->next;
    }

    addressMerah m = LM.first;
    while (m != nullptr) {
        if (m->namaBarang == namaBarang) {
            ditemukan = true;
            cout << "- Ditemukan di List Merah (asal Koper " << m->kodeKoper << " milik " << m->namaPenumpang << " [" << m->idPenumpang << "])"
                 << " (Poin " << m->poin << " - Kategori Merah, " << m->pelanggaran << ")" << endl;
        }
        m = m->next;
    }

    if (!ditemukan) {
        cout << "Barang tidak ditemukan." << endl;
    }
}

bool deleteBarang(ListPenumpang& LP, ListOrange& LO, ListMerah LM, string idPenumpang, string kodeKoper, string namaBarang){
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

    addressBarang bKoper = findBarang(k, namaBarang);
    if (bKoper != nullptr) {
        detachBarang(k, bKoper);
        delete bKoper;
        cout << "Barang " << namaBarang << " berhasil dihapus dari koper " << kodeKoper << "." << endl;
        return true;
    }

    addressOrange oNode = findOrange(LO, idPenumpang, kodeKoper, namaBarang);
    if (oNode != nullptr) {
        addressBarang b = detachOrange(LO, idPenumpang, kodeKoper, namaBarang);
        delete b;
        cout << "Barang " << namaBarang << " berhasil dihapus dari List Orange." << endl;
        return true;
    }

    if (isInListMerah(LM, idPenumpang, kodeKoper, namaBarang)) {
        cout << "Barang kategori merah (terlarang) sudah disita di List Merah dan tidak dapat dihapus." << endl;
    } else {
        cout << "Barang tidak ditemukan." << endl;
    }
    return false;
}

void insertOrange(ListOrange& LO, string idPenumpang, string namaPenumpang, string kodeKoper, addressBarang B){
    if (B == nullptr || findOrange(LO, idPenumpang, kodeKoper, B->nama) != nullptr) {
        return;
    }

    addressOrange o = allocateOrange(idPenumpang, namaPenumpang, kodeKoper, B);
    if (LO.first == nullptr) {
        LO.first = o;
    } else {
        addressOrange posisi = LO.first;
        while (posisi->next != nullptr) {
            posisi = posisi->next;
        }
        posisi->next = o;
    }
}

addressBarang detachOrange(ListOrange& LO, string idPenumpang, string kodeKoper, string namaBarang){
    if (LO.first == nullptr) {
        return nullptr;
    }

    if (LO.first->idPenumpang == idPenumpang && LO.first->kodeKoper == kodeKoper && LO.first->data != nullptr && LO.first->data->nama == namaBarang) {
        addressOrange del = LO.first;
        addressBarang b = del->data;
        LO.first = del->next;
        delete del;
        return b;
    }

    addressOrange prev = LO.first;
    addressOrange posisi = LO.first->next;
    while (posisi != nullptr) {
        if (posisi->idPenumpang == idPenumpang && posisi->kodeKoper == kodeKoper && posisi->data != nullptr && posisi->data->nama == namaBarang) {
            addressBarang b = posisi->data;
            prev->next = posisi->next;
            delete posisi;
            return b;
        }
        prev = posisi;
        posisi = posisi->next;
    }
    return nullptr;
}

void deleteOrangeByKoper(ListOrange& LO, string idPenumpang, string kodeKoper){
    addressOrange prev = nullptr;
    addressOrange curr = LO.first;
    while (curr != nullptr) {
        if (curr->idPenumpang == idPenumpang && curr->kodeKoper == kodeKoper) {
            addressOrange del = curr;
            curr = curr->next;
            if (prev == nullptr) {
                LO.first = curr;
            } else {
                prev->next = curr;
            }
            if (del->data != nullptr) {
                delete del->data;
            }
            delete del;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void deleteOrangeByPenumpang(ListOrange& LO, string idPenumpang){
    addressOrange prev = nullptr;
    addressOrange curr = LO.first;
    while (curr != nullptr) {
        if (curr->idPenumpang == idPenumpang) {
            addressOrange del = curr;
            curr = curr->next;
            if (prev == nullptr) {
                LO.first = curr;
            } else {
                prev->next = curr;
            }
            if (del->data != nullptr) {
                delete del->data;
            }
            delete del;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

void showListOrange(ListOrange LO){
    cout << "\nDaftar Barang Kategori Orange (Sitaan):" << endl;
    if (LO.first == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressOrange o = LO.first;
    int no = 1;
    while (o != nullptr) {
        cout << no << ". " << o->data->nama << " (Poin " << o->data->poin << " - " << o->data->pelanggaran << ")"
             << " - Pemilik: " << o->namaPenumpang << " [" << o->idPenumpang << "] (" << o->kodeKoper << ")" << endl;
        o = o->next;
        no++;
    }
}

void insertMerah(ListMerah& LM, string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran){
    addressMerah m = allocateMerah(idPenumpang, namaPenumpang, kodeKoper, namaBarang, poin, pelanggaran);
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

void showListMerah(ListMerah LM){
    cout << "\nDaftar Barang Kategori Merah (Terlarang):" << endl;
    if (LM.first == nullptr) {
        cout << "Kosong." << endl;
        return;
    }

    addressMerah m = LM.first;
    int no = 1;
    while (m != nullptr) {
        cout << no << ". " << m->namaBarang << " (Poin " << m->poin << " - " << m->pelanggaran << ")"
             << " - Pemilik: " << m->namaPenumpang << " [" << m->idPenumpang << "] (" << m->kodeKoper << ")" << endl;
        m = m->next;
        no++;
    }
}

bool pindahStatusBarang(ListPenumpang& LP, ListOrange& LO, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poinBaru){
    if (poinBaru < 2 || poinBaru > 3) {
        cout << "Poin baru harus 2 (Orange/Sitaan) atau 3 (Merah/Terlarang)." << endl;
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

    addressBarang bKoper = findBarang(k, namaBarang);
    addressOrange oNode = findOrange(LO, idPenumpang, kodeKoper, namaBarang);

    if (bKoper == nullptr && oNode == nullptr) {
        cout << "Barang tidak ditemukan di dalam koper maupun List Orange." << endl;
        return false;
    }

    if (poinBaru == 2) {
        if (oNode != nullptr) {
            cout << "Barang sudah berada di List Orange." << endl;
            return false;
        }
        detachBarang(k, bKoper);
        bKoper->poin = 2;
        bKoper->status = "Kategori Orange";
        bKoper->pelanggaran = "Sitaan";
        insertOrange(LO, p->id, p->nama, k->kode, bKoper);
        cout << "Barang dipindahkan sepenuhnya dari koper ke List Orange (Poin 2 - Sitaan)." << endl;
    } else {
        if (oNode != nullptr) {
            addressBarang b = detachOrange(LO, idPenumpang, kodeKoper, namaBarang);
            insertMerah(LM, p->id, p->nama, k->kode, b->nama, 3, "Terlarang");
            delete b;
            cout << "Barang dipindahkan sepenuhnya dari List Orange ke List Merah (Poin 3 - Terlarang)." << endl;
        } else {
            detachBarang(k, bKoper);
            insertMerah(LM, p->id, p->nama, k->kode, bKoper->nama, 3, "Terlarang");
            delete bKoper;
            cout << "Barang dipindahkan sepenuhnya dari koper ke List Merah (Poin 3 - Terlarang)." << endl;
        }
    }

    return true;
}

bool kembalikanBarang(ListPenumpang& LP, ListOrange& LO, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang){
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

    addressOrange oNode = findOrange(LO, idPenumpang, kodeKoper, namaBarang);
    if (oNode != nullptr) {
        addressBarang b = detachOrange(LO, idPenumpang, kodeKoper, namaBarang);
        b->poin = 1;
        b->status = "Lampu Hijau";
        b->pelanggaran = "Aman";
        attachBarang(k, b);
        cout << "Barang dikembalikan dari List Orange ke koper pemilik." << endl;
        return true;
    }

    if (findBarang(k, namaBarang) != nullptr) {
        cout << "Barang sudah aman di dalam koper." << endl;
    } else if (isInListMerah(LM, idPenumpang, kodeKoper, namaBarang)) {
        cout << "Barang kategori merah (terlarang) sudah disita dan tidak bisa dikembalikan." << endl;
    } else {
        cout << "Barang tidak ditemukan." << endl;
    }
    return false;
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
