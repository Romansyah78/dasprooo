#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QStackedWidget>
#include <vector>

#include "../../model/barang.h"
#include "../../model/peminjaman.h"
#include "../../read-data/readCsv.h"

using namespace std;

class BarangPage;
class PeminjamanPage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    vector<Barang> daftarBarang;
    vector<Peminjaman> daftarPeminjaman;

    CsvRepository repository;

    QStackedWidget *stackedPages;
    QPushButton *navBtnBarang;
    QPushButton *navBtnPeminjaman;

    BarangPage *barangPage;
    PeminjamanPage *peminjamanPage;

    void applyStylesheet();
    bool muatData();
    bool simpanData();
    void isiDataAwal();
};

#endif
