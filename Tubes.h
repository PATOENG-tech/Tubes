#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

typedef struct Barang *addressBarang;
typedef struct Koper *addressKoper;
typedef struct Penumpang *addressPenumpang;
typedef struct NodeMerah *addressMerah;
typedef struct NodeTerlarang *addressTerlarang;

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

struct NodeMerah {
    addressBarang data;
    addressMerah next;
};

struct NodeTerlarang {
    string idPenumpang;
    string namaPenumpang;
    string kodeKoper;
    string namaBarang;
    int poin;
    string pelanggaran;
    addressTerlarang next;
};

struct ListPenumpang {
    addressPenumpang first;
};

struct ListMerah {
    addressMerah first;
};

struct ListTerlarang {
    addressTerlarang first;
};

void createListPenumpang(ListPenumpang& LP);
void createListMerah(ListMerah& LM);
void createListTerlarang(ListTerlarang& LT);

addressPenumpang allocatePenumpang(string id, string nama);
addressKoper allocateKoper(string kode);
addressBarang allocateBarang(string nama, int poin, string status, string pelanggaran);
addressMerah allocateMerah(addressBarang dataBarang);
addressTerlarang allocateTerlarang(string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran);

addressPenumpang findPenumpang(ListPenumpang LP, string id);
addressKoper findKoper(addressPenumpang p, string kode);
addressBarang findBarang(addressKoper k, string nama);
bool isInListMerah(ListMerah LM, addressBarang b);
bool findPemilikBarang(ListPenumpang LP, addressBarang x, addressPenumpang& pemilikP, addressKoper& pemilikK);

bool insertPenumpang(ListPenumpang& LP, string id, string nama);
void showAllPenumpang(ListPenumpang LP);

bool insertKoper(ListPenumpang& LP, string idPenumpang, string kodeKoper);
void showKoperPenumpang(ListPenumpang LP, string idPenumpang);

bool insertBarang(ListPenumpang& LP, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poin);
void showBarangKoper(ListPenumpang LP, string idPenumpang, string kodeKoper);

void insertMerah(ListMerah& LM, addressBarang B);
void deleteMerahByBarang(ListMerah& LM, addressBarang B);
void showListMerah(ListPenumpang LP, ListMerah LM);

void insertTerlarang(ListTerlarang& LT, string idPenumpang, string namaPenumpang, string kodeKoper, string namaBarang, int poin, string pelanggaran);
void showListTerlarang(ListTerlarang LT);

bool pindahStatusKeMerah(ListPenumpang& LP, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang, int poinBaru);
bool kembalikanBarang(ListPenumpang& LP, ListMerah& LM, string idPenumpang, string kodeKoper, string namaBarang);

bool deleteBarang(addressKoper K, addressBarang B);
void sitaBarang(ListPenumpang& LP, ListMerah& LM, ListTerlarang& LT, string idPenumpang, string kodeKoper, string namaBarang);

void showAllData(ListPenumpang LP);

#endif // TUBES_H_INCLUDED
