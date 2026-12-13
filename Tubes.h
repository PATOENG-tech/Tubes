#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct Barang *addressBarang;
typedef struct Koper *addressKoper;
typedef struct Penumpang *addressPenumpang;
typedef struct NodeOrange *addressOrange;
typedef struct NodeMerah *addressMerah;

struct Barang {
    string nama;
    int poin;
    string status;
    string pelanggaran;
    addressBarang next;
};

struct Koper {
    string kode;
    addressBarang firstBarang;
    addressKoper next;
};

struct Penumpang {
    string id;
    string nama;
    addressKoper firstKoper;
    addressPenumpang next;
};

struct NodeOrange {
    string idPenumpang;
    string namaPenumpang;
    string kodeKoper;
    addressBarang data;
    addressOrange next;
};

struct NodeMerah {
    string idPenumpang;
    string namaPenumpang;
    string kodeKoper;
    string namaBarang;
    int poin;
    string pelanggaran;
    addressMerah next;
};

struct ListPenumpang {
    addressPenumpang first;
};

struct ListOrange {
    addressOrange first;
};

struct ListMerah {
    addressMerah first;
};

void createListPenumpang(ListPenumpang& LP);
void createListOrange(ListOrange& LO);
void createListMerah(ListMerah& LM);

addressPenumpang allocatePenumpang(string id, string nama);
addressKoper allocateKoper(string kode);
addressBarang allocateBarang(string nama, int poin, string status, string pelanggaran);
addressOrange allocateOrange(string idPenumpang, string namaPenumpang, string kodeKoper, addressBarang dataBarang);
addressMerah allocateMerah(string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran);

addressPenumpang findPenumpang(ListPenumpang LP, string id);
addressKoper findKoper(addressPenumpang p, string kode);
addressBarang findBarang(addressKoper k, string nama);
addressOrange findOrange(ListOrange LO, string idPenumpang, string kodeKoper, string namaBarang);
bool isInListMerah(ListMerah LM, string idPenumpang, string kodeKoper, string namaBarang);

bool insertPenumpang(ListPenumpang& LP, string id, string nama);
void showAllPenumpang(ListPenumpang LP);
void cariPenumpang(ListPenumpang LP, string id);
bool deletePenumpang(ListPenumpang& LP, ListOrange& LO, string idPenumpang);

bool insertKoper(ListPenumpang& LP, string idPenumpang, string kodeKoper);
void showKoperPenumpang(ListPenumpang LP, string idPenumpang);
void cariKoper(ListPenumpang LP, string kodeKoper);
bool deleteKoper(ListPenumpang& LP, ListOrange& LO, string idPenumpang, string kodeKoper);

void attachBarang(addressKoper K, addressBarang B);
bool detachBarang(addressKoper K, addressBarang B);

bool insertBarang(ListPenumpang& LP, ListOrange& LO, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poin);
void showBarangKoper(ListPenumpang LP, string idPenumpang, string kodeKoper);
void cariBarang(ListPenumpang LP, ListOrange LO, ListMerah LM, string namaBarang);
bool deleteBarang(ListPenumpang& LP, ListOrange& LO, ListMerah LM, string idPenumpang, string kodeKoper, string namaBarang);

void insertOrange(ListOrange& LO, string idPenumpang, string namaPenumpang, string kodeKoper, addressBarang B);
addressBarang detachOrange(ListOrange& LO, string idPenumpang, string kodeKoper, string namaBarang);
void deleteOrangeByKoper(ListOrange& LO, string idPenumpang, string kodeKoper);
void deleteOrangeByPenumpang(ListOrange& LO, string idPenumpang);
void showListOrange(ListOrange LO);

void insertMerah(ListMerah& LM, string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran);
void showListMerah(ListMerah LM);

bool pindahStatusBarang(ListPenumpang& LP, ListOrange& LO, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poinBaru);
bool kembalikanBarang(ListPenumpang& LP, ListOrange& LO, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang);

void showAllData(ListPenumpang LP);

#endif // TUBES_H_INCLUDED
