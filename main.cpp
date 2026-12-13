#include <iostream>
#include <string>
#include "Tubes.h"

using namespace std;

int main() {
    ListPenumpang LP;
    ListMerah LM;
    ListTerlarang LT;
    createListPenumpang(LP);
    createListMerah(LM);
    createListTerlarang(LT);

    int pil = -1;
    string id, nama, kode, brg;
    int poin;

    while (pil != 0) {
        cout << "MENU" << endl;
        cout << "1. Tambah Penumpang" << endl;
        cout << "2. Lihat Penumpang" << endl;
        cout << "3. Tambah Koper" << endl;
        cout << "4. Lihat Koper" << endl;
        cout << "5. Tambah Barang" << endl;
        cout << "6. Lihat Barang" << endl;
        cout << "7. List Merah" << endl;
        cout << "8. Pindah ke Merah" << endl;
        cout << "9. Kembalikan Barang" << endl;
        cout << "10. Hapus Barang Terlarang" << endl;
        cout << "11. Lihat Semua" << endl;
        cout << "12. List Barang Terlarang (Dihapus)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pil;

        if (pil == 1) {
            cout << "ID: ";
            cin >> id;
            cout << "Nama: ";
            cin >> nama;
            insertPenumpang(LP, id, nama);
        } else if (pil == 2) {
            showAllPenumpang(LP);
        } else if (pil == 3) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            insertKoper(LP, id, kode);
        } else if (pil == 4) {
            cout << "ID Penumpang: ";
            cin >> id;
            showKoperPenumpang(LP, id);
        } else if (pil == 5) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            cout << "Poin (1=Aman, 2=Sitaan, 3=Terlarang): ";
            cin >> poin;
            insertBarang(LP, LM, id, kode, brg, poin);
        } else if (pil == 6) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            showBarangKoper(LP, id, kode);
        } else if (pil == 7) {
            showListMerah(LP, LM);
        } else if (pil == 8) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            cout << "Poin Baru (2=Sitaan, 3=Terlarang): ";
            cin >> poin;
            pindahStatusKeMerah(LP, LM, id, kode, brg, poin);
        } else if (pil == 9) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            kembalikanBarang(LP, LM, id, kode, brg);
        } else if (pil == 10) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            sitaBarang(LP, LM, LT, id, kode, brg);
        } else if (pil == 11) {
            showAllData(LP);
        } else if (pil == 12) {
            showListTerlarang(LT);
        }
    }

    return 0;
}
