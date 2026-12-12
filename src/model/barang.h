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
};

#endif

