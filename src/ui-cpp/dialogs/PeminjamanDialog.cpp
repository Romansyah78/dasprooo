#include "PeminjamanDialog.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

using namespace std;

namespace {

const int peranStok = Qt::UserRole + 1;

QString bersihkan(QString teks)
{
    teks.replace(QLatin1Char(','), QLatin1Char(';'));
    teks.replace(QLatin1Char('\n'), QLatin1Char(' '));
    teks.replace(QLatin1Char('\r'), QLatin1Char(' '));
    return teks.trimmed();
}

}

PeminjamanDialog::PeminjamanDialog(const QList<PilihanBarang> &daftarBarang, QWidget *parent)
    : DialogKartu("PEMINJAMAN BARU", "Catat peminjaman", 30, 2, 760, parent)
{
    editNama = new QLineEdit;
    editNama->setPlaceholderText("Nama lengkap peminjam");
    editNama->setFixedHeight(52);

    editNim = new QLineEdit;
    editNim->setPlaceholderText("Masukkan NIM mahasiswa");
    editNim->setFixedHeight(52);

    comboBarang = new QComboBox;
    comboBarang->setFixedHeight(52);
    for (const PilihanBarang &b : daftarBarang) {
        comboBarang->addItem(b.nama, b.id);
        comboBarang->setItemData(comboBarang->count() - 1, b.stokTersedia, peranStok);
    }

    labelStok = buatLabel("", "stok");
    labelStok->setIndent(5);

    spinJumlah = new QSpinBox;
    spinJumlah->setButtonSymbols(QAbstractSpinBox::NoButtons);
    spinJumlah->setFixedSize(210, 52);

    dateTglPinjam = new QDateEdit(QDate::currentDate());
    dateTglPinjam->setDisplayFormat("yyyy-MM-dd");
    dateTglPinjam->setButtonSymbols(QAbstractSpinBox::NoButtons);
    dateTglPinjam->setEnabled(false);
    dateTglPinjam->setFixedHeight(52);

    dateBatasKembali = new QDateEdit(QDate::currentDate().addDays(1));
    dateBatasKembali->setDisplayFormat("yyyy-MM-dd");
    dateBatasKembali->setCalendarPopup(true);
    dateBatasKembali->setMinimumDate(QDate::currentDate());
    dateBatasKembali->setFixedHeight(52);

    editCatatan = new QPlainTextEdit;
    editCatatan->setPlaceholderText("Tambahkan catatan peminjaman");
    editCatatan->setFixedHeight(78);

    btnBatal = buatTombol("Batal", "btnBatal", false);
    btnSimpan = buatTombol("Simpan peminjaman", "btnSimpan", true);

    QVBoxLayout *v = isi();
    v->addSpacing(61);
    v->addWidget(bidang("Nama peminjam", editNama));
    v->addSpacing(24);
    v->addWidget(bidang("NIM", editNim));
    v->addSpacing(24);
    v->addWidget(bidang("Barang inventaris", comboBarang));
    v->addSpacing(9);
    v->addWidget(labelStok);
    v->addSpacing(26);

    QHBoxLayout *baris = new QHBoxLayout;
    baris->setContentsMargins(0, 0, 0, 0);
    baris->setSpacing(24);
    baris->addWidget(bidang("Jumlah unit", spinJumlah), 0, Qt::AlignTop);
    baris->addWidget(bidang("Tanggal pinjam", dateTglPinjam), 1, Qt::AlignTop);
    v->addLayout(baris);
    v->addSpacing(24);

    v->addWidget(bidang("Batas pengembalian", dateBatasKembali));
    v->addSpacing(10);
    v->addWidget(buatLabel("Tidak boleh sebelum tanggal pinjam.", "petunjuk"));
    v->addSpacing(24);
    v->addWidget(bidang("Catatan (opsional)", editCatatan));
    v->addSpacing(59);
    tambahTombol(btnBatal, btnSimpan);

    connect(comboBarang, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &PeminjamanDialog::onBarangBerubah);
    connect(btnSimpan, &QPushButton::clicked, this, &PeminjamanDialog::onSimpan);

    onBarangBerubah();
}

void PeminjamanDialog::onBarangBerubah()
{
    int stok = comboBarang->currentData(peranStok).toInt();

    spinJumlah->setRange(stok > 0 ? 1 : 0, stok);
    spinJumlah->setValue(stok > 0 ? 1 : 0);
    labelStok->setText(QString("Stok tersedia: %1 unit").arg(stok));
    btnSimpan->setEnabled(stok > 0);
}

void PeminjamanDialog::onSimpan()
{
    if (comboBarang->currentIndex() < 0) {
        QMessageBox::warning(this, "Peringatan", "Pilih barang terlebih dahulu.");
        return;
    }

    if (editNama->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Peringatan", "Nama peminjam tidak boleh kosong.");
        editNama->setFocus();
        return;
    }

    if (editNim->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Peringatan", "NIM peminjam wajib diisi.");
        editNim->setFocus();
        return;
    }

    int stok = comboBarang->currentData(peranStok).toInt();
    if (spinJumlah->value() < 1 || spinJumlah->value() > stok) {
        QMessageBox::warning(this, "Peringatan",
                             QString("Stok tidak mencukupi (tersedia: %1).").arg(stok));
        return;
    }

    if (dateBatasKembali->date() < dateTglPinjam->date()) {
        QMessageBox::warning(this, "Peringatan",
                             "Tanggal pengembalian tidak boleh sebelum tanggal pinjam.");
        return;
    }

    accept();
}

int PeminjamanDialog::idBarang() const
{
    return comboBarang->currentData().toInt();
}

QString PeminjamanDialog::namaPeminjam() const
{
    return bersihkan(editNama->text());
}

QString PeminjamanDialog::nim() const
{
    return bersihkan(editNim->text());
}

int PeminjamanDialog::jumlah() const
{
    return spinJumlah->value();
}

QString PeminjamanDialog::tanggalPinjam() const
{
    return dateTglPinjam->date().toString("yyyy-MM-dd");
}

QString PeminjamanDialog::tanggalKembali() const
{
    return dateBatasKembali->date().toString("yyyy-MM-dd");
}

QString PeminjamanDialog::catatan() const
{
    QString teks = bersihkan(editCatatan->toPlainText());
    return teks.isEmpty() ? QString("-") : teks;
}
