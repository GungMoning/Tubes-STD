#ifndef SISTEM_TOKO_H_INCLUDED
#define SISTEM_TOKO_H_INCLUDED
#include <iostream>
using namespace std;

struct Kategori;
struct Produk;

typedef Kategori* adrKategori;
typedef Produk* adrProduk;

struct infotypeKategori {
    string idKategori;
    string namaKategori;
};

struct infotypeProduk {
    string kodeProduk;
    string namaProduk;
    string merek;
    int harga;
    int stok;
};

struct Kategori {
    infotypeKategori info;
    adrProduk firstProduk;
    adrKategori next;
    adrKategori prev;
};

struct Produk {
    infotypeProduk info;
    adrProduk next;
    adrProduk prev;
};

struct List {
    adrKategori first;
    adrKategori last;
};

void createList(List &L);
adrKategori createKategori(infotypeKategori x);
adrProduk createProduk(infotypeProduk x);
void insertKategori(List &L, adrKategori k);
void insertProduk(adrKategori k, infotypeProduk x);
void deleteKategori(List &L, string id);
void deleteProduk(adrKategori k, string kode);
adrKategori findKategori(List L, string id);
adrProduk findProduk(adrKategori k, string kode);
void printKategori(List L);
void printProduk(adrKategori k);
bool isEmptyKategori(List L);
bool isEmptyProduk(adrKategori k);
void stokIn(adrProduk p, int jumlah);
void stokOut(adrProduk p, int jumlah);
int countProduk(adrKategori k);
int totalInventoryValue(List L);
void printAll(List L);
void updateProduk(adrProduk p, infotypeProduk x);
void produkTermurah(List L);
void produkTermahal(List L);
void cariRentanProduk(List L, int a, int b);
#endif
