#include <iostream>
#include "SISTEM_TOKO.h"
using namespace std;

void createList(List &L)
{
    L.first = nullptr;
    L.last = nullptr;
}

adrKategori createKategori(infotypeKategori x)
{
    adrKategori k = new Kategori;
    k->info = x;
    k->firstProduk = nullptr;
    k->next = nullptr;
    k->prev = nullptr;
    return k;
}

adrProduk createProduk(infotypeProduk x)
{
    adrProduk p = new Produk;
    p->info = x;
    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

bool isEmptyKategori(List L)
{
    return L.first == nullptr;
}

bool isEmptyProduk(adrKategori k)
{
    return k == nullptr || k->firstProduk == nullptr;
}
