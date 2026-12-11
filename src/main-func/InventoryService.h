#ifndef LOGISTRACK_INVENTORY_SERVICE_H
#define LOGISTRACK_INVENTORY_SERVICE_H

#include <string>
#include <vector>

#include "../model/barang.h"
#include "../model/peminjaman.h"
#include "ServiceResult.h"

using namespace std;

class CsvRepository;

// Menangani aturan bisnis yang berkaitan dengan data barang inventaris.
// Kelas ini tidak bergantung pada Qt sehingga dapat diuji tanpa membuka GUI.
class InventoryService {
public:
    InventoryService(
        vector<Barang>& daftarBarang,
        vector<Peminjaman>& daftarPeminjaman,
        CsvRepository& repository
    );

    // Menambahkan barang baru. Stok tersedia awalnya sama dengan stok total.
    // Tidak ada atribut kategori pada model Barang.
    // catatan boleh kosong; implementasi dapat menyimpannya sebagai "-".
    // id barang yang berhasil dibuat dikembalikan melalui hasil.idTerkait.
    ServiceResult tambahBarang(
        const string& namaBarang,
        int stokTotal,
        const string& catatan = ""
    );

    // Mencari barang berdasarkan bagian dari nama barang (tanpa membedakan
    // huruf besar/kecil). Kata kunci kosong dapat berarti seluruh barang.
    vector<Barang> cariBarang(const std::string& kataKunci) const;

    // Akses baca untuk mengisi tabel barang atau pilihan barang pada dialog.
    const vector<Barang>& daftarBarang() const noexcept;

private:
    vector<Barang>& daftarBarang_;
    vector<Peminjaman>& daftarPeminjaman_;
    CsvRepository& repository_;

    int buatIdBarang() const;

    // Mengikuti rancangan proposal: simpanData menulis kedua file CSV.
    // Kontrak repository yang diharapkan:
    // simpanData(daftarBarang, daftarPeminjaman).
    bool simpanPerubahan();
};

#endif // LOGISTRACK_INVENTORY_SERVICE_H
