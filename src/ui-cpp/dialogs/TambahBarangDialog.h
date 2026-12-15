#ifndef TAMBAHBARANGDIALOG_H
#define TAMBAHBARANGDIALOG_H
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QTextEdit>
#include <QString>

using namespace std;

class TambahBarangDialog : public QDialog{
    Q_OBJECT
    public:
        explicit TambahBarangDialog(QWidget *parent = nullptr);
        QString getNamaBarang() const;
        int getJumlah() const;
        QString getCatatan() const;

    private:
        QLineEdit *inNama;
        QSpinBox *inJumlah;
        QTextEdit *inCatatan;

    
};

#endif