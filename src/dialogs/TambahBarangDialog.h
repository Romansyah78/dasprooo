#ifndef TAMBAHBARANGDIALOG_H
#define TAMBAHBARANGDIALOG_H
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QTextEdit>
#include <QString>

class TambahBarangDialog : public QDialog{
    Q_OBJECT
    public:
        explicit TambahBarangDialog(QWidget *parent = nullptr);
        ~TambahBarangDialog();

        QString getNamaBarang() const;
        QString getKategori() const;
        int getJumlah() const;
        QString getCatatan() const;

    private:
        QLineEdit *inNama;
        QComboBox *cbkategori;
        QSpinBox *inJumlah;
        QTextEdit *inCatatan;

    
};

#endif