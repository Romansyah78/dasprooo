#ifndef LOGISTRACK_BORROWING_SERVICE_H
#define LOGISTRACK_BORROWING_SERVICE_H

#include <string>
#include <vector>

#include "../model/barang.h"
#include "../model/peminjaman.h"
#include "ServiceResult.h"

using namespace std;

class CsvRepository;

// Menangani transaksi peminjaman, perubahan tanggal, pengembalian,
// pencarian, filter, serta perhitungan keterlambatan.
// Pengembalian hanya dilakukan untuk seluruh jumlah dalam satu transaksi.
class BorrowingService {
public:
    BorrowingService(
        vector<Barang>& daftarBarang,
        vector<Peminjaman>& daftarPeminjaman,
        CsvRepository& repository
    );

    // Mencatat peminjaman baru dan mengurangi stok barang jika mencukupi.
    // Tanggal pinjam diisi otomatis dengan tanggal hari ini.
    // NIM peminjam merupakan data wajib.
    // id transaksi yang berhasil dibuat dikembalikan melalui hasil.idTerkait.
    ServiceResult catatPeminjaman(
        int idBarang,
        const string& namaPeminjam,
        const string& nimPeminjam,
        int jumlah,
        const string& tanggalKembali,
        const string& catatan = ""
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
    vector<Peminjaman> filterPeminjaman(
        const string& kataKunci = "",
        const string& status = "Semua"
    ) const;

    // Status terlambat dihitung, bukan disimpan: transaksi masih "Dipinjam"
    // dan tanggal hari ini sudah melewati tanggal_kembali.
    bool cekTerlambat(const Peminjaman& peminjaman) const;

    // Akses baca untuk menampilkan transaksi pada tabel UI.
    const vector<Peminjaman>& daftarPeminjaman() const noexcept;

private:
    vector<Barang>& daftarBarang_;
    vector<Peminjaman>& daftarPeminjaman_;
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
