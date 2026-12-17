#include "stammdatenwindow.h"
#include "huhnhinzufuegendialog.h"
#include "huhnanpassungdialog.h"

#include <QAbstractItemView>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QSignalBlocker>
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

    m_aktualisieren = new QPushButton(tr("Huhn aktualisieren"), this);
    auto *hinzufuegen = new QPushButton(tr("Huhn hinzufügen"), this);
    m_loeschen = new QPushButton(tr("Huhn löschen"), this);
    m_aktualisieren->setEnabled(false);
    m_loeschen->setEnabled(false);

    m_tabelle = new QTableWidget(this);

    m_tabelle->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tabelle->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tabelle->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_tabelle->horizontalHeader()->setStretchLastSection(true);

    auto *layout = new QVBoxLayout(this);
    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(m_aktualisieren);
    buttonLayout->addWidget(hinzufuegen);
    buttonLayout->addWidget(m_loeschen);
    layout->addLayout(buttonLayout);
    layout->addWidget(m_tabelle);

    // Auswahl-Häkchen: Buttons je nach Anzahl der markierten Zeilen aktivieren
    connect(m_tabelle, &QTableWidget::itemChanged, this, [this](QTableWidgetItem *item) {
        if (item->column() != 0)
            return;

        int checkedRows = 0;
        for (int row = 0; row < m_tabelle->rowCount(); ++row) {
            if (m_tabelle->item(row, 0)->checkState() == Qt::Checked)
                ++checkedRows;
        }
        m_aktualisieren->setEnabled(checkedRows == 1);
        m_loeschen->setEnabled(checkedRows > 0);
    });

    // Nach erfolgreichem Speichern die Tabelle neu laden
    connect(hinzufuegen, &QPushButton::clicked, this, [this]() {
        HuhnHinzufuegenDialog dialog(this);
        if (dialog.exec() == QDialog::Accepted)
            ladeStammdaten();
    });

    // Alle angehakten Hühner löschen
    connect(m_loeschen, &QPushButton::clicked, this, &StammdatenWindow::loescheAngehakte);

    // Angehakten Datensatz im Anpassungsdialog anzeigen
    connect(m_aktualisieren, &QPushButton::clicked, this, &StammdatenWindow::zeigeAnpassung);

    ladeStammdaten();
}

void StammdatenWindow::ladeStammdaten()
{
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

    // Signale sperren, damit itemChanged beim Befüllen nicht ständig feuert
    const QSignalBlocker blocker(m_tabelle);

    // Alte Zeilen entfernen, bevor neu befüllt wird
    m_tabelle->setRowCount(0);

    const QSqlRecord datensatz = abfrage.record();
    m_tabelle->setColumnCount(datensatz.count() + 1);
    m_tabelle->setHorizontalHeaderItem(0, new QTableWidgetItem(tr("Auswahl")));
    for (int spalte = 0; spalte < datensatz.count(); ++spalte)
        m_tabelle->setHorizontalHeaderItem(spalte + 1,
                                           new QTableWidgetItem(datensatz.fieldName(spalte)));

    while (abfrage.next()) {
        const int zeile = m_tabelle->rowCount();
        m_tabelle->insertRow(zeile);

        auto *auswahl = new QTableWidgetItem;
        auswahl->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsUserCheckable);
        auswahl->setCheckState(Qt::Unchecked);
        m_tabelle->setItem(zeile, 0, auswahl);

        for (int spalte = 0; spalte < datensatz.count(); ++spalte) {
            auto *wert = new QTableWidgetItem(abfrage.value(spalte).toString());
            wert->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
            m_tabelle->setItem(zeile, spalte + 1, wert);
        }
    }

    // Nach dem Neuladen ist nichts mehr markiert, also Buttons wieder sperren
    m_aktualisieren->setEnabled(false);
    m_loeschen->setEnabled(false);

    m_tabelle->resizeColumnsToContents();
    m_tabelle->setColumnWidth(0, 60);
}

void StammdatenWindow::loescheAngehakte()
{
    // Ringnummern der angehakten Zeilen sammeln (Spalte 1 = sd_ringnr)
    QStringList ringnummern;
    for (int row = 0; row < m_tabelle->rowCount(); ++row) {
        if (m_tabelle->item(row, 0)->checkState() == Qt::Checked)
            ringnummern << m_tabelle->item(row, 1)->text();
    }

    // Sicherheitsabfrage
    if (QMessageBox::question(this, tr("Löschen"),
                              tr("%1 Datensatz/Datensätze wirklich löschen?").arg(ringnummern.size()))
        != QMessageBox::Yes)
        return;

    QSqlQuery abfrage(QSqlDatabase::database());
    for (const QString &ring : ringnummern) {
        // Befehl bei jedem Durchlauf als Text zusammenbauen
        const QString sql = "DELETE FROM stammdaten WHERE sd_ringnr = '" + ring + "'";
        if (!abfrage.exec(sql)) {
            QMessageBox::warning(this, tr("Datenbankfehler"),
                                 tr("Löschen fehlgeschlagen:\n%1")
                                     .arg(abfrage.lastError().text()));
            break;
        }
    }

    ladeStammdaten(); // Tabelle neu laden
}

void StammdatenWindow::zeigeAnpassung()
{
    // Zeile suchen, die angehakt ist (der Button ist nur bei genau einer aktiv)
    int zeile = -1;
    for (int row = 0; row < m_tabelle->rowCount(); ++row) {
        if (m_tabelle->item(row, 0)->checkState() == Qt::Checked) {
            zeile = row;
            break;
        }
    }
    if (zeile < 0)
        return;

    // Alle Werte der Zeile mit dem Spaltennamen aus der Kopfzeile als Schlüssel ablegen
    QMap<QString, QString> daten;
    for (int spalte = 1; spalte < m_tabelle->columnCount(); ++spalte) {
        const QString name = m_tabelle->horizontalHeaderItem(spalte)->text();
        daten.insert(name, m_tabelle->item(zeile, spalte)->text());
    }

    HuhnAnpassungDialog dialog(this);
    dialog.setzeDaten(daten);
    if (dialog.exec() == QDialog::Accepted) {
        ladeStammdaten();
    }
}
