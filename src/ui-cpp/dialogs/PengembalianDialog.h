#ifndef PENGEMBALIANDIALOG_H
#define PENGEMBALIANDIALOG_H

#include "DialogKartu.h"

#include <QString>

using namespace std;

class QPushButton;

class PengembalianDialog : public DialogKartu
{
    Q_OBJECT

public:
    PengembalianDialog(int idPinjam,
                       const QString &namaPeminjam,
                       const QString &namaBarang,
                       int jumlah,
                       int stokSekarang,
                       QWidget *parent = nullptr);

    int jumlahDikembalikan() const;
    QString tanggalDikembalikan() const;

private:
    int jumlahKembali;
    QString tanggalHariIni;
    QPushButton *btnYa;
    QPushButton *btnBatal;
};

#endif
