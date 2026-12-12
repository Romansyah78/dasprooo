#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QtMainWindow>
#include <QStackedWidget>
#include <QpushButton>
#include <vector>
#include "DataModels.h"
#include "../model/barang.h"
#include "../model/peminjaman.h"

class MainWindow : public QMainWindow{
    Q_OBJECT
    public:
        explicit MainWindow(QWidget *parent = nullptr);
        ~MainWindow();

        private:
        std::vector<Barang> daftarBarang;
        std::vector<Peminjaman> daftarpinjam;

        QStackedWidget *stackpages;
        QPushButton *navBtnBarang;
        QPushButton *navBtnPeminjaman;

        BarangPage *barangpage;
        PeminjamanPage *peminjamPage;

        void applyStylesheet();
        bool muatData();
        bool simpanData();
        void isiDataAwal();
};
#endif

