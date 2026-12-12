#ifndef LOGISTRACK_PEMINJAMAN_H
#define LOGISTRACK_PEMINJAMAN_H

#include <string>
    
using namespace std;

struct Peminjaman {
    int id_peminjaman;
    int id_barang;
    string nama_peminjam;
    string nim_peminjam;
    int jumlah;
    string tanggal_pinjam;
    string tanggal_kembali;
    string tanggal_dikembalikan;
    string status;
    string catatan;
};

#endif

