#ifndef UBAHDURASIDIALOG_H
#define UBAHDURASIDIALOG_H

#include "DialogKartu.h"

#include <QDate>
#include <QString>

using namespace std;

class QDateEdit;
class QLabel;
class QPushButton;

class UbahDurasiDialog : public DialogKartu
{
    Q_OBJECT

public:
    UbahDurasiDialog(int idPinjam,
                     const QString &namaPeminjam,
                     const QString &namaBarang,
                     const QString &tanggalPinjam,
                     const QString &batasKembali,
                     QWidget *parent = nullptr);

    int selisihHari() const;
    QString tanggalBaru() const;

private slots:
    void onTanggalBerubah();

private:
    QDate batasLama;
    QDateEdit *dateBaru;
    QLabel *labelHasil;
    QPushButton *btnSimpan;
    QPushButton *btnBatal;
};

#endif
