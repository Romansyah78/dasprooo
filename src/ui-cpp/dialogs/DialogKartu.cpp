#include "DialogKartu.h"

#include <QColor>
#include <QDir>
#include <QFont>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPalette>
#include <QPixmap>
#include <QPolygonF>
#include <QPushButton>
#include <QVBoxLayout>

using namespace std;

namespace {

const char *gaya = R"(
QFrame#kartu {
    background: #fffcfb;
    border: 1px solid #e8dadd;
    border-radius: 24px;
}
QLabel { color: #765261; font-family: "Montserrat"; font-size: 14px; font-weight: 500; }
QLabel#eyebrow { color: #a07889; font-size: 12px; font-weight: 600; }
QLabel#judul { color: #482035; font-weight: 600; }
QLabel#subjudul { color: #957582; font-size: 15px; font-weight: 400; }
QLabel[peran="stok"] { color: #85596c; font-size: 13px; }
QLabel[peran="petunjuk"] { color: #9a7a88; font-size: 12px; font-weight: 400; }
QLabel[peran="infoKecil"] { color: #956b7c; font-size: 12px; font-weight: 400; }
QLabel[peran="infoNilai"] { color: #653349; font-size: 17px; font-weight: 600; }
QLabel[peran="hasilKecil"] { color: #956b7c; font-size: 13px; font-weight: 400; }
QLabel[peran="hasilNilai"] { color: #72233e; font-size: 24px; font-weight: 600; }
QLabel[peran="ringkasMeta"] { color: #956b7c; font-size: 14px; font-weight: 500; }
QLabel[peran="ringkasNama"] { color: #653349; font-size: 24px; font-weight: 600; }
QLabel[peran="ringkasLabel"] { color: #956b7c; font-size: 14px; font-weight: 400; }
QLabel[peran="ringkasNilai"] { color: #653349; font-size: 18px; font-weight: 600; }
QLabel[peran="baris"] { color: #947382; font-size: 14px; font-weight: 400; }
QLabel[peran="barisNilai"] { color: #653349; font-size: 17px; font-weight: 600; }

QPushButton#tutup { background: transparent; border: none; color: #9d7c89; font-size: 28px; }
QPushButton#tutup:hover { color: #72233e; }

QFrame#kotakInfo { background: #f6ebf0; border: none; border-radius: 14px; }
QFrame#kotakHasil { background: #f9f4f6; border: none; border-radius: 14px; }

QLineEdit, QPlainTextEdit, QDateEdit, QComboBox, QSpinBox {
    background: #ffffff;
    border: 1px solid #e8dadd;
    border-radius: 12px;
    padding: 0px 15px;
    color: #5d394a;
    font-family: "Montserrat";
    font-size: 15px;
    selection-background-color: #e8c9d4;
    selection-color: #482035;
}
QPlainTextEdit { padding: 12px 15px; }
QLineEdit:focus, QPlainTextEdit:focus, QDateEdit:focus, QComboBox:focus, QSpinBox:focus {
    border: 1px solid #72233e;
}
QDateEdit:disabled, QLineEdit:disabled {
    background: #f6f0f2;
    color: #927582;
}
QComboBox::drop-down, QDateEdit::drop-down { border: none; width: 40px; }
QComboBox::down-arrow, QDateEdit::down-arrow { width: 12px; height: 8px; }
QComboBox QAbstractItemView {
    background: #ffffff;
    border: 1px solid #e8dadd;
    color: #5d394a;
    selection-background-color: #f6ebf0;
    selection-color: #482035;
    outline: 0;
}

QPushButton[peran="biasa"], QPushButton[peran="utama"] {
    border-radius: 12px;
    font-family: "Montserrat";
    font-size: 15px;
    font-weight: 600;
}
QPushButton[peran="biasa"] { background: #ffffff; border: 1px solid #e8dadd; color: #72233e; }
QPushButton[peran="biasa"]:hover { background: #fbf3f6; }
QPushButton[peran="utama"] { background: #72233e; border: none; color: #fff8f5; }
QPushButton[peran="utama"]:hover { background: #82294a; }
QPushButton[peran="utama"]:disabled { background: #cdb0bb; }
)";

QString berkasPanah()
{
    static QString path;
    if (!path.isEmpty())
        return path;

    QPixmap pm(12, 8);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor("#9d7c89"));
    QPolygonF segitiga;
    segitiga << QPointF(1, 1) << QPointF(11, 1) << QPointF(6, 7);
    p.drawPolygon(segitiga);
    p.end();

    path = QDir::temp().filePath("logistrack_panah.png");
    pm.save(path);
    return path;
}

}

DialogKartu::DialogKartu(const QString &eyebrow,
                         const QString &judul,
                         int ukuranJudul,
                         int spasiEyebrow,
                         int lebarKartu,
                         QWidget *parent)
    : QDialog(parent), menggeser(false)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setModal(true);
    setStyleSheet(QString::fromUtf8(gaya)
                  + QString("QComboBox::down-arrow, QDateEdit::down-arrow { image: url(\"%1\"); }")
                        .arg(berkasPanah()));

    QPalette pal = palette();
    pal.setColor(QPalette::PlaceholderText, QColor("#b69aa6"));
    setPalette(pal);

    const int ruangBayangan = 28;
    QFrame *kartu = new QFrame;
    kartu->setObjectName("kartu");
    kartu->setFixedWidth(lebarKartu);

    QGraphicsDropShadowEffect *bayangan = new QGraphicsDropShadowEffect(kartu);
    bayangan->setBlurRadius(40);
    bayangan->setOffset(0, 14);
    bayangan->setColor(QColor(80, 27, 44, 56));
    kartu->setGraphicsEffect(bayangan);

    QVBoxLayout *luar = new QVBoxLayout(this);
    luar->setContentsMargins(ruangBayangan, ruangBayangan - 8, ruangBayangan, ruangBayangan + 14);
    luar->addWidget(kartu);

    layoutIsi = new QVBoxLayout(kartu);
    layoutIsi->setContentsMargins(40, 32, 40, 32);
    layoutIsi->setSpacing(0);

    QLabel *labelEyebrow = new QLabel(eyebrow);
    labelEyebrow->setObjectName("eyebrow");
    QFont fEyebrow = labelEyebrow->font();
    fEyebrow.setLetterSpacing(QFont::AbsoluteSpacing, spasiEyebrow);
    labelEyebrow->setFont(fEyebrow);

    QPushButton *tutup = new QPushButton(QString(QChar(0x00D7)));
    tutup->setObjectName("tutup");
    tutup->setCursor(Qt::PointingHandCursor);
    tutup->setFlat(true);
    tutup->setFixedSize(32, 32);
    connect(tutup, &QPushButton::clicked, this, &QDialog::reject);

    QHBoxLayout *atas = new QHBoxLayout;
    atas->setContentsMargins(0, 0, 0, 0);
    atas->addWidget(labelEyebrow, 0, Qt::AlignTop);
    atas->addStretch();
    atas->addWidget(tutup, 0, Qt::AlignTop);
    layoutIsi->addLayout(atas);
    layoutIsi->addSpacing(2);

    QLabel *labelJudul = new QLabel(judul);
    labelJudul->setObjectName("judul");
    labelJudul->setStyleSheet(QString("font-size: %1px;").arg(ukuranJudul));
    layoutIsi->addWidget(labelJudul);
}

QVBoxLayout *DialogKartu::isi() const
{
    return layoutIsi;
}

void DialogKartu::tambahSubjudul(const QString &teks)
{
    QLabel *l = new QLabel(teks);
    l->setObjectName("subjudul");
    layoutIsi->addSpacing(6);
    layoutIsi->addWidget(l);
}

QLabel *DialogKartu::buatLabel(const QString &teks, const char *peran)
{
    QLabel *l = new QLabel(teks);
    l->setProperty("peran", peran);
    return l;
}

QWidget *DialogKartu::bidang(const QString &teks, QWidget *kontrol)
{
    QWidget *w = new QWidget;
    QVBoxLayout *v = new QVBoxLayout(w);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(9);
    v->addWidget(new QLabel(teks));
    v->addWidget(kontrol);
    return w;
}

QFrame *DialogKartu::buatKotak(const char *nama)
{
    QFrame *f = new QFrame;
    f->setObjectName(nama);
    return f;
}

QPushButton *DialogKartu::buatTombol(const QString &teks, const char *nama, bool utama)
{
    QPushButton *b = new QPushButton(teks);
    b->setObjectName(nama);
    b->setProperty("peran", utama ? "utama" : "biasa");
    b->setFixedHeight(52);
    b->setCursor(Qt::PointingHandCursor);

    if (utama) {
        QGraphicsDropShadowEffect *e = new QGraphicsDropShadowEffect(b);
        e->setBlurRadius(16);
        e->setOffset(0, 5);
        e->setColor(QColor(80, 27, 44, 56));
        b->setGraphicsEffect(e);
    }
    return b;
}

void DialogKartu::tambahTombol(QPushButton *batal, QPushButton *utama)
{
    batal->setFixedWidth(170);
    batal->setDefault(false);
    utama->setDefault(true);
    connect(batal, &QPushButton::clicked, this, &QDialog::reject);

    QHBoxLayout *h = new QHBoxLayout;
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(16);
    h->addWidget(batal);
    h->addWidget(utama, 1);
    layoutIsi->addLayout(h);
}

void DialogKartu::mousePressEvent(QMouseEvent *e)
{
    if (e->button() == Qt::LeftButton) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        selisihGeser = e->globalPosition().toPoint() - frameGeometry().topLeft();
#else
        selisihGeser = e->globalPos() - frameGeometry().topLeft();
#endif
        menggeser = true;
    }
    QDialog::mousePressEvent(e);
}

void DialogKartu::mouseMoveEvent(QMouseEvent *e)
{
    if (menggeser && (e->buttons() & Qt::LeftButton)) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        move(e->globalPosition().toPoint() - selisihGeser);
#else
        move(e->globalPos() - selisihGeser);
#endif
    }
    QDialog::mouseMoveEvent(e);
}

void DialogKartu::mouseReleaseEvent(QMouseEvent *e)
{
    menggeser = false;
    QDialog::mouseReleaseEvent(e);
}
