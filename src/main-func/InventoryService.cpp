#include "InventoryService.h"
#include "../read-data/readCsv.h"

using namespace std;

InventoryService::InventoryService(
    vector<Barang>& daftarBarang,
    vector<Peminjaman>& daftarPeminjaman,
    CsvRepository& repository
) : daftarBarang_(daftarBarang), daftarPeminjaman_(daftarPeminjaman), repository(repository) {}

bool InventoryService::simpanPerubahan() {
    return repository.simpanData(daftarBarang_, daftarPeminjaman_);
}

int InventoryService::buatIdBarang() const {
    int maxId = 0;
    for (const auto& barang : daftarBarang_) {
        if (barang.id_barang > maxId) {
            maxId = barang.id_barang;
        }
    }
    return maxId + 1;
}

ServiceResult InventoryService::tambahBarang(
    const string& namaBarang,
    int stokTotal,
    const string& catatan
) {
    if (namaBarang.empty() || stokTotal <= 0) {
        return ServiceResult(false, pesanError::InvalidInput,
                             "Nama barang tidak boleh kosong dan stok total harus lebih dari 0.");
    }

    const int idBaru = buatIdBarang();
    Barang barangBaru(idBaru, namaBarang, stokTotal, stokTotal,
                      catatan.empty() ? "-" : catatan);
    daftarBarang_.push_back(barangBaru);

    if (!simpanPerubahan()) {
        daftarBarang_.pop_back();
        return ServiceResult(false, pesanError::PersistenceError,
                             "Gagal menyimpan data ke file CSV.");
    }

    return ServiceResult(true, pesanError::None, "Barang berhasil ditambahkan.", idBaru);
}

vector<Barang> InventoryService::cariBarang(const string& kataKunci) const {
    vector<Barang> hasil;
    for (const auto& barang : daftarBarang_) {
        if (kataKunci.empty() ||
            barang.nama_barang.find(kataKunci) != string::npos) {
            hasil.push_back(barang);
        }
    }
    return hasil;
}

const vector<Barang>& InventoryService::daftarBarang() const noexcept {
    return daftarBarang_;
}
