QT += widgets

CONFIG += c++17
TEMPLATE = app
TARGET = LogisTrack

INCLUDEPATH += src

SOURCES += \
    src/main.cpp \
    src/ui-cpp/Page/BarangPage.cpp \
    src/ui-cpp/Page/PeminjamanPage.cpp \
    src/main-func/BorrowingService.cpp \
    src/main-func/DateService.cpp \
    src/main-func/InventoryService.cpp \
    src/read-data/readCsv.cpp \
    src/ui-cpp/dialogs/DialogKartu.cpp \
    src/ui-cpp/dialogs/PeminjamanDialog.cpp \
    src/ui-cpp/dialogs/PengembalianDialog.cpp \
    src/ui-cpp/dialogs/TambahBarangDialog.cpp \
    src/ui-cpp/dialogs/UbahDurasiDialog.cpp \
    src/ui-cpp/ui/MainWindow.cpp

HEADERS += \
    src/ui-cpp/Page/BarangPage.h \
    src/ui-cpp/Page/PeminjamanPage.h \
    src/main-func/BorrowingService.h \
    src/main-func/DateService.h \
    src/main-func/InventoryService.h \
    src/main-func/ServiceResult.h \
    src/model/barang.h \
    src/model/peminjaman.h \
    src/read-data/readCsv.h \
    src/ui-cpp/dialogs/DialogKartu.h \
    src/ui-cpp/dialogs/PeminjamanDialog.h \
    src/ui-cpp/dialogs/PengembalianDialog.h \
    src/ui-cpp/dialogs/TambahBarangDialog.h \
    src/ui-cpp/dialogs/UbahDurasiDialog.h \
    src/ui-cpp/ui/MainWindow.h

QMAKE_RUN_WORKING_DIRECTORY = $$PWD
