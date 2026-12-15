#ifndef PEMINJAMANDIALOG_H
#define PEMINJAMANDIALOG_H

#include "DialogKartu.h"

#include <QList>
#include <QString>

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;

struct PilihanBarang
{
    int id;
    QString nama;
    QString kategori;
    int stokTersedia;
};

class PeminjamanDialog : public DialogKartu
{
    Q_OBJECT

public:
    explicit PeminjamanDialog(const QList<PilihanBarang> &daftarBarang,
                              QWidget *parent = nullptr);

    int idBarang() const;
    QString namaPeminjam() const;
    QString nim() const;
    int jumlah() const;
    QString tanggalPinjam() const;
    QString tanggalKembali() const;
    QString catatan() const;

private slots:
    void onBarangBerubah();
    void onSimpan();

private:
    QLineEdit *editNama;
    QLineEdit *editNim;
    QComboBox *comboBarang;
    QLabel *labelStok;
    QSpinBox *spinJumlah;
    QDateEdit *dateTglPinjam;
    QDateEdit *dateBatasKembali;
    QPlainTextEdit *editCatatan;
    QPushButton *btnSimpan;
    QPushButton *btnBatal;
};

#endif
