#include "TambahBarangDialog.h"
#include <QVBoxLayout>
#include <QHBoxlayout>
#include <QPushButton>
#Include <QMassageBox>

TambahBarangDialog::TambahBarangDialog(QWidget *parent) : QDialog(parent){
    setWindowTitle ( "Tambah Barang Baru");
    setFixedWidth(400);
    setStyleSheet("background-color: #FFFFFF; color: #1F2937;");

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(10);

    QLabel *title = new QLabel("Tambah barang");
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #111827;");
    layout->addWidget(title);

    inNama = new QLineEdit();
    inNama->setPlaceholderText("Masukkan nama barang");

    cbKategori = new QComboBox();
    cbKategori->addItems({"Elektronik", "Perabot", "Perlengkapan", "Lainnya"});

    inJumlah = new QSpinBox();
    inJumlah->setRange(1, 999);
    inJumlah->setValue(1);

    inCatatan = new QTextEdit();
    inCatatan->setPlaceholderText ("Tambahkan deskripsi / catatan barang (opsional)");
    inCatatan->setFixedHeight(70);

    layout->addWidget(new QLabel("Nama barang"));
    layout->addWidget(inNama);
    layout->addWidget(new QLabel("Kategori"));
    layout->addWidget(cbKategori);
    layout->addWidget(new QLabel("Jumlah stok"));
    layout->addWidget(inJumlah);
    layout->addWidget(new QLabel("Catatan (opsional)"));
    layout->addWidget(inCatatan);

    QHBoxLayout *btnRow = new QHBoxLayout();
    QPushButton *btnBatal = new QPushButton("Batal");
    btnBatal->setObjectName("SecondaryBtn");
    QPushButton *btnSimpan = new QPushButton("Simpan barang");
    btnSimpan->setObjectName("PrimaryBtn");
    btnRow->addWidget(btnBatal);
    btnRow->addWidget(btnSimpan);
    layout->addSpacing(8);
    layout->addLayout(btnRow);

    connect(btnBatal, &QPushButton::clicked, this, &QDialog::reject);
    connect(btnSimpan, &QPushButton::clicked, [this]() {
        if (inNama->text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Validasi", "Nama barang tidak boleh kosong!");
            return;
        }
        accept();
    });
}

QString TambahBarangDialog::getNamaBarang() const { return inNama->text().trimmed(); }
QString TambahBarangDialog::getKategori() const { return cbKategori->currentText(); }
int TambahBarangDialog::getJumlah() const { return inJumlah->value(); }
QString TambahBarangDialog::getCatatan() const {
    QString c = inCatatan->toPlainText().trimmed();
    c.replace(",", ";"); 
    return c.isEmpty() ? "-" : c;
}