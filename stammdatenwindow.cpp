#include "stammdatenwindow.h"
#include "huhnhinzufuegendialog.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

StammdatenWindow::StammdatenWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Stammdaten verwalten"));
    resize(900, 500);

    auto *aktualisieren = new QPushButton(tr("Huhn aktualisieren"), this);
    auto *hinzufuegen = new QPushButton(tr("Huhn hinzufügen"), this);
    auto *loeschen = new QPushButton(tr("Huhn löschen"), this);
    aktualisieren->setEnabled(false);
    loeschen->setEnabled(false);

    auto *tabelle = new QTableWidget(this);
    tabelle->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelle->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabelle->setSelectionMode(QAbstractItemView::ExtendedSelection);
    tabelle->horizontalHeader()->setStretchLastSection(true);

    auto *layout = new QVBoxLayout(this);
    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(aktualisieren);
    buttonLayout->addWidget(hinzufuegen);
    buttonLayout->addWidget(loeschen);
    layout->addLayout(buttonLayout);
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

    connect(tabelle, &QTableWidget::itemChanged, this,
            [tabelle, aktualisieren, loeschen](QTableWidgetItem *item) {
                if (item->column() != 0)
                    return;

                int checkedRows = 0;
                for (int row = 0; row < tabelle->rowCount(); ++row) {
                    if (tabelle->item(row, 0)->checkState() == Qt::Checked)
                        ++checkedRows;
                }
                aktualisieren->setEnabled(checkedRows == 1);
                loeschen->setEnabled(checkedRows > 0);
            });

    connect(hinzufuegen, &QPushButton::clicked, this, [this]() {
        HuhnHinzufuegenDialog dialog(this);
        dialog.exec();
    });

    tabelle->resizeColumnsToContents();
    tabelle->setColumnWidth(0, 60);
}
