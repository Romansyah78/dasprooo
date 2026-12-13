#ifndef LOGISTRACK_DATE_SERVICE_H
#define LOGISTRACK_DATE_SERVICE_H

#include <ctime>
#include <string>

using namespace std;

// Kumpulan fungsi tanggal yang dipakai oleh fitur peminjaman.
// Format tanggal untuk seluruh fungsi adalah YYYY-MM-DD.
class DateService final {
public:
    DateService() = delete; // Semua fungsi bersifat static.

    // Mengambil tanggal lokal komputer saat ini dalam format YYYY-MM-DD.
    static string ambilTanggalHariIni();

    // Menambahkan atau mengurangi sejumlah hari dari tanggal awal.
    // Mengembalikan string kosong jika tanggal awal tidak valid.
    static string tambahHari(const string& tanggal, int jumlahHari);

    // Memastikan tanggal benar-benar valid (termasuk jumlah hari dalam bulan
    // dan tahun kabisat), bukan hanya cocok dengan pola YYYY-MM-DD.
    static bool tanggalValid(const string& tanggal);

    // Membandingkan dua tanggal valid. Mengembalikan true jika tanggalA
    // lebih awal daripada tanggalB. Pemanggil harus memastikan keduanya valid.
    static bool tanggalSebelum(
        const string& tanggalA,
        const string& tanggalB
    );
};

#endif // LOGISTRACK_DATE_SERVICE_H
