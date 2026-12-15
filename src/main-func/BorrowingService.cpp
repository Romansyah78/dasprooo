#include "BorrowingService.h"
#include "../read-data/readCsv.h"

using namespace std;

BorrowingService::BorrowingService(
    vector<Barang>& daftarBarang,
    vector<Peminjaman>& daftarPeminjaman,
    CsvRepository& repository
) : daftarBarang(daftarBarang), daftarPeminjaman(daftarPeminjaman), repository(repository) {}

bool BorrowingService::simpanPerubahan() {
    return repository.simpanData(daftarBarang, daftarPeminjaman);
}

int BorrowingService::buatIdPeminjaman() const {
    int maxId = 0;
    for (const auto& peminjaman : daftarPeminjaman) {
        if (peminjaman.id_peminjaman > maxId) {
            maxId = peminjaman.id_peminjaman;
        }
    }
    return maxId + 1;
}

int BorrowingService::cariIndexBarang(int idBarang) const {
    for (size_t i = 0; i < daftarBarang.size(); ++i) {
        if (daftarBarang[i].id_barang == idBarang) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int BorrowingService::cariIndexPeminjaman(int idPeminjaman) const {
    for (size_t i = 0; i < daftarPeminjaman.size(); ++i) {
        if (daftarPeminjaman[i].id_peminjaman == idPeminjaman) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

ServiceResult BorrowingService::catatPeminjaman(
    int idBarang,
    const string& namaPeminjam,
    const string& nimPeminjam,
    int jumlah,
    const string& tanggalKembali,
    const string& catatan
) {
    if (namaPeminjam.empty() || nimPeminjam.empty() || jumlah <= 0 ||
        !DateService::tanggalValid(tanggalKembali)) {
        return ServiceResult(false, pesanError::InvalidInput,
                             "Input tidak valid. Pastikan semua data diisi dengan benar.");
    }

    int indexBarang = cariIndexBarang(idBarang);
    if (indexBarang == -1) {
        return ServiceResult(false, pesanError::NotFound,
                             "Barang dengan ID tersebut tidak ditemukan.");
    }

    Barang& barang = daftarBarang[indexBarang];
    if (barang.stok_tersedia < jumlah) {
        return ServiceResult(false, pesanError::InsufficientStock,
                             "Stok barang tidak mencukupi.");
    }

    barang.stok_tersedia -= jumlah;

    Peminjaman peminjamanBaru;
    peminjamanBaru.id_peminjaman = buatIdPeminjaman();
    peminjamanBaru.id_barang = idBarang;
    peminjamanBaru.nama_peminjam = namaPeminjam;
    peminjamanBaru.nim_peminjam = nimPeminjam;
    peminjamanBaru.jumlah = jumlah;
    peminjamanBaru.tanggal_pinjam = DateService::ambilTanggalHariIni();
    peminjamanBaru.tanggal_kembali = tanggalKembali;
    peminjamanBaru.tanggal_dikembalikan = "-";
    peminjamanBaru.status = "Dipinjam";
    peminjamanBaru.catatan = catatan;

    daftarPeminjaman.push_back(peminjamanBaru);
    if (!simpanPerubahan()) {
        daftarPeminjaman.pop_back();
        barang.stok_tersedia += jumlah;
        return ServiceResult(false, pesanError::PersistenceError,
                             "Gagal menyimpan data peminjaman.");
    }

    return ServiceResult(true, pesanError::None, "Peminjaman berhasil dicatat.",
                         peminjamanBaru.id_peminjaman);
}

ServiceResult BorrowingService::ubahDurasiPinjam(int idPeminjaman, int selisihHari) {
    int indexPeminjaman = cariIndexPeminjaman(idPeminjaman);
    if (indexPeminjaman == -1) {
        return ServiceResult(false, pesanError::NotFound,
                             "Transaksi peminjaman tidak ditemukan.");
    }

    Peminjaman& peminjaman = daftarPeminjaman[indexPeminjaman];
    if (peminjaman.status != "Dipinjam") {
        return ServiceResult(false, pesanError::AlreadyReturned,
                             "Transaksi sudah dikembalikan.");
    }

    string tanggalLama = peminjaman.tanggal_kembali;
    string tanggalBaru = DateService::tambahHari(tanggalLama, selisihHari);
    if (!DateService::tanggalValid(tanggalBaru) ||
        DateService::tanggalSebelum(tanggalBaru, peminjaman.tanggal_pinjam)) {
        return ServiceResult(false, pesanError::InvalidDate,
                             "Tanggal baru tidak valid atau lebih awal dari tanggal pinjam.");
    }

    peminjaman.tanggal_kembali = tanggalBaru;
    if (!simpanPerubahan()) {
        peminjaman.tanggal_kembali = tanggalLama;
        return ServiceResult(false, pesanError::PersistenceError,
                             "Gagal menyimpan perubahan tanggal pengembalian.");
    }

    return ServiceResult(true, pesanError::None, "Durasi peminjaman berhasil diubah.");
}

ServiceResult BorrowingService::catatPengembalian(int idPeminjaman) {
    int indexPeminjaman = cariIndexPeminjaman(idPeminjaman);
    if (indexPeminjaman == -1) {
        return ServiceResult(false, pesanError::NotFound,
                             "Transaksi peminjaman tidak ditemukan.");
    }

    Peminjaman& peminjaman = daftarPeminjaman[indexPeminjaman];
    if (peminjaman.status != "Dipinjam") {
        return ServiceResult(false, pesanError::AlreadyReturned,
                             "Transaksi sudah dikembalikan.");
    }

    int indexBarang = cariIndexBarang(peminjaman.id_barang);
    if (indexBarang == -1) {
        return ServiceResult(false, pesanError::NotFound,
                             "Barang terkait tidak ditemukan.");
    }

    Barang& barang = daftarBarang[indexBarang];
    const int stokLama = barang.stok_tersedia;
    const string tanggalLama = peminjaman.tanggal_dikembalikan;

    barang.stok_tersedia += peminjaman.jumlah;
    peminjaman.tanggal_dikembalikan = DateService::ambilTanggalHariIni();
    peminjaman.status = "Dikembalikan";

    if (!simpanPerubahan()) {
        barang.stok_tersedia = stokLama;
        peminjaman.tanggal_dikembalikan = tanggalLama;
        peminjaman.status = "Dipinjam";
        return ServiceResult(false, pesanError::PersistenceError,
                             "Gagal menyimpan pengembalian.");
    }

    return ServiceResult(true, pesanError::None, "Pengembalian berhasil dicatat.");
}

bool BorrowingService::cekTerlambat(const Peminjaman& peminjaman) const {
    if (peminjaman.status != "Dipinjam") {
        return false;
    }
    const string tanggalHariIni = DateService::ambilTanggalHariIni();
    return DateService::tanggalSebelum(peminjaman.tanggal_kembali, tanggalHariIni);
}

vector<Peminjaman> BorrowingService::filterPeminjaman(
    const string& kataKunci,
    const string& status
) const {
    vector<Peminjaman> hasil;
    for (const auto& peminjaman : daftarPeminjaman) {
        const bool cocokKataKunci = kataKunci.empty() ||
            peminjaman.nama_peminjam.find(kataKunci) != string::npos ||
            peminjaman.nim_peminjam.find(kataKunci) != string::npos;
        const bool cocokStatus = status == "Semua" ||
            peminjaman.status == status ||
            (status == "Terlambat" && cekTerlambat(peminjaman));
        if (cocokKataKunci && cocokStatus) {
            hasil.push_back(peminjaman);
        }
    }
    return hasil;
}

const vector<Peminjaman>& BorrowingService::daftarPinjam() const noexcept {
    return daftarPeminjaman;
}
