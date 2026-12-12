#include "BarangPage.h"
#include"../dialogs/TambahBarangDialog.h
#include <QVBoxlayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QPushButton>
#include <QHeaderView>
#include <QMesssageBox>

BarangPage::BarangPage(std::vector<Barang> *daftarBarang,
                       std::function<void()> onDataChangedCallback,
                       QWidget *parent)
    : QWidget(parent), listBarang(daftarBarang), onDataChanged(onDataChangedCallback)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 28, 32, 28);
    layout->setSpacing(16);

    QLabel *kicker = new QLabel("RUANG KELOLA ASET");
    kicker->setObjectName("KickerLabel");
    QLabel *title = new QLabel("Barang");
    title->setObjectName("PageTitle");
    QLabel *sub = new QLabel("Kelola barang dan ketersediaan stok inventaris");
    sub->setObjectName("PageSub");

    layout->addWidget(kicker);
    layout->addWidget(title);
    layout->addWidget(sub);

    // Top Bar: Search + Filter Kategori + Tambah Barang
    QHBoxLayout *topBar = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Cari Barang...");
    searchEdit->setFixedWidth(300);
    searchEdit->setObjectName("SearchBox");

    filterKategori = new QComboBox();
    filterKategori->addItems({"Semua Kategori", "Elektronik", "Perabot", "Perlengkapan", "Lainnya"});
    filterKategori->setFixedWidth(160);

    QPushButton *btnTambah = new QPushButton("+  Tambah Barang");
    btnTambah->setObjectName("PrimaryBtn");

    topBar->addWidget(searchEdit);
    topBar->addWidget(filterKategori);
    topBar->addStretch();
    topBar->addWidget(btnTambah);
    layout->addLayout(topBar);

    // Maroon Detail Banner
    QFrame *banner = new QFrame();
    banner->setObjectName("MaroonBanner");
    QHBoxLayout *bLayout = new QHBoxLayout(banner);
    bLayout->setContentsMargins(24, 20, 24, 20);

    QVBoxLayout *bLeft = new QVBoxLayout();
    QLabel *bInfo = new QLabel("INFORMASI BARANG");
    bInfo->setStyleSheet("background: transparent; color: #E2B6C3; font-size: 10px; font-weight: bold; letter-spacing: 1px;");
    QLabel *bTitle = new QLabel("Detail Barang");
    bTitle->setStyleSheet("background: transparent; color: white; font-size: 18px; font-weight: bold;");
    lblDeskripsi = new QLabel("Pilih barang pada tabel di bawah untuk melihat informasi lengkapnya.");
    lblDeskripsi->setStyleSheet("background: transparent; color: #F3D9E0; font-size: 12px;");
    lblBadge = new QLabel("Belum dipilih");
    lblBadge->setStyleSheet("background: rgba(255,255,255,0.18); color: white; padding: 4px 12px; border-radius: 10px; font-size: 11px;");
    lblBadge->setFixedWidth(150);
    lblBadge->setAlignment(Qt::AlignCenter);

    bLeft->addWidget(bInfo);
    bLeft->addWidget(bTitle);
    bLeft->addWidget(lblDeskripsi);
    bLeft->addSpacing(6);
    bLeft->addWidget(lblBadge);

    QVBoxLayout *bRight = new QVBoxLayout();
    QLabel *capNm = new QLabel("Nama barang");
    capNm->setStyleSheet("background: transparent; color: #E2B6C3; font-size: 11px;");
    lblNamaBarang = new QLabel("—");
    lblNamaBarang->setStyleSheet("background: transparent; color: white; font-size: 15px; font-weight: bold;");

    QLabel *capKt = new QLabel("Ketersediaan");
    capKt->setStyleSheet("background: transparent; color: #E2B6C3; font-size: 11px;");
    lblKetersediaan = new QLabel("—");
    lblKetersediaan->setStyleSheet("background: transparent; color: white; font-size: 15px; font-weight: bold;");

    bRight->addWidget(capNm);
    bRight->addWidget(lblNamaBarang);
    bRight->addSpacing(8);
    bRight->addWidget(capKt);
    bRight->addWidget(lblKetersediaan);

    bLayout->addLayout(bLeft, 3);
    bLayout->addLayout(bRight, 2);
    layout->addWidget(banner);

    // Card Tabel Barang
    QFrame *card = new QFrame();
    card->setObjectName("WhiteCard");
    QVBoxLayout *cLayout = new QVBoxLayout(card);
    cLayout->setContentsMargins(20, 18, 20, 18);

    QLabel *cTitle = new QLabel("Daftar Barang");
    cTitle->setStyleSheet("background: transparent; font-size: 15px; font-weight: bold; color: #1E1E1E;");
    QLabel *cSub = new QLabel("Semua barang yang Anda kelola");
    cSub->setStyleSheet("background: transparent; font-size: 12px; color: #6B7280;");

    tabelBarang = new QTableWidget();
    tabelBarang->setColumnCount(6);
    tabelBarang->setHorizontalHeaderLabels({"ID", "Nama Barang", "Kategori", "Total Stok", "Tersedia", "Catatan"});
    tabelBarang->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelBarang->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelBarang->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelBarang->verticalHeader()->setVisible(false);

    cLayout->addWidget(cTitle);
    cLayout->addWidget(cSub);
    cLayout->addSpacing(10);
    cLayout->addWidget(tabelBarang);
    layout->addWidget(card);

    connect(btnTambah, &QPushButton::clicked, this, &BarangPage::onTambahBarangClicked);
    connect(searchEdit, &QLineEdit::textChanged, this, &BarangPage::refreshTable);
    connect(filterKategori, &QComboBox::currentTextChanged, this, &BarangPage::refreshTable);
    connect(tabelBarang, &QTableWidget::itemSelectionChanged, this, &BarangPage::onSelectionChanged);
}

