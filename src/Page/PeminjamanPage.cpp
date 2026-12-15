#include "PeminjamanPage.h"
#include "../ui-cpp/dialogs/PeminjamanDialog.h"
#include "../ui-cpp/dialogs/UbahDurasiDialog.h"
#include "../ui-cpp/dialogs/PengembalianDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QButtonGroup>
#include <QHeaderView>
#include <QMessageBox>
#include <QDate>

using namespace std;

PeminjamanPage::PeminjamanPage(std::vector<Barang> *daftarBarang,
                               std::vector<Peminjaman> *daftarPinjam,
                               std::function<void()> onDataChangedCallback,
                               QWidget *parent)
    : QWidget(parent), listBarang(daftarBarang), listPinjam(daftarPinjam), onDataChanged(onDataChangedCallback)
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(32, 28, 32, 28);
    layout->setSpacing(16);

    QLabel *title = new QLabel("Peminjaman");
    title->setObjectName("PageTitle");
    QLabel *sub = new QLabel("Catat peminjaman, pantau batas kembali, dan jaga stok tetap akurat.");
    sub->setObjectName("PageSub");
    layout->addWidget(title);
    layout->addWidget(sub);

    // Top Bar
    QHBoxLayout *topBar = new QHBoxLayout();
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("Cari peminjam atau barang...");
    searchEdit->setFixedWidth(400);
    searchEdit->setObjectName("SearchBox");

    QPushButton *btnCatat = new QPushButton("+  Catat Peminjaman");
    btnCatat->setObjectName("PrimaryBtn");

    topBar->addWidget(searchEdit);
    topBar->addStretch();
    topBar->addWidget(btnCatat);
    layout->addLayout(topBar);

    // Split View
    QHBoxLayout *split = new QHBoxLayout();
    split->setSpacing(18);

    // KIRI: Card Tabel
    QFrame *leftCard = new QFrame();
    leftCard->setObjectName("WhiteCard");
    QVBoxLayout *lLayout = new QVBoxLayout(leftCard);
    lLayout->setContentsMargins(20, 18, 20, 18);

    QHBoxLayout *hRow = new QHBoxLayout();
    QLabel *dpTitle = new QLabel("Daftar peminjaman");
    dpTitle->setStyleSheet("background: transparent; font-size: 15px; font-weight: bold; color: #1E1E1E;");
    lblJumlahTransaksi = new QLabel("0 transaksi");
    lblJumlahTransaksi->setStyleSheet("background: transparent; font-size: 12px; color: #6B7280;");
    hRow->addWidget(dpTitle);
    hRow->addStretch();
    hRow->addWidget(lblJumlahTransaksi);
    lLayout->addLayout(hRow);

    QHBoxLayout *fRow = new QHBoxLayout();
    btnSemua = new QPushButton("Semua 0");
    btnDipinjam = new QPushButton("Dipinjam 0");
    btnDikembalikan = new QPushButton("Dikembalikan 0");
    btnTerlambat = new QPushButton("Terlambat 0");

    QButtonGroup *fGroup = new QButtonGroup(this);
    QList<QPushButton*> pills = {btnSemua, btnDipinjam, btnDikembalikan, btnTerlambat};
    for (int i = 0; i < pills.size(); i++) {
        pills[i]->setObjectName("FilterPill");
        pills[i]->setCheckable(true);
        fGroup->addButton(pills[i], i);
        fRow->addWidget(pills[i]);
    }
    btnSemua->setChecked(true);
    fRow->addStretch();
    lLayout->addLayout(fRow);

    tabelPinjam = new QTableWidget();
    tabelPinjam->setColumnCount(8);
    tabelPinjam->setHorizontalHeaderLabels({"ID", "Peminjam", "NIM", "Barang", "Jml", "Batas kembali", "Status", "Catatan"});
    tabelPinjam->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelPinjam->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelPinjam->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelPinjam->verticalHeader()->setVisible(false);
    lLayout->addWidget(tabelPinjam);

    split->addWidget(leftCard, 2);

    // KANAN: Panel Detail Peminjaman
    QFrame *rightCard = new QFrame();
    rightCard->setObjectName("WhiteCard");
    QVBoxLayout *rLayout = new QVBoxLayout(rightCard);
    rLayout->setContentsMargins(0, 0, 0, 18);

    QFrame *detHeader = new QFrame();
    detHeader->setObjectName("DetailMaroonHeader");
    QVBoxLayout *dhLayout = new QVBoxLayout(detHeader);
    dhLayout->setContentsMargins(20, 18, 20, 18);

    QHBoxLayout *dhTop = new QHBoxLayout();
    lblDetHeader = new QLabel("DETAIL PEMINJAMAN / -");
    lblDetHeader->setStyleSheet("background: transparent; color: #E2B6C3; font-size: 10px; font-weight: bold;");
    lblDetStatus = new QLabel("-");
    lblDetStatus->setStyleSheet("background: #F5E6EA; color: #6B1D35; padding: 3px 10px; border-radius: 10px; font-size: 11px; font-weight: bold;");
    dhTop->addWidget(lblDetHeader);
    dhTop->addStretch();
    dhTop->addWidget(lblDetStatus);

    lblDetNama = new QLabel("Pilih Transaksi");
    lblDetNama->setStyleSheet("background: transparent; color: white; font-size: 18px; font-weight: bold;");

    dhLayout->addLayout(dhTop);
    dhLayout->addWidget(lblDetNama);
    rLayout->addWidget(detHeader);

    QGridLayout *grid = new QGridLayout();
    grid->setContentsMargins(20, 14, 20, 14);
    grid->setVerticalSpacing(12);

    lblDetBarang = new QLabel("-");
    lblDetJml = new QLabel("-");
    lblDetTglPinjam = new QLabel("-");
    lblDetBatas = new QLabel("-");
    lblDetTglKembali = new QLabel("-");
    lblDetCatatan = new QLabel("-");

    QString capStyle = "background: transparent; color: #6B7280; font-size: 11px;";
    QString valStyle = "background: transparent; color: #111827; font-size: 13px; font-weight: bold;";

    QLabel *c1 = new QLabel("Barang"); c1->setStyleSheet(capStyle);
    QLabel *c2 = new QLabel("Jumlah dipinjam"); c2->setStyleSheet(capStyle);
    QLabel *c3 = new QLabel("Tanggal pinjam"); c3->setStyleSheet(capStyle);
    QLabel *c4 = new QLabel("Batas pengembalian"); c4->setStyleSheet(capStyle);
    QLabel *c5 = new QLabel("Tanggal dikembalikan"); c5->setStyleSheet(capStyle);
    QLabel *c6 = new QLabel("Catatan"); c6->setStyleSheet(capStyle);

    for (auto l : {lblDetBarang, lblDetJml, lblDetTglPinjam, lblDetBatas, lblDetTglKembali, lblDetCatatan}) {
        l->setStyleSheet(valStyle);
    }

    grid->addWidget(c1, 0, 0); grid->addWidget(c2, 0, 1);
    grid->addWidget(lblDetBarang, 1, 0); grid->addWidget(lblDetJml, 1, 1);
    grid->addWidget(c3, 2, 0); grid->addWidget(c4, 2, 1);
    grid->addWidget(lblDetTglPinjam, 3, 0); grid->addWidget(lblDetBatas, 3, 1);
    grid->addWidget(c5, 4, 0, 1, 2);
    grid->addWidget(lblDetTglKembali, 5, 0, 1, 2);
    grid->addWidget(c6, 6, 0, 1, 2);
    grid->addWidget(lblDetCatatan, 7, 0, 1, 2);
    rLayout->addLayout(grid);
    rLayout->addStretch();

    QHBoxLayout *actRow = new QHBoxLayout();
    actRow->setContentsMargins(20, 0, 20, 0);
    btnUbahTanggal = new QPushButton("Ubah tanggal");
    btnUbahTanggal->setObjectName("SecondaryBtn");
    btnCatatPengembalian = new QPushButton("Catat pengembalian");
    btnCatatPengembalian->setObjectName("PrimaryBtn");
    btnUbahTanggal->setEnabled(false);
    btnCatatPengembalian->setEnabled(false);

    actRow->addWidget(btnUbahTanggal);
    actRow->addWidget(btnCatatPengembalian);
    rLayout->addLayout(actRow);

    split->addWidget(rightCard, 1);
    layout->addLayout(split);

    connect(btnCatat, &QPushButton::clicked, this, &PeminjamanPage::onCatatPeminjamanClicked);
    connect(btnUbahTanggal, &QPushButton::clicked, this, &PeminjamanPage::onUbahDurasiClicked);
    connect(btnCatatPengembalian, &QPushButton::clicked, this, &PeminjamanPage::onCatatPengembalianClicked);
    connect(searchEdit, &QLineEdit::textChanged, this, &PeminjamanPage::refreshTable);
    connect(fGroup, &QButtonGroup::idClicked, this, &PeminjamanPage::onFilterChanged);
    connect(tabelPinjam, &QTableWidget::itemSelectionChanged, this, &PeminjamanPage::onSelectionChanged);
}

QString PeminjamanPage::cariNamaBarang(int idBarang) const
{
    for (const auto &b : *listBarang) {
        if (b.id_barang == idBarang) return QString::fromStdString(b.nama_barang);
    }
    return "Barang Tidak Ditemukan";
}

bool PeminjamanPage::isTerlambat(const Peminjaman &p) const
{
    if (p.status != "Dipinjam") return false;
    QDate batas = QDate::fromString(QString::fromStdString(p.tanggal_kembali), "yyyy-MM-dd");
    return batas.isValid() && QDate::currentDate() > batas;
}

void PeminjamanPage::refreshTable()
{
    int semua = listPinjam->size(), dipinjam = 0, kembali = 0, terlambat = 0;
    for (const auto &p : *listPinjam) {
        if (p.status == "Dikembalikan") kembali++;
        else if (isTerlambat(p)) terlambat++;
        else dipinjam++;
    }

    btnSemua->setText("Semua " + QString::number(semua));
    btnDipinjam->setText("Dipinjam " + QString::number(dipinjam));
    btnDikembalikan->setText("Dikembalikan " + QString::number(kembali));
    btnTerlambat->setText("Terlambat " + QString::number(terlambat));
    lblJumlahTransaksi->setText(QString::number(semua) + " transaksi");

    QString q = searchEdit->text().trimmed();
    tabelPinjam->setRowCount(0);
    int r = 0;
    for (const auto &p : *listPinjam) {
        bool telat = isTerlambat(p);
        QString statusTampil = telat ? "Terlambat" : QString::fromStdString(p.status);

        if (currentFilter == 1 && statusTampil != "Dipinjam") continue;
        if (currentFilter == 2 && statusTampil != "Dikembalikan") continue;
        if (currentFilter == 3 && statusTampil != "Terlambat") continue;

        QString peminjam = QString::fromStdString(p.nama_peminjam);
        QString nim = QString::fromStdString(p.nim_peminjam);
        QString barang = cariNamaBarang(p.id_barang);
        if (!q.isEmpty() && !peminjam.contains(q, Qt::CaseInsensitive) &&
            !nim.contains(q, Qt::CaseInsensitive) && !barang.contains(q, Qt::CaseInsensitive)) continue;

        tabelPinjam->insertRow(r);
        tabelPinjam->setItem(r, 0, new QTableWidgetItem("#" + QString::number(p.id_peminjaman)));
        tabelPinjam->setItem(r, 1, new QTableWidgetItem(peminjam));
        tabelPinjam->setItem(r, 2, new QTableWidgetItem(nim));
        tabelPinjam->setItem(r, 3, new QTableWidgetItem(barang));
        tabelPinjam->setItem(r, 4, new QTableWidgetItem(QString::number(p.jumlah)));
        tabelPinjam->setItem(r, 5, new QTableWidgetItem(QString::fromStdString(p.tanggal_kembali)));
        tabelPinjam->setItem(r, 6, new QTableWidgetItem(statusTampil));
        tabelPinjam->setItem(r, 7, new QTableWidgetItem(QString::fromStdString(p.catatan)));
        r++;
    }
}

void PeminjamanPage::onFilterChanged(int id)
{
    currentFilter = id;
    refreshTable();
}

void PeminjamanPage::onSelectionChanged()
{
    int r = tabelPinjam->currentRow();
    if (r < 0) return;
    int idPinjam = tabelPinjam->item(r, 0)->text().remove("#").toInt();

    for (const auto &p : *listPinjam) {
        if (p.id_peminjaman == idPinjam) {
            QString statusTampil = isTerlambat(p) ? "Terlambat" : QString::fromStdString(p.status);
            lblDetHeader->setText("DETAIL PEMINJAMAN / #" + QString::number(p.id_peminjaman));
            lblDetNama->setText(QString::fromStdString(p.nama_peminjam));
            lblDetStatus->setText(statusTampil);
            lblDetBarang->setText(cariNamaBarang(p.id_barang));
            lblDetJml->setText(QString::number(p.jumlah) + " unit");
            lblDetTglPinjam->setText(QString::fromStdString(p.tanggal_pinjam));
            lblDetBatas->setText(QString::fromStdString(p.tanggal_kembali));
            lblDetTglKembali->setText(p.tanggal_dikembalikan == "-" ? "Belum dikembalikan" : QString::fromStdString(p.tanggal_dikembalikan));
            lblDetCatatan->setText(QString::fromStdString(p.catatan));

            bool aktif = (p.status == "Dipinjam");
            btnUbahTanggal->setEnabled(aktif);
            btnCatatPengembalian->setEnabled(aktif);
            break;
        }
    }
}

