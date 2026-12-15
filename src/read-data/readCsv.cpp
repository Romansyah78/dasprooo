#include "readCsv.h"

#include <sstream>

using namespace std;

namespace {
const string fileBarang = "data/barang.csv";
const string filePeminjaman = "data/peminjaman.csv";
}

bool CsvRepository::muatBarang(vector<Barang>& daftarBarang) {
    ifstream file(fileBarang);
    if (!file.is_open()) {
        cerr << "Gagal membuka file barang.csv" << endl;
        return false;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string id, nama, total, tersedia, catatan;
        if (!getline(ss, id, ',') || !getline(ss, nama, ',') ||
            !getline(ss, total, ',') || !getline(ss, tersedia, ',')) {
            cerr << "Format data barang.csv tidak valid." << endl;
            return false;
        }
        getline(ss, catatan);

        try {
            daftarBarang.emplace_back(stoi(id), nama, stoi(total), stoi(tersedia),
                                      catatan.empty() ? "-" : catatan);
        } catch (const exception&) {
            cerr << "Data barang.csv mengandung nilai yang tidak valid." << endl;
            return false;
        }
    }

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
        if (line.empty()) continue;

        stringstream ss(line);
        string id, idBarang, nama, nim, jumlah, tanggalPinjam;
        string tanggalKembali, tanggalDikembalikan, status, catatan;

        if (!getline(ss, id, ',') || !getline(ss, idBarang, ',') ||
            !getline(ss, nama, ',') || !getline(ss, nim, ',') ||
            !getline(ss, jumlah, ',') || !getline(ss, tanggalPinjam, ',') ||
            !getline(ss, tanggalKembali, ',') ||
            !getline(ss, tanggalDikembalikan, ',') ||
            !getline(ss, status, ',')) {
            cerr << "Format data peminjaman.csv tidak valid." << endl;
            return false;
        }
        getline(ss, catatan);

        try {
            Peminjaman pinjam{};
            pinjam.id_peminjaman = stoi(id);
            pinjam.id_barang = stoi(idBarang);
            pinjam.nama_peminjam = nama;
            pinjam.nim_peminjam = nim;
            pinjam.jumlah = stoi(jumlah);
            pinjam.tanggal_pinjam = tanggalPinjam;
            pinjam.tanggal_kembali = tanggalKembali;
            pinjam.tanggal_dikembalikan = tanggalDikembalikan;
            pinjam.status = status;
            pinjam.catatan = catatan.empty() ? "-" : catatan;
            daftarPinjam.push_back(pinjam);
        } catch (const exception&) {
            cerr << "Data peminjaman.csv mengandung nilai yang tidak valid." << endl;
            return false;
        }
    }

    return true;
}

bool CsvRepository::muatData(vector<Barang>& daftarBarang,
                             vector<Peminjaman>& daftarPinjam) {
    daftarBarang.clear();
    daftarPinjam.clear();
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

    return file.good();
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

    return file.good();
}

bool CsvRepository::simpanData(const vector<Barang>& daftarBarang,
                               const vector<Peminjaman>& daftarPinjam) {
    return simpanBarang(daftarBarang) && simpanPeminjaman(daftarPinjam);
}
