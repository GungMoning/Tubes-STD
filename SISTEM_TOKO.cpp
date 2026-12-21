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

void insertKategori(List& L, adrKategori k)
{
    if (L.first == nullptr){
        L.first = k;
        L.last = k;
    }else {
        k->prev = L.last;
        L.last -> next = k;
        L.last = k;
    }
}

void insertProduk(adrKategori k, infotypeProduk x)
{
    adrProduk p = createProduk(x);
    if (k.firstProduk == nullptr){
        k.firstProduk = p;
    }else {
        adrProduk q = k->firstProduk;
        while (q->next != nullptr){
            q = q->next;
        }
        p->prev = q;
        q->next = p;
    }
}

void deleteKategori(List &L, string id){
    adrKategori p = findKategori(L, id);

    if(p == nullptr){
        cout << "Tidak ada kategori tersebut disini";
        return;
    }

    if(p == L.first && p == L.last){        //parent kalo cuma atu
        L.first = nullptr;
        L.last = nullptr;
    } else if(p == L.first){                //kalo pertama
        L.first = p-> next;
        L.first-> prev = nullptr;
    } else if(p == L.last){                 // kalo diakhor
        L.last = p-> prev;
        L.last-> next = nullptr;
    } else{                                 //kalo ditengah (yg ini bingung gmna asli)

    }

    return p;
    cout << "Kategori berhasi diapus, yeyy";
}
void deleteProduk(adrKategori k, string kode){
    if(p == nullptr || p->firstProduk == nullptr){
        cout << "Tidak ada produk tersebut disini";         
        return;
    }

    adrProduk c = p->firstProduk;
    adrKategori prec = nullptr;

    while(c != nullptr && c->info.kodeProduk != kode){
        prec = c;
        c = c->next;
    }

    if(c == nullptr){
        cout << "Produk tidak ditemukan";
        return;
    }

    if(c == p->firstProduk){
        p->firstProduk = c->next;
    } else {
        prec-> next = c-> next;
    }

    deleteProduk c;

    cout << "Produk berhasil dihapus";
}
adrKategori findKategori(List L, string id){
    adrKategori p = L.first;
    while(p != nullptr && p-> info.idKategori){
        p = p-> next;
    }
    return p;
}
adrProduk findProduk(adrKategori k, string kode){
    adrProduk p = k->firstProduk;

    while(p != nullptr && p-> info.kodeProduk){
        p = p-> next;
    }
    return p;
}

void stokIn(adrProduk p, int jumlah){

}
void stokOut(adrProduk p, int jumlah){

}
int countProduk(adrKategori k){

}
int totalInventoryValue(List L){

}
void printAll(List L){

}
void updateProduk(adrProduk p, infotypeProduk x){

}