void BarangPage::refreshTable()
{
    QString q = searchEdit->text().trimmed();
    QString kat = filterKategori->currentText();

    tabelBarang->setRowCount(0);
    int r = 0;
    for (const auto &b : *listBarang) {
        QString nama = QString::fromStdString(b.nama_barang);
        QString kategori = QString::fromStdString(b.kategori);
        if (!q.isEmpty() && !nama.contains(q, Qt::CaseInsensitive)) continue;
        if (kat != "Semua Kategori" && kategori != kat) continue;

        tabelBarang->insertRow(r);
        tabelBarang->setItem(r, 0, new QTableWidgetItem(QString::number(b.id_barang)));
        tabelBarang->setItem(r, 1, new QTableWidgetItem(nama));
        tabelBarang->setItem(r, 2, new QTableWidgetItem(kategori));
        tabelBarang->setItem(r, 3, new QTableWidgetItem(QString::number(b.stok_total) + " unit"));
        tabelBarang->setItem(r, 4, new QTableWidgetItem(QString::number(b.stok_tersedia) + " unit"));
        tabelBarang->setItem(r, 5, new QTableWidgetItem(QString::fromStdString(b.catatan)));
        r++;
    }
}

void BarangPage::onTambahBarangClicked()
{
    TambahBarangDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        int maxId = 0;
        for (const auto &b : *listBarang) {
            if (b.id_barang > maxId) maxId = b.id_barang;
        }
        Barang baru;
        baru.id_barang = maxId + 1;
        baru.nama_barang = dlg.getNamaBarang().toStdString();
        baru.kategori = dlg.getKategori().toStdString();
        baru.stok_total = dlg.getJumlah();
        baru.stok_tersedia = dlg.getJumlah();
        baru.catatan = dlg.getCatatan().toStdString();

        listBarang->push_back(baru);
        refreshTable();
        if (onDataChanged) onDataChanged();
        QMessageBox::information(this, "Berhasil", "Barang baru berhasil ditambahkan!");
    }
}

void BarangPage::onSelectionChanged()
{
    int r = tabelBarang->currentRow();
    if (r < 0) return;
    int id = tabelBarang->item(r, 0)->text().toInt();
    for (const auto &b : *listBarang) {
        if (b.id_barang == id) {
            lblBadge->setText(QString("ID-%1 • %2").arg(b.id_barang).arg(QString::fromStdString(b.kategori)));
            lblNamaBarang->setText(QString::fromStdString(b.nama_barang));
            lblKetersediaan->setText(QString("%1 / %2 unit").arg(b.stok_tersedia).arg(b.stok_total));
            lblDeskripsi->setText("Catatan: " + QString::fromStdString(b.catatan));
            break;
        }
    }
}