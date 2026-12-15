#ifndef PEMINJAMANPAGE_H
#define PEMINJAMANPAGE_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <vector>
#include <functional>
#include "../model/barang.h"
#include "../model/peminjaman.h"

using namespace std;

class InventoryService;
class BorrowingService;

class PeminjamanPage : public QWidget
{
    Q_OBJECT
public:
    explicit PeminjamanPage(InventoryService& inventoryService,
                            BorrowingService& borrowingService,
                            std::function<void()> onDataChangedCallback,
                            QWidget *parent = nullptr);

    void refreshTable();

private slots:
    void onCatatPeminjamanClicked();
    void onUbahDurasiClicked();
    void onCatatPengembalianClicked();
    void onFilterChanged(int id);
    void onSelectionChanged();

private:
    InventoryService& inventoryService;
    BorrowingService& borrowingService;
    std::function<void()> onDataChanged;
    int currentFilter = 0;

    QLineEdit *searchEdit;
    QLabel *lblJumlahTransaksi;
    QPushButton *btnSemua, *btnDipinjam, *btnDikembalikan, *btnTerlambat;
    QTableWidget *tabelPinjam;

    // Panel Detail Kanan
    QLabel *lblDetHeader, *lblDetStatus, *lblDetNama;
    QLabel *lblDetBarang, *lblDetJml, *lblDetTglPinjam, *lblDetBatas, *lblDetTglKembali, *lblDetCatatan;
    QPushButton *btnUbahTanggal, *btnCatatPengembalian;

    QString cariNamaBarang(int idBarang) const;
    bool isTerlambat(const Peminjaman &p) const;
};

#endif 