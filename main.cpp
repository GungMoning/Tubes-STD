
#include <iostream>
#include "SISTEM_TOKO.h"
using namespace std;

int main()
{
    List L;
    createList(L);

    infotypeKategori xk;
    infotypeProduk xp;
    adrKategori k;
    adrProduk p;
    string id, kode;
    int pilihan, jumlah, a, b;

    xk = {"K01", "Laptop"};
    k = createKategori(xk);
    insertKategori(L, k);
    xp = {"P01", "Vivobook 14", "Asus", 8500000, 10};
    insertProduk(k, xp);
    xp = {"P02", "IdeaPad Slim 3", "Lenovo", 7500000, 8};
    insertProduk(k, xp);
    xp = {"P03", "MacBook Air M2", "Apple", 15000000, 5};
    insertProduk(k, xp);

    do {
        cout << endl << "===== INVENTARIS TOKO ELEKTRONIK =====" << endl;
        cout << "1. Tambah kategori" << endl;
        cout << "2. Tambah produk" << endl;
        cout << "3. Hapus kategori" << endl;
        cout << "4. Hapus produk" << endl;
        cout << "5. Ubah produk" << endl;
        cout << "6. Stok masuk" << endl;
        cout << "7. Stok keluar" << endl;
        cout << "8. Tampilkan semua data" << endl;
        cout << "9. Total nilai inventaris" << endl;
        cout << "10. Produk termahal" << endl;
        cout << "11. Produk termurah" << endl;
        cout << "12. Cari rentang harga" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {
        case 1:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, xk.idKategori);

            if (findKategori(L, xk.idKategori) != nullptr) {
                cout << "ID sudah dipakai" << endl;
            } else {
                cout << "Nama kategori : ";
                getline(cin, xk.namaKategori);

                insertKategori(L, createKategori(xk));
                cout << "Kategori ditambahkan" << endl;
            }
            break;

        case 2:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, id);

            k = findKategori(L, id);

            if (k == nullptr) {
                cout << "Kategori tidak ditemukan" << endl;
            } else {
                cout << "Kode produk   : ";
                getline(cin, xp.kodeProduk);

                if (findProduk(k, xp.kodeProduk) != nullptr) {
                    cout << "Kode sudah dipakai" << endl;
                } else {
                    cout << "Nama produk   : ";
                    getline(cin, xp.namaProduk);

                    cout << "Merek         : ";
                    getline(cin, xp.merek);

                    cout << "Harga         : ";
                    cin >> xp.harga;

                    cout << "Stok          : ";
                    cin >> xp.stok;

                    insertProduk(k, xp);
                    cout << "Produk ditambahkan" << endl;
                }
            }
            break;

        case 3:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, id);

            deleteKategori(L, id);
            break;

        case 4:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, id);

            cout << "Kode produk   : ";
            getline(cin, kode);

            k = findKategori(L, id);

            if (k == nullptr) {
                cout << "Kategori tidak ditemukan" << endl;
            } else {
                deleteProduk(k, kode);
            }
            break;

        case 5:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, id);

            cout << "Kode produk   : ";
            getline(cin, kode);

            k = findKategori(L, id);
            p = findProduk(k, kode);

            if (p == nullptr) {
                cout << "Produk tidak ditemukan" << endl;
            } else {
                xp = p->info;

                cout << "Nama baru     : ";
                getline(cin >> ws, xp.namaProduk);

                cout << "Merek baru    : ";
                getline(cin, xp.merek);

                cout << "Harga baru    : ";
                cin >> xp.harga;

                updateProduk(p, xp);
            }
            break;

        case 6:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, id);

            cout << "Kode produk   : ";
            getline(cin, kode);

            k = findKategori(L, id);
            p = findProduk(k, kode);

            cout << "Jumlah        : ";
            cin >> jumlah;

            stokIn(p, jumlah);
            break;

        case 7:
            cout << "ID kategori   : ";
            cin >> ws;
            getline(cin, id);

            cout << "Kode produk   : ";
            getline(cin, kode);

            k = findKategori(L, id);
            p = findProduk(k, kode);

            cout << "Jumlah        : ";
            cin >> jumlah;

            stokOut(p, jumlah);
            break;

        case 8:
            printAll(L);
            break;

        case 9:
            cout << "Total: Rp" << totalInventoryValue(L) << endl;
            break;

        case 10:
            produkTermahal(L);
            break;

        case 11:
            produkTermurah(L);
            break;

        case 12:
            cout << "Harga minimum : ";
            cin >> a;

            cout << "Harga maksimum: ";
            cin >> b;

            cariRentanProduk(L, a, b);
            break;

        case 0:
            cout << "Program selesai" << endl;
            break;

        default:
            cout << "Pilihan tidak ada" << endl;
        }

    } while (pilihan != 0);

    return 0;
}
