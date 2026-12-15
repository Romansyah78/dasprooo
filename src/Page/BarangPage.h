#ifndef BARANGPAGE_H
#define BARANGPAGE_H

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QTableWidget>
#include <vector>
#include<functional>
#include "../model/barang.h"

using namespace std;

class BarangPage : public QWidget
{
    Q_OBJECT
 public: 
    explicit BarangPage(std::vector<Barang> *daftarBarang, std :: function<void()> onDataChangedCallback, QWidget *parent = nullptr);
    void refreshTable();
private slots:
       void onTambahBarangClicked();
       void onSelectionChanged();

private:
     std::vector<Barang> *listBarang;
     std::function<void()> onDataChanged;
     QLineEdit *searchEdit;
    QLabel *lblBadge;
    QLabel *lblNamaBarang;
    QLabel *lblKetersediaan;
    QLabel *lblDeskripsi;
    QTableWidget *tabelBarang;
};
#endif
  