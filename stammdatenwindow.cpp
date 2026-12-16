#include "stammdatenwindow.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

StammdatenWindow::StammdatenWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Stammdaten verwalten"));
    resize(900, 500);

    auto *tabelle = new QTableWidget(this);
    tabelle->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelle->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelle->setSelectionMode(QAbstractItemView::ExtendedSelection);
    tabelle->horizontalHeader()->setStretchLastSection(true);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(tabelle);

    const QSqlDatabase db = QSqlDatabase::database(QSqlDatabase::defaultConnection, false);
    if (!db.isValid() || !db.isOpen()) {
        QMessageBox::warning(this, tr("Datenbankfehler"),
                             tr("Die Datenbankverbindung ist nicht geöffnet."));
        return;
    }

    QSqlQuery abfrage(db);
    if (!abfrage.exec(QStringLiteral("SELECT * FROM stammdaten ORDER BY sd_ringnr"))) {
        QMessageBox::warning(this, tr("Datenbankfehler"),
                             tr("Die Stammdaten konnten nicht geladen werden:\n%1")
                                 .arg(abfrage.lastError().text()));
        return;
    }

    const QSqlRecord datensatz = abfrage.record();
    tabelle->setColumnCount(datensatz.count() + 1);
    tabelle->setHorizontalHeaderItem(0, new QTableWidgetItem(tr("Auswahl")));
    for (int spalte = 0; spalte < datensatz.count(); ++spalte)
        tabelle->setHorizontalHeaderItem(spalte + 1,
                                         new QTableWidgetItem(datensatz.fieldName(spalte)));

    while (abfrage.next()) {
        const int zeile = tabelle->rowCount();
        tabelle->insertRow(zeile);

        auto *auswahl = new QTableWidgetItem;
        auswahl->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
        auswahl->setCheckState(Qt::Unchecked);
        tabelle->setItem(zeile, 0, auswahl);

        for (int spalte = 0; spalte < datensatz.count(); ++spalte) {
            auto *wert = new QTableWidgetItem(abfrage.value(spalte).toString());
            wert->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            tabelle->setItem(zeile, spalte + 1, wert);
        }
    }

    tabelle->resizeColumnsToContents();
    tabelle->setColumnWidth(0, 60);
}
