#include "MainWindow.h"
#include <QHboxlayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QLabel>
#include <QButtonGroup>
#include <fstream>
#include <sstream>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent){
    setWindowTittle("LogisTrack - Manajemen Invetaris & Peminjaman");
    resize(1240, 760);

    if(!muatData()|| daftarBarang.empty()){
        isiDataAwal();
        SimpanData();
    }

    QWidget *central = new Widget(this);
    setCentralWidget(central);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainlayout ->setContentMargins(0, 0, 0, 0);
    mainLayout ->setSpacing(0);

    //sidebar kiri
    QFrame *sidebar = new QFrame();
    sidebar ->setobjectName("sidebar");
    sidebar->setFixedWidth(230);
    QVBoxLayout *sidelayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 20, 20, 20);
    sideLayout ->setSpacing(10);

    QLabel *brandTittle = new QLabel("LogisTrack");
    brandTittle->setObjectName("brandTitle");
    QLabel *brandSub = new QLabel("MANAJEMEN INVENTARIS");
    brandSub->setObjectName("BrandSub");

    navBtnBarang = new QPushButton(" Barang");
    navBtnBarang->SetObjectName("NavBtn");
    navBtnBarang->setCheckaable(true);
    navBtnBarang->setChecked(true);

    navBtnPeminjaman = new QPushButton (" Peminjaman");
    navBtnPeminjaman->setObjectName("NavBtn");
    navBtnPeminjaman->setCheckable(true);

    QButtonGroup *navGroup = new QButtonGroup(this);
    navgroup->addButton(navBtnBarang, 0);
    navGroup->addButton(navBtnPeminjaman, 1);

    sideLayout->addWidget(brandTitle);
    sideLayout->addWidget(brandSub);
    sideLayout->addSpacing(25);
    sidelayout->addWidget(navBtnBarang);
    sideLayout->addWidget(navBtnPeminjaman);
    sideLayout->addStretch();
    mainLayout->addWidget(sidebar);

    //stacked pages
    stackedPaages = new QStackedWidget();
    mainLayout->addWidget(stackedPages);

    auto onDataUpdated = [this](){
        simpanData();
        barangpage->refreshTable();
        peminjamPage->refreshTable();
    };

    barangPage = new BarangPage(&daftarBarang, onDataUpdated, this);
    peminjamanPage = new PeminjamanPage(&daftarBarang, &daftarPinjam, onDataUpdated, this);
    stackedPages->addWidget(barangPage);
    stackedPages->addWidget(peminjamanPage);

    connect(navGroup, &QButtonGroup::idClicked, [this(ind idx)]{
        stackedPages->setCurrentIndex(idx);
        if (idx==0) barangPage->refreshTable();
        else peminjamanPage->refreshTable();

    });

    applystylesheet();
    barangPage->refreshTable();
    peminjamanPage->refreshTable();
}

MainWindow::~MainWindow(){
    simpanData();
}

