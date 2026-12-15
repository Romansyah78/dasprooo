#ifndef LOGISTRACK_BARANG_H
#define LOGISTRACK_BARANG_H

#include <string>

using namespace std;

struct Barang {
    int id_barang;
    string nama_barang;
    int stok_total;
    int stok_tersedia;
    string catatan;

    Barang() = default;

    Barang(int id, const string& nama, int total, int tersedia, const string& catatan)
        : id_barang(id), nama_barang(nama), stok_total(total), stok_tersedia(tersedia), catatan(catatan) {}
};

#endif