void PeminjamanPage::onCatatPeminjamanClicked()
{
    if (listBarang->empty()) {
        QMessageBox::warning(this, "Kosong", "Belum ada data barang inventaris!");
        return;
    }

    QList<PilihanBarang> opsi;
    for (const auto &b : *listBarang) {
        opsi.append({b.id_barang, QString::fromStdString(b.nama_barang), b.stok_tersedia});
    }

    PeminjamanDialog dlg(opsi, this);
    if (dlg.exec() == QDialog::Accepted) {
        int idB = dlg.idBarang();
        int jml = dlg.jumlah();

        for (auto &b : *listBarang) {
            if (b.id_barang == idB) {
                if (b.stok_tersedia < jml) {
                    QMessageBox::warning(this, "Stok Kurang",
                        QString("Stok tidak mencukupi (tersedia: %1)").arg(b.stok_tersedia));
                    return;
                }
                b.stok_tersedia -= jml;
                break;
            }
        }

        int maxId = 0;
        for (const auto &p : *listPinjam) {
            if (p.id_peminjaman > maxId) maxId = p.id_peminjaman;
        }

        Peminjaman baru;
        baru.id_peminjaman = maxId + 1;
        baru.id_barang = idB;
        baru.nama_peminjam = dlg.namaPeminjam().toStdString();
        baru.nim_peminjam = dlg.nim().toStdString();
        baru.jumlah = jml;
        baru.tanggal_pinjam = QDate::currentDate().toString("yyyy-MM-dd").toStdString();
        baru.tanggal_kembali = dlg.tanggalKembali().toStdString();
        baru.tanggal_dikembalikan = "-";
        baru.status = "Dipinjam";
        baru.catatan = dlg.catatan().toStdString();

        listPinjam->push_back(baru);
        refreshTable();
        if (onDataChanged) onDataChanged();
        QMessageBox::information(this, "Berhasil", "Transaksi peminjaman berhasil dicatat!");
    }
}

void PeminjamanPage::onUbahDurasiClicked()
{
    int r = tabelPinjam->currentRow();
    if (r < 0) return;
    int idPinjam = tabelPinjam->item(r, 0)->text().remove("#").toInt();

    for (auto &p : *listPinjam) {
        if (p.id_peminjaman == idPinjam && p.status == "Dipinjam") {
            UbahDurasiDialog dlg(p.id_peminjaman, QString::fromStdString(p.nama_peminjam),
                                 cariNamaBarang(p.id_barang), QString::fromStdString(p.tanggal_pinjam),
                                 QString::fromStdString(p.tanggal_kembali), this);
            if (dlg.exec() == QDialog::Accepted) {
                QDate batasLama = QDate::fromString(QString::fromStdString(p.tanggal_kembali), "yyyy-MM-dd");
                p.tanggal_kembali = batasLama.addDays(dlg.getSelisihHari()).toString("yyyy-MM-dd").toStdString();
                refreshTable();
                onSelectionChanged();
                if (onDataChanged) onDataChanged();
                QMessageBox::information(this, "Berhasil", "Tanggal pengembalian diperbarui!");
            }
            break;
        }
    }
}

void PeminjamanPage::onCatatPengembalianClicked()
{
    int r = tabelPinjam->currentRow();
    if (r < 0) return;
    int idPinjam = tabelPinjam->item(r, 0)->text().remove("#").toInt();

    for (auto &p : *listPinjam) {
        if (p.id_peminjaman == idPinjam && p.status == "Dipinjam") {
            int stokSekarang = 0;
            for (const auto &b : *listBarang) {
                if (b.id_barang == p.id_barang) stokSekarang = b.stok_tersedia;
            }

            PengembalianDialog dlg(p.id_peminjaman, QString::fromStdString(p.nama_peminjam),
                                   cariNamaBarang(p.id_barang), p.jumlah, stokSekarang, this);
            if (dlg.exec() == QDialog::Accepted) {
                for (auto &b : *listBarang) {
                    if (b.id_barang == p.id_barang) {
                        b.stok_tersedia += p.jumlah;
                        break;
                    }
                }
                p.status = "Dikembalikan";
                p.tanggal_dikembalikan = QDate::currentDate().toString("yyyy-MM-dd").toStdString();

                refreshTable();
                onSelectionChanged();
                if (onDataChanged) onDataChanged();
                QMessageBox::information(this, "Berhasil", "Pengembalian berhasil dicatat dan stok diperbarui!");
            }
            break;
        }
    }
}