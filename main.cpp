#include <iostream>
#include <string>
#include "Tubes.h"

using namespace std;

int main() {
    ListPenumpang LP;
    ListOrange LO;
    ListMerah LM;
    createListPenumpang(LP);
    createListOrange(LO);
    createListMerah(LM);

    int pil = -1;
    string id, nama, kode, brg;
    int poin;

    while (pil != 0) {
        cout << "MENU" << endl;
        cout << "1. Tambah Penumpang" << endl;
        cout << "2. Lihat Penumpang" << endl;
        cout << "3. Cari Penumpang" << endl;
        cout << "4. Hapus Penumpang" << endl;
        cout << "5. Tambah Koper" << endl;
        cout << "6. Lihat Koper" << endl;
        cout << "7. Cari Koper" << endl;
        cout << "8. Hapus Koper" << endl;
        cout << "9. Tambah Barang" << endl;
        cout << "10. Lihat Barang" << endl;
        cout << "11. Cari Barang" << endl;
        cout << "12. Hapus Barang" << endl;
        cout << "13. Pindah ke Orange / Merah" << endl;
        cout << "14. Kembalikan Barang" << endl;
        cout << "15. Lihat Orange" << endl;
        cout << "16. Lihat Merah" << endl;
        cout << "17. Lihat Semua" << endl;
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
            cariPenumpang(LP, id);
        } else if (pil == 4) {
            cout << "ID Penumpang: ";
            cin >> id;
            deletePenumpang(LP, LO, id);
        } else if (pil == 5) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            insertKoper(LP, id, kode);
        } else if (pil == 6) {
            cout << "ID Penumpang: ";
            cin >> id;
            showKoperPenumpang(LP, id);
        } else if (pil == 7) {
            cout << "Kode Koper: ";
            cin >> kode;
            cariKoper(LP, kode);
        } else if (pil == 8) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            deleteKoper(LP, LO, id, kode);
        } else if (pil == 9) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            cout << "Poin (1=Hijau/Aman, 2=Orange/Sitaan, 3=Merah/Terlarang): ";
            cin >> poin;
            insertBarang(LP, LO, LM, id, kode, brg, poin);
        } else if (pil == 10) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            showBarangKoper(LP, id, kode);
        } else if (pil == 11) {
            cout << "Nama Barang: ";
            cin >> brg;
            cariBarang(LP, LO, LM, brg);
        } else if (pil == 12) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            deleteBarang(LP, LO, LM, id, kode, brg);
        } else if (pil == 13) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            cout << "Poin Baru (2=Orange/Sitaan, 3=Merah/Terlarang): ";
            cin >> poin;
            pindahStatusBarang(LP, LO, LM, id, kode, brg, poin);
        } else if (pil == 14) {
            cout << "ID Penumpang: ";
            cin >> id;
            cout << "Kode Koper: ";
            cin >> kode;
            cout << "Nama Barang: ";
            cin >> brg;
            kembalikanBarang(LP, LO, LM, id, kode, brg);
        } else if (pil == 15) {
            showListOrange(LO);
        } else if (pil == 16) {
            showListMerah(LM);
        } else if (pil == 17) {
            showAllData(LP);
        }
    }

    return 0;
}
