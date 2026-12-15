#include "UbahDurasiDialog.h"

#include <QDateEdit>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

using namespace std;

UbahDurasiDialog::UbahDurasiDialog(int idPinjam,
                                   const QString &namaPeminjam,
                                   const QString &namaBarang,
                                   const QString &tanggalPinjam,
                                   const QString &batasKembali,
                                   QWidget *parent)
    : DialogKartu("UBAH DURASI", "Ubah tanggal kembali", 28, 0, 640, parent)
{
    batasLama = QDate::fromString(batasKembali, "yyyy-MM-dd");
    if (!batasLama.isValid())
        batasLama = QDate::currentDate();

    QDate tglPinjam = QDate::fromString(tanggalPinjam, "yyyy-MM-dd");

    dateBaru = new QDateEdit(batasLama);
    dateBaru->setDisplayFormat("yyyy-MM-dd");
    dateBaru->setCalendarPopup(true);
    dateBaru->setFixedSize(321, 52);
    if (tglPinjam.isValid())
        dateBaru->setMinimumDate(tglPinjam);

    btnBatal = buatTombol("Batal", "btnBatal", false);
    btnSimpan = buatTombol("Simpan tanggal", "btnSimpan", true);

    tambahSubjudul(QString("#%1 %2 %3 %2 %4")
                       .arg(idPinjam)
                       .arg(QChar(0x2022))
                       .arg(namaPeminjam, namaBarang));

    QVBoxLayout *v = isi();
    v->addSpacing(26);

    QFrame *kotakInfo = buatKotak("kotakInfo");
    QHBoxLayout *info = new QHBoxLayout(kotakInfo);
    info->setContentsMargins(20, 15, 20, 15);
    info->setSpacing(0);

    QVBoxLayout *kolom1 = new QVBoxLayout;
    kolom1->setSpacing(6);
    kolom1->addWidget(buatLabel("Tanggal pinjam", "infoKecil"));
    kolom1->addWidget(buatLabel(tglPinjam.isValid() ? tglPinjam.toString("yyyy-MM-dd") : tanggalPinjam,
                                "infoNilai"));

    QVBoxLayout *kolom2 = new QVBoxLayout;
    kolom2->setSpacing(6);
    kolom2->addWidget(buatLabel("Batas saat ini", "infoKecil"));
    kolom2->addWidget(buatLabel(batasLama.toString("yyyy-MM-dd"), "infoNilai"));

    info->addLayout(kolom1);
    info->addSpacing(264);
    info->addLayout(kolom2);
    info->addStretch();
    v->addWidget(kotakInfo);
    v->addSpacing(32);

    v->addWidget(bidang("Masukkan Tanggal Perubahan", dateBaru), 0, Qt::AlignLeft);
    v->addSpacing(63);

    QFrame *kotakHasil = buatKotak("kotakHasil");
    QVBoxLayout *hasil = new QVBoxLayout(kotakHasil);
    hasil->setContentsMargins(20, 14, 20, 17);
    hasil->setSpacing(9);
    hasil->addWidget(buatLabel("Batas pengembalian baru", "hasilKecil"));
    labelHasil = buatLabel("", "hasilNilai");
    hasil->addWidget(labelHasil);
    v->addWidget(kotakHasil);

    v->addSpacing(74);
    tambahTombol(btnBatal, btnSimpan);

    connect(dateBaru, &QDateEdit::dateChanged, this, &UbahDurasiDialog::onTanggalBerubah);
    connect(btnSimpan, &QPushButton::clicked, this, &QDialog::accept);

    onTanggalBerubah();
}

void UbahDurasiDialog::onTanggalBerubah()
{
    labelHasil->setText(dateBaru->date().toString("yyyy-MM-dd"));
    btnSimpan->setEnabled(selisihHari() != 0);
}

int UbahDurasiDialog::selisihHari() const
{
    return static_cast<int>(batasLama.daysTo(dateBaru->date()));
}

QString UbahDurasiDialog::tanggalBaru() const
{
    return dateBaru->date().toString("yyyy-MM-dd");
}
