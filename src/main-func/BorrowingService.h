#ifndef LOGISTRACK_BORROWING_SERVICE_H
#define LOGISTRACK_BORROWING_SERVICE_H

#include <string>
#include <vector>

#include "../model/barang.h"
#include "../model/peminjaman.h"
#include "ServiceResult.h"

class CsvRepository;

// Menangani transaksi peminjaman, perubahan tanggal, pengembalian,
// pencarian, filter, serta perhitungan keterlambatan.
// Pengembalian hanya dilakukan untuk seluruh jumlah dalam satu transaksi.
class BorrowingService {
public:
    BorrowingService(
        std::vector<Barang>& daftarBarang,
        std::vector<Peminjaman>& daftarPeminjaman,
        CsvRepository& repository
    );

    // Mencatat peminjaman baru dan mengurangi stok barang jika mencukupi.
    // Tanggal pinjam diisi otomatis dengan tanggal hari ini.
    // NIM peminjam merupakan data wajib.
    // id transaksi yang berhasil dibuat dikembalikan melalui hasil.idTerkait.
    ServiceResult catatPeminjaman(
        int idBarang,
        const std::string& namaPeminjam,
        const std::string& nimPeminjam,
        int jumlah,
        const std::string& tanggalKembali,
        const std::string& catatan = ""
    );

    // Mengubah batas pengembalian dengan menambah/mengurangi selisih hari.
    // Gagal jika transaksi sudah dikembalikan atau tanggal baru lebih awal
    // daripada tanggal peminjaman.
    ServiceResult ubahDurasiPinjam(int idPeminjaman, int selisihHari);

    // Mencatat pengembalian seluruh jumlah yang dipinjam sekaligus.
    // Tanggal pengembalian diisi otomatis dengan tanggal hari ini.
    ServiceResult catatPengembalian(int idPeminjaman);

    // Filter status yang didukung: "Semua", "Dipinjam",
    // "Dikembalikan", dan "Terlambat". Kata kunci mencari nama peminjam.
    std::vector<Peminjaman> filterPeminjaman(
        const std::string& kataKunci = "",
        const std::string& status = "Semua"
    ) const;

    // Status terlambat dihitung, bukan disimpan: transaksi masih "Dipinjam"
    // dan tanggal hari ini sudah melewati tanggal_kembali.
    bool cekTerlambat(const Peminjaman& peminjaman) const;

    // Akses baca untuk menampilkan transaksi pada tabel UI.
    const std::vector<Peminjaman>& daftarPeminjaman() const noexcept;

private:
    std::vector<Barang>& daftarBarang_;
    std::vector<Peminjaman>& daftarPeminjaman_;
    CsvRepository& repository_;

    int cariIndexBarang(int idBarang) const;
    int cariIndexPeminjaman(int idPeminjaman) const;
    int buatIdPeminjaman() const;

    // Penyimpanan transaksi perlu mempertahankan konsistensi kedua file CSV.
    // Kontrak repository yang diharapkan:
    // simpanData(daftarBarang, daftarPeminjaman).
    bool simpanPerubahan();
};

#endif
