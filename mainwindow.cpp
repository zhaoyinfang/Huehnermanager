#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMenuBar>
#include <QMenu>
#include <QStringList>
#include <QStatusBar>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    auto *huehner = menuBar()->addMenu(tr("Hühnerverwaltung"));
    auto *stamm = huehner->addAction(tr("Stammdaten verwalten"));
    auto *liste = huehner->addAction(tr("Bestandsliste drucken"));
    auto *lege = menuBar()->addMenu(tr("Legeleistung"));
    auto *start = lege->addAction(tr("Legemessung starten"));
    auto *erfassen = lege->addAction(tr("Legeleistung erfassen"));
    auto *abschluss = lege->addAction(tr("Legemessung abschließen"));
    for (QAction *action : {stamm, liste, start, erfassen, abschluss})
        connect(action, &QAction::triggered, this, [this, action]() { zeigePlatzhalter(action->text()); });
    const QStringList erweiterungen = {tr("Fütterung"), tr("Zucht"), tr("Krankheiten"),
        tr("Medikamentengabe"), tr("Pflege"), tr("Tierarzt"), tr("Sonstiges")};
    for (const QString &titel : erweiterungen) {
        QMenu *menu = menuBar()->addMenu(titel);
        menu->setEnabled(false);
    }
    statusBar()->showMessage(tr("Bereit"));
}
MainWindow::~MainWindow() { delete ui; }
void MainWindow::zeigePlatzhalter(const QString &text) { statusBar()->showMessage(text, 5000); }
