#include "readCsv.h"

using namespace std;

string fileBarang = "../../data/barang.csv";
string filePeminjaman = "../../data/peminjaman.csv";

bool CsvRepository::muatBarang(vector<Barang>& daftarBarang) {
    ifstream file(fileBarang);
    if (!file.is_open()) {
        cerr << "Gagal membuka file barang.csv" << endl;
        return false;
    }

    string line;
    while (getline(file, line)) {
        Barang barang;
        size_t pos = 0;
        int kolom = 0;

        while ((pos = line.find(',')) != string::npos) {
            string token = line.substr(0, pos);
            switch (kolom) {
                case 0: barang.id_barang = stoi(token); break;
                case 1: barang.nama_barang = token; break;
                case 2: barang.stok_total = stoi(token); break;
                case 3: barang.stok_tersedia = stoi(token); break;
                case 4: barang.catatan = token; break;
            }
            line.erase(0, pos + 1);
            kolom++;
        }
        barang.catatan = line;

        daftarBarang.push_back(barang);
    }

    file.close();
    return true;
}

bool CsvRepository::muatPeminjaman(vector<Peminjaman>& daftarPinjam) {
    ifstream file(filePeminjaman);
    if (!file.is_open()) {
        cerr << "Gagal membuka file peminjaman.csv" << endl;
        return false;
    }

    string line;
    while (getline(file, line)) {
        Peminjaman pinjam;
        size_t pos = 0;
        int kolom = 0;

        while ((pos = line.find(',')) != string::npos) {
            string token = line.substr(0, pos);
            switch (kolom) {
                case 0: pinjam.id_peminjaman = stoi(token); break;
                case 1: pinjam.id_barang = stoi(token); break;
                case 2: pinjam.nama_peminjam = token; break;
                case 3: pinjam.nim_peminjam = token; break;
                case 4: pinjam.jumlah = stoi(token); break;
                case 5: pinjam.tanggal_pinjam = token; break;
                case 6: pinjam.tanggal_kembali = token; break;
                case 7: pinjam.tanggal_dikembalikan = token; break;
                case 8: pinjam.status = token; break;
            }
            line.erase(0, pos + 1);
            kolom++;
        }
        pinjam.catatan = line;

        daftarPinjam.push_back(pinjam);
    }

    file.close();
    return true;
}

bool CsvRepository::muatData(vector<Barang>& daftarBarang, vector<Peminjaman>& daftarPinjam) {
    return muatBarang(daftarBarang) && muatPeminjaman(daftarPinjam);
}

bool CsvRepository::simpanBarang(const vector<Barang>& daftarBarang) {
    ofstream file(fileBarang);
    if (!file.is_open()) {
        cerr << "Gagal membuka file barang.csv" << endl;
        return false;
    }

    for (const auto& barang : daftarBarang) {
        file << barang.id_barang << ","
             << barang.nama_barang << ","
             << barang.stok_total << ","
             << barang.stok_tersedia << ","
             << barang.catatan << "\n";
    }

    file.close();
    return true;
}

bool CsvRepository::simpanPeminjaman(const vector<Peminjaman>& daftarPinjam) {
    ofstream file(filePeminjaman);
    if (!file.is_open()) {
        cerr << "Gagal membuka file peminjaman.csv" << endl;
        return false;
    }

    for (const auto& pinjam : daftarPinjam) {
        file << pinjam.id_peminjaman << ","
             << pinjam.id_barang << ","
             << pinjam.nama_peminjam << ","
             << pinjam.nim_peminjam << ","
             << pinjam.jumlah << ","
             << pinjam.tanggal_pinjam << ","
             << pinjam.tanggal_kembali << ","
             << pinjam.tanggal_dikembalikan << ","
             << pinjam.status << ","
             << pinjam.catatan << "\n";
    }

    file.close();
    return true;
}

bool CsvRepository::simpanData(const vector<Barang>& daftarBarang, const vector<Peminjaman>& daftarPinjam) {
    return simpanBarang(daftarBarang) && simpanPeminjaman(daftarPinjam);
}