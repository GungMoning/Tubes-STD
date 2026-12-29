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
    if (k->firstProduk == nullptr){
        k->firstProduk = p;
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
        cout << "Tidak ada kategori tersebut disini" << endl;
        return;
    }

    if(p == L.first && p == L.last){        //parent kalo cuma atu
        L.first = nullptr;
        L.last = nullptr;
    } else if(p == L.first){                //kalo pertama
        L.first = p-> next;
        L.first-> prev = nullptr;
    } else if(p == L.last){                 // kalo diakhir
        L.last = p-> prev;
        L.last-> next = nullptr;
    } else{                                 //kalo ditengah (yg ini bingung gmna asli)
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    while (p->firstProduk != nullptr) {
        adrProduk k = p->firstProduk;
        p->firstProduk = k->next;
    }
    cout << "Kategori berhasi diapus, yeyy" << endl;
}
void deleteProduk(adrKategori k, string kode){
    if(k == nullptr || k->firstProduk == nullptr){
        cout << "Tidak ada produk tersebut disini" << endl;
        return;
    }

    adrProduk c = k->firstProduk;
    adrProduk prec = nullptr;

    while(c != nullptr && c->info.kodeProduk != kode){
        prec = c;
        c = c->next;
    }

    if(c == nullptr){
        cout << "Produk tidak ditemukan";
        return;
    }

    if(c == k->firstProduk){
        k->firstProduk = c->next;
    } else {
        prec-> next = c-> next;
    }

    if (c->next != nullptr){
        c->next->prev = prec;
    }

    cout << "Produk berhasil dihapus";
}
adrKategori findKategori(List L, string id){
    adrKategori p = L.first;
    while(p != nullptr && p-> info.idKategori != id){
        p = p-> next;
    }
    return p;
}
adrProduk findProduk(adrKategori k, string kode){
    if (k == nullptr){
        cout << "Kategori tidak ditemukan" << endl;\
        return nullptr;
    }
    adrProduk p = k->firstProduk;

    while(p != nullptr && p-> info.kodeProduk != kode){
        p = p-> next;
    }
    return p;
}

void stokIn(adrProduk p, int jumlah){
    if (p == nullptr){
        cout << "Produk tidak ditemukan" << endl;
    }else if (jumlah <= 0){
        cout << "Jumlah harus lebih dari 0" << endl;
    }else {
        p->info.stok = p->info.stok + jumlah;
    }
}

void stokOut(adrProduk p, int jumlah){
    if (p == nullptr){
        cout << "Produk tidak ditemukan" << endl;
    }else if (jumlah <= 0){
        cout << "Jumlah tidak valid" << endl;
    }else if (jumlah > p->info.stok){
        cout << "Jumlah yang ingin dihapus lebih banyak dari stok produk" << endl;
    }else {
        p->info.stok = p->info.stok - jumlah;
    }
}

int countProduk(adrKategori k){                             //Menghitung Jumlah Node
    int jumlah = 0;
    adrProduk p = k->firstProduk;

    while(p != nullptr){
        jumlah++;
        p = p-> next;
    }

    return jumlah;
}
int totalInventoryValue(List L){
    int total = 0;
    adrKategori k = L.first;
    adrProduk p;

    while(k != nullptr){
        p = k-> firstProduk;
        while(p != nullptr){
            total += p->info.harga * p->info.stok;
            p = p-> next;
        }
        k = k-> next;
    }
    return total;
}
void printAll(List L){
    adrKategori k = L.first;

    if (k == nullptr) {
        cout << "Data masih kosong" << endl;
    }

    while (k != nullptr) {
        cout << endl;
        cout << "===== " << k->info.namaKategori << " (" << k->info.idKategori << ") =====" << endl;

        adrProduk p = k->firstProduk;
        if (p == nullptr) {
            cout << "Belum ada produk" << endl;
        }

        while (p != nullptr) {
            cout << "[" << p->info.kodeProduk << "] " << p->info.namaProduk << endl;
            cout << "      Merek : " << p->info.merek << endl;
            cout << "      Harga : Rp" << p->info.harga << endl;
            cout << "      Stok  : " << p->info.stok << endl;
            p = p->next;
        }

        k = k->next;
    }
}

void updateProduk(adrProduk p, infotypeProduk x){
    if(p != nullptr){
        p->info = x;
        cout << "Produk berhasil diupdate" << endl;
    } else {
        cout << "Produk tidak ditemukan" << endl;
    }
}

void produkTermurah(List L){
    adrKategori k = L.first;
    adrProduk p;
    int minHarga;
    bool ditemukan = false;

    while(k != nullptr){
        p = k->firstProduk;
        while(p != nullptr){
            if(!ditemukan || p->info.harga < minHarga){
                minHarga = p->info.harga;
                ditemukan = true;
            }
            p = p-> next;
        }
        k = k-> next;
    }

    if(!ditemukan){
        cout << "Belum ada produk!!!" << endl;
        return;
    }
    k = L.first;
    while(k != nullptr){
        p = k-> firstProduk;

        while(p != nullptr){
            if(p-> info.harga == minHarga){
                cout << "Kategori       : " << k-> info.namaKategori << endl;
                cout << "Produk         : " << p-> info.namaProduk << endl;
                cout << "Harga          : " << p-> info.harga << endl;
            }
            p = p-> next;
        }
        k = k-> next;
    }
}
void produkTermahal(List L){
    adrKategori k = L.first;
    adrProduk p;
    int maxHarga = 0;
    bool ditemukan = false;

    while (k != nullptr) {
        p = k->firstProduk;

        while (p != nullptr) {
            if (!ditemukan || p->info.harga > maxHarga) {
                maxHarga = p->info.harga;
                ditemukan = true;
            }
            p = p->next;
        }

        k = k->next;
    }

    if (!ditemukan) {
        cout << "Belum ada produk!" << endl;
        return;
    }

    k = L.first;
    while (k != nullptr) {
        p = k->firstProduk;

        while (p != nullptr) {
            if (p->info.harga == maxHarga) {
                cout << "Kategori       : " << k->info.namaKategori << endl;
                cout << "Produk         : " << p->info.namaProduk << endl;
                cout << "Harga          : " << p->info.harga << endl;
                cout << endl;
            }
            p = p->next;
        }
        k = k->next;
    }
}
void cariRentanProduk(List L, int a, int b){
    adrKategori k = L.first;
    adrProduk p;
    bool ditemukan = false;

    if(a > b){
        cout << "Harga Tidak Valid" << endl;
        return;
    }

    while(k != nullptr){
        p = k-> firstProduk;

        while(p != nullptr){
            if(p-> info.harga >= a && p-> info.harga <= b){
                cout << "Kategori       : " << k-> info.namaKategori << endl;
                cout << "Produk         : " << p-> info.namaProduk << endl;
                cout << "Harga          : " << p-> info.harga << endl;
                cout << endl;

                ditemukan = true;
            }
            p = p-> next;
        }
        k = k-> next;
    }

    if(!ditemukan){
        cout << "Produk dalam rentan tersebut tidak ditemukan" << endl;
    }
}
