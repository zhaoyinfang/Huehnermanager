QT += core gui widgets sql printsupport

CONFIG += c++17

# Umlaute in Quelltexten korrekt (UTF-8) bei Visual Studio / MSVC
win32-msvc: QMAKE_CXXFLAGS += /utf-8

SOURCES += \
    bestandsliste.cpp \
    database.cpp \
    formsplash.cpp \
    huhnanpassungdialog.cpp \
    huhnhinzufuegendialog.cpp \
    legeerfassendialog.cpp \
    main.cpp \
    mainwindow.cpp \
    stammdatenwindow.cpp

HEADERS += \
    bestandsliste.h \
    database.h \
    dbconfig.h \
    formsplash.h \
    huhn.h \
    huhnanpassungdialog.h \
    huhnhinzufuegendialog.h \
    legedaten.h \
    legeerfassendialog.h \
    mainwindow.h \
    stammdatenwindow.h

FORMS += \
    formsplash.ui \
    huhnanpassungdialog.ui \
    legeleistungdialog.ui \
    mainwindow.ui

RESOURCES += resources.qrc


# TRANSLATIONS += translations/huehnermanager_en.ts