void MainWindow::isiDataAwal(
    {
        daftarBarang = {
            {1, "proyektor", "Elektronik", 3, 2, "Lensa sudah dibersihkan"},
            {2, "Laptop", "Elektronik", 5, 5, "Semua dalam kondisi baik"},
            {3, "Kursi", "Furniture", 20, 15, "Beberapa kursi rusak"},
            {4, "Meja", "Furniture", 10, 10, "Semua meja dalam kondisi baik"},
            {5, "Buku Tulis", "Alat Tulis", 50, 50, "Stok cukup banyak"},
            {6, "Pulpen", "Alat Tulis", 100, 90, "Beberapa pulpen hilang"},
            {7, "Whiteboard", "Elektronik", 2, 1, "Satu whiteboard rusak"},
            {8, "Proyektor Mini", "Elektronik", 4, 4, "Semua dalam kondisi baik"},
            {9, "Kabel HDMI", "Aksesoris Elektronik", 15, 12, "Beberapa kabel rusak"},
            {10, "Speaker Bluetooth", "Elektronik", 6, 5, "Satu speaker hilang"}
          };
          daftarPinjam = {
            {1, 1, "Rina Nose", "2026-12-05", "_", "Dipinjam", "Untuk Seminar"},
            {2, 2, "Angelina Jolie", "2026-12-06", "_", "Dipinjam", "Untuk rapat Hima"},
            {3, 3, "Brad Pitt", "2026-12-07", "_", "Dipinjam", "Untuk Acara"},
            {4, 4, "Scarlett Johansson", "2026-12-08", "_", "Dipinjam", "Untuk Workshop"},
            {5, 5, "Chris Hemsworth", "2026-12-09", "_", "Dipinjam", "Untuk Pelatihan"},
            {6, 6, "Natalie Portman", "2026-12-10", "_", "Dipinjam", "Untuk Rapat Hima"},
            {7, 7, "Leonardo DiCaprio", "2026-12-11", "_", "Dipinjam", "Untuk Pertemuan"},
            {8, 8, "Emma Watson", "2026-12-12", "_", "Dipinjam", "Untuk Diskusi"},
            {9, 9, "Tom Hanks", "2026-12-13", "2026-12-15", "Dikembalikan", "Untuk Seminar"},
            {10, 10, "Meryl Streep", "2026-12-14", "2026-12-16", "Dikembalikan", "Untuk Workshop"}
          };
    }
bool MainWindow::simpanData()
{
    std::ofstream fb("barang.csv");
    if(!fb.is_open()) return false;
    fb << "id_barang,nama_barang,kategori,stok_total,stok_tersedia,catatan\n";
    for (const auto &b : daftarBarang){
        fb << b.id_barang << "," << b.nama_barang << "," << b.kategori << ","
           << b.stok_total << "," << b.stok_tersedia << "," << b.catatan << "\n";        
    }
    fb.close();

    std::ofstream fp("peminjaman.csv");
    if(!fp.is_open()) return false;
    fp << "id_peminjaman,id_barang,nama_peminjam,jumlah,tanggal_pinjam,tanggal_dikembalikan,status,catatan\n";
    for (const auto &p : daftarPinjam){
        fp << p.id_peminjaman << "," << p.id_barang << "," << p.nama_peminjam << ","
           << p.jumlah << "," << p.tanggal_pinjam << "," << p.tanggal_dikembalikan
           << "," << p.status << "," << p.catatan << "\n";        
    }
    fp.close();
    return true;
}

bool MainWindow::muatData()
{
    std::ifstream fb("barang.csv");
    if(!fb.is_open()) return false;
    daftarBarang.clear();
    std::string line;
    std::getline(fb, line); // skip header
    while (std::getline(fb, line)) {
        std::stringstream ss(line);
        std::string id, nama, kat, tot, sedia, cat;
        std::getline(ss, id, ',');
        std::getline(ss, nama, ',');
        std::getline(ss, kat, ',');
        std::getline(ss, tot, ',');
        std::getline(ss, sedia, ',');
        std::getline(ss, cat, ',');
        if (!id.empty()){
            daftarBarang.push_back({std::stoi(id), nama, kat, std::stoi(tot), std::stoi(sedia), cat});
        }
    }
    fb.close();

    std::ifstream fp("peminjaman.csv");
    if (fp.is_open()){
        daftarPinjam.clear();
        std::getline(fp, line); // skip header
        while (std::getline(fp, line)) {
            std::stringstream ss(line);
            std::string id, idB, nama, jml, tP, tK, tDik, stat, cat;
            std::getline(ss, id, ',');
            std::getline(ss, idB, ',');
            std::getline(ss, nama, ',');
            std::getline(ss, jml, ',');
            std::getline(ss, tP, ',');
            std::getline(ss, tK, ',');
            std::getline(ss, tDik, ',');
            std::getline(ss, stat, ',');
            std::getline(ss, cat, ',');
            if (!id.empty()){
                daftarPinjam.push_back({std::stoi(id), std::stoi(idB), nama, std::stoi(jml), tP, tK, stat, cat});
            }
        }
        fp.close();
    }
    return true;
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
        #SearchBox { background: #FFFFFF; border: 1px solid #E5E7EB; border-radius: 10px; padding: 10px 14px; font-size: 13px; }
        #PrimaryBtn { background-color: #6B1D35; color: #FFFFFF; border-radius: 10px; padding: 10px 18px; font-size: 13px; font-weight: bold; border: none; }
        #PrimaryBtn:hover { background-color: #521427; }
        #SecondaryBtn { background-color: #FFFFFF; color: #374151; border: 1px solid #D1D5DB; border-radius: 10px; padding: 10px 14px; font-size: 13px; font-weight: bold; }
        #MaroonBanner { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4A1223, stop:1 #7A233E); border-radius: 14px; }
        #DetailMaroonHeader { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #4A1223, stop:1 #7A233E); border-top-left-radius: 14px; border-top-right-radius: 14px; }
        #WhiteCard { background-color: #FFFFFF; border: 1px solid #EFE6E9; border-radius: 14px; }
        #FilterPill { background-color: #F3F4F6; color: #4B5563; border-radius: 8px; padding: 6px 12px; font-size: 12px; font-weight: bold; border: none; }
        #FilterPill:checked { background-color: #6B1D35; color: #FFFFFF; }
        QTableWidget { background-color: #FFFFFF; border: none; gridline-color: #F3F4F6; font-size: 13px; }
        QHeaderView::section { background-color: #FFFFFF; color: #6B7280; font-weight: bold; font-size: 11px; padding: 8px; border: none; border-bottom: 1px solid #E5E7EB; }
        QTableWidget::item:selected { background-color: #F9EBEF; color: #6B1D35; }
    )");
}