QT += core gui widgets sql printsupport

CONFIG += c++17

# Umlaute in Quelltexten korrekt (UTF-8) bei Visual Studio / MSVC
win32-msvc: QMAKE_CXXFLAGS += /utf-8

SOURCES += \
    bestandsliste.cpp \
    database.cpp \
    formsplash.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    bestandsliste.h \
    database.h \
    dbconfig.h \
    formsplash.h \
    huhn.h \
    mainwindow.h

FORMS += \
    formsplash.ui \
    mainwindow.ui

RESOURCES += resources.qrc

# --- Folgende Dateien kommen in späteren Schritten dazu ---
#   mainwindow, stammdatenwidget, huhndialog, legeleistungdialog, bestandsliste
# TRANSLATIONS += translations/huehnermanager_en.ts
