#include "MainWindow.h"

#include "../Page/BarangPage.h"
#include "../Page/PeminjamanPage.h"

#include <QButtonGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QWidget>

using namespace std;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      inventoryService(daftarBarang, daftarPeminjaman, repository),
      borrowingService(daftarBarang, daftarPeminjaman, repository)
{
    setWindowTitle("LogisTrack - Manajemen Inventaris & Peminjaman");
    resize(1240, 760);

    if (!muatData() || daftarBarang.empty()) {
        isiDataAwal();
        simpanData();
    }

    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Sidebar kiri
    QFrame *sidebar = new QFrame();
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(230);
    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 20, 20, 20);
    sideLayout->setSpacing(10);

    QLabel *brandTitle = new QLabel("LogisTrack");
    brandTitle->setObjectName("BrandTitle");
    QLabel *brandSub = new QLabel("MANAJEMEN INVENTARIS");
    brandSub->setObjectName("BrandSub");

    navBtnBarang = new QPushButton(" Barang");
    navBtnBarang->setObjectName("NavBtn");
    navBtnBarang->setCheckable(true);
    navBtnBarang->setChecked(true);

    navBtnPeminjaman = new QPushButton(" Peminjaman");
    navBtnPeminjaman->setObjectName("NavBtn");
    navBtnPeminjaman->setCheckable(true);

    QButtonGroup *navGroup = new QButtonGroup(this);
    navGroup->addButton(navBtnBarang, 0);
    navGroup->addButton(navBtnPeminjaman, 1);

    sideLayout->addWidget(brandTitle);
    sideLayout->addWidget(brandSub);
    sideLayout->addSpacing(25);
    sideLayout->addWidget(navBtnBarang);
    sideLayout->addWidget(navBtnPeminjaman);
    sideLayout->addStretch();
    mainLayout->addWidget(sidebar);

    // Stacked pages
    stackedPages = new QStackedWidget(central);
    mainLayout->addWidget(stackedPages);

    const auto onDataUpdated = [this]() {
        barangPage->refreshTable();
        peminjamanPage->refreshTable();
    };

    barangPage = new BarangPage(inventoryService, onDataUpdated, this);
    peminjamanPage = new PeminjamanPage(inventoryService, borrowingService,
                                        onDataUpdated, this);
    stackedPages->addWidget(barangPage);
    stackedPages->addWidget(peminjamanPage);

    connect(navGroup, &QButtonGroup::idClicked, this, [this](int idx) {
        stackedPages->setCurrentIndex(idx);
        if (idx == 0) {
            barangPage->refreshTable();
        } else {
            peminjamanPage->refreshTable();
        }
    });

    applyStylesheet();
    barangPage->refreshTable();
    peminjamanPage->refreshTable();
}

MainWindow::~MainWindow()
{
    simpanData();
}

void MainWindow::isiDataAwal()
{
    daftarBarang = {
        Barang(1, "Proyektor", 3, 3, "Lensa sudah dibersihkan"),
        Barang(2, "Laptop", 5, 5, "Semua dalam kondisi baik"),
        Barang(3, "Kursi", 20, 20, "Beberapa kursi rusak"),
        Barang(4, "Meja", 10, 10, "Semua meja dalam kondisi baik"),
        Barang(5, "Buku Tulis", 50, 50, "Stok cukup banyak"),
        Barang(6, "Pulpen", 100, 100, "Beberapa pulpen hilang"),
        Barang(7, "Whiteboard", 2, 2, "Satu whiteboard rusak"),
        Barang(8, "Proyektor Mini", 4, 4, "Semua dalam kondisi baik"),
        Barang(9, "Kabel HDMI", 15, 15, "Beberapa kabel rusak"),
        Barang(10, "Speaker Bluetooth", 6, 6, "Satu speaker hilang")
    };

    daftarPeminjaman.clear();
}

bool MainWindow::simpanData()
{
    return repository.simpanData(daftarBarang, daftarPeminjaman);
}

bool MainWindow::muatData()
{
    return repository.muatData(daftarBarang, daftarPeminjaman);
}

void MainWindow::applyStylesheet()
{
    setStyleSheet(R"(
        QMainWindow { background-color: #FBF8F9; font-family: 'Segoe UI', Arial, sans-serif; color: #1F2937; }
        #Sidebar { background-color: #FFFFFF; border-right: 1px solid #EFE6E9; }
        #BrandTitle { background: transparent; font-size: 20px; font-weight: bold; color: #6B1D35; }
        #BrandSub { background: transparent; font-size: 10px; font-weight: bold; color: #9CA3AF; letter-spacing: 1px; }
        #NavBtn { text-align: left; padding: 12px 16px; border-radius: 10px; font-size: 13px; font-weight: bold; color: #4B5563; background: transparent; border: none; }
        #NavBtn:checked { background-color: #6B1D35; color: #FFFFFF; }
        #KickerLabel { background: transparent; font-size: 10px; font-weight: bold; color: #9CA3AF; letter-spacing: 1px; }
        #PageTitle { background: transparent; font-size: 26px; font-weight: bold; color: #111827; }
        #PageSub { background: transparent; font-size: 13px; color: #6B7280; }
        QLineEdit, #SearchBox { background: #FFFFFF; color: #1F2937; border: 1px solid #E5E7EB; border-radius: 10px; padding: 10px 14px; font-size: 13px; }
        QComboBox { background-color: #FFFFFF; color: #1F2937; border: 1px solid #E5E7EB; border-radius: 10px; padding: 8px 12px; font-size: 13px; }
        QComboBox QAbstractItemView { background-color: #FFFFFF; color: #1F2937; selection-background-color: #F9EBEF; selection-color: #6B1D35; }
        #PrimaryBtn { background-color: #6B1D35; color: #FFFFFF; border-radius: 10px; padding: 10px 18px; font-size: 13px; font-weight: bold; border: none; }
        #PrimaryBtn { background-color: #6B1D35; color: #FFFFFF; border-radius: 10px; padding: 10px 18px; font-size: 13px; font-weight: bold; border: none; }
        #PrimaryBtn:hover { background-color: #521427; }
        #SecondaryBtn { background-color: #FFFFFF; color: #374151; border: 1px solid #D1D5DB; border-radius: 10px; padding: 10px 14px; font-size: 13px; font-weight: bold; }
        #MaroonBanner { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4A1223, stop:1 #7A233E); border-radius: 14px; }
        #DetailMaroonHeader { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4A1223, stop:1 #7A233E); border-top-left-radius: 14px; border-top-right-radius: 14px; }
        #WhiteCard { background-color: #FFFFFF; border: 1px solid #EFE6E9; border-radius: 14px; }
        #FilterPill { background-color: #F3F4F6; color: #4B5563; border-radius: 8px; padding: 6px 12px; font-size: 12px; font-weight: bold; border: none; }
        #FilterPill:checked { background-color: #6B1D35; color: #FFFFFF; }
        QTableWidget { background-color: #FFFFFF; color: #1F2937; border: none; gridline-color: #F3F4F6; font-size: 13px; }
        QTableWidget::item { color: #1F2937; background-color: #FFFFFF; }
        QHeaderView::section { background-color: #FFFFFF; color: #6B7280; font-weight: bold; font-size: 11px; padding: 8px; border: none; border-bottom: 1px solid #E5E7EB; }
        QTableWidget::item:selected { background-color: #F9EBEF; color: #6B1D35; }
    )");
}
