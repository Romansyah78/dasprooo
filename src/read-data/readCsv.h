#ifndef CSV_REPOSITORY_H
#define CSV_REPOSITORY_H

#include <vector>
#include <fstream>
#include <iostream>
#include "../model/barang.h"
#include "../model/peminjaman.h"

using namespace std;

class CsvRepository {
public:
    bool muatBarang(vector<Barang>& daftarBarang);
    bool muatPeminjaman(
        vector<Peminjaman>& daftarPinjam
    );
    bool muatData(
        vector<Barang>& daftarBarang, vector<Peminjaman>& daftarPinjam
    );
    bool simpanBarang(
        const vector<Barang>& daftarBarang
    );
    bool simpanPeminjaman(
        const vector<Peminjaman>& daftarPinjam
    );
    bool simpanData(
        const vector<Barang>& daftarBarang, const vector<Peminjaman>& daftarPinjam
    );
};

#endif