#include "PengembalianDialog.h"

#include <QDate>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

using namespace std;

namespace {

QHBoxLayout *barisInfo(QLabel *kiri, QLabel *kanan)
{
    QHBoxLayout *h = new QHBoxLayout;
    h->setContentsMargins(0, 0, 0, 0);
    h->addWidget(kiri);
    h->addStretch();
    h->addWidget(kanan);
    return h;
}

}

PengembalianDialog::PengembalianDialog(int idPinjam,
                                       const QString &namaPeminjam,
                                       const QString &namaBarang,
                                       int jumlah,
                                       int stokSekarang,
                                       QWidget *parent)
    : DialogKartu("CATAT PENGEMBALIAN", "Catatan Pengembalian", 28, 0, 640, parent),
      jumlahKembali(jumlah),
      tanggalHariIni(QDate::currentDate().toString("yyyy-MM-dd"))
{
    btnBatal = buatTombol("Batal", "btnBatal", false);
    btnYa = buatTombol("Ya, catat pengembalian", "btnYa", true);

    QVBoxLayout *v = isi();
    v->addSpacing(74);

    QFrame *ringkasan = buatKotak("kotakInfo");
    QVBoxLayout *r = new QVBoxLayout(ringkasan);
    r->setContentsMargins(22, 20, 22, 24);
    r->setSpacing(0);
    r->addWidget(buatLabel(QString("#%1 %2 %3").arg(idPinjam).arg(QChar(0x2022)).arg(namaPeminjam),
                           "ringkasMeta"));
    r->addSpacing(13);
    r->addWidget(buatLabel(namaBarang, "ringkasNama"));
    r->addSpacing(22);
    r->addLayout(barisInfo(buatLabel("Jumlah dikembalikan", "ringkasLabel"),
                           buatLabel(QString("%1 unit").arg(jumlah), "ringkasNilai")));
    v->addWidget(ringkasan);
    v->addSpacing(31);

    v->addLayout(barisInfo(buatLabel("Tanggal dikembalikan:", "baris"),
                           buatLabel(tanggalHariIni, "barisNilai")));
    v->addSpacing(28);
    v->addLayout(barisInfo(buatLabel("Status:", "baris"),
                           buatLabel("Dikembalikan", "barisNilai")));
    v->addSpacing(28);
    v->addLayout(barisInfo(buatLabel(QString("Stok %1:").arg(namaBarang), "baris"),
                           buatLabel(QString("%1 %2 %3 unit")
                                         .arg(stokSekarang)
                                         .arg(QChar(0x2192))
                                         .arg(stokSekarang + jumlah),
                                     "barisNilai")));

    v->addSpacing(103);
    tambahTombol(btnBatal, btnYa);

    connect(btnYa, &QPushButton::clicked, this, &QDialog::accept);
}

int PengembalianDialog::jumlahDikembalikan() const
{
    return jumlahKembali;
}

QString PengembalianDialog::tanggalDikembalikan() const
{
    return tanggalHariIni;
}
