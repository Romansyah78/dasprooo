#ifndef BARANGPAGE_H
#define BARANGPAGE_H

#include <QWidget>
#include <QlineEdit>
#include <QComboBox>
#include <QLabel>
#include <QTableWidget>
#include <Vector>
#include<functional>
#include"../ui/DataModels.h

class BarangPage : public QWidget
{
    Q_OBJECT
 public: 
    explicit BarangPage(std::vector<Barang> *daftarBarang, std :: function<void()> onDataChangedCallback, QWidget *parent = nullptr);
    void refreshTable();
private slots:
       void onTambahBarangClicked();
       void onSalectionChanged();

private:
     std::vector<Barang> *listBarang;
     std::function<void()> onDataChanged;
     QLineEdit *searchEdit;
    QComboBox *filterKategori;
    QLabel *lblBadge;
    QLabel *lblNamaBarang;
    QLabel *lblKetersediaan;
    QLabel *lblDeskripsi;
    QTableWidget *tabelBarang;
};
#endif
  