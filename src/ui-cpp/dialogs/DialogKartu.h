#ifndef DIALOGKARTU_H
#define DIALOGKARTU_H

#include <QDialog>
#include <QPoint>
#include <QString>

using namespace std;

class QFrame;
class QLabel;
class QMouseEvent;
class QPushButton;
class QVBoxLayout;

class DialogKartu : public QDialog
{
    Q_OBJECT

public:
    DialogKartu(const QString &eyebrow,
                const QString &judul,
                int ukuranJudul,
                int spasiEyebrow,
                int lebarKartu,
                QWidget *parent = nullptr);

protected:
    QVBoxLayout *isi() const;
    void tambahSubjudul(const QString &teks);
    QLabel *buatLabel(const QString &teks, const char *peran);
    QWidget *bidang(const QString &teks, QWidget *kontrol);
    QFrame *buatKotak(const char *nama);
    QPushButton *buatTombol(const QString &teks, const char *nama, bool utama);
    void tambahTombol(QPushButton *batal, QPushButton *utama);

    void mousePressEvent(QMouseEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mouseReleaseEvent(QMouseEvent *e) override;

private:
    QVBoxLayout *layoutIsi;
    QPoint selisihGeser;
    bool menggeser;
};

#endif
