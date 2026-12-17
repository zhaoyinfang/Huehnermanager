#include "huhnhinzufuegendialog.h"

#include <QDate>
#include <QDateEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

HuhnHinzufuegenDialog::HuhnHinzufuegenDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Huhn hinzufügen"));
    resize(600, 400);

    // Eingabefeld für die Ringnummer (Spalte sd_ringnr, max. 10 Zeichen)
    m_ringnummer = new QLineEdit(this);
    m_ringnummer->setMaxLength(10);

    // Datumsfeld mit Kalender-Popup für das Schlupfdatum (Spalte sd_schlupfdatum)
    m_schlupfdatum = new QDateEdit(QDate::currentDate(), this);
    m_schlupfdatum->setCalendarPopup(true);
    m_schlupfdatum->setDisplayFormat("dd.MM.yyyy");
    m_schlupfdatum->setMaximumDate(QDate::currentDate()); // kein Schlupfdatum in der Zukunft

    // Eingabefeld für die Rasse (Spalte sd_rasse, max. 30 Zeichen)
    m_rasse = new QLineEdit(this);
    m_rasse->setMaxLength(30);

    // Formularlayout: links die Beschriftung, rechts das Eingabefeld
    // (ohne Parent, es wird unten in das äußere Layout eingefügt)
    auto *formular = new QFormLayout;
    formular->addRow(tr("Ringnummer:"), m_ringnummer);
    formular->addRow(tr("Schlupfdatum:"), m_schlupfdatum);
    formular->addRow(tr("Rasse:"), m_rasse);

    // Buttons (vorerst ohne Funktion, nur zur Darstellung)
    auto *abbrechenButton = new QPushButton(tr("Abbrechen"), this);
    auto *speichernButton = new QPushButton(tr("Speichern"), this);

    // Button-Zeile: beide Buttons teilen sich die Breite gleichmäßig (symmetrisch)
    auto *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(abbrechenButton);
    buttonLayout->addWidget(speichernButton);

    // Äußeres Layout: oben das Formular, darunter Stretch, ganz unten die Buttons
    auto *hauptLayout = new QVBoxLayout(this);
    hauptLayout->addLayout(formular);
    hauptLayout->addStretch();
    hauptLayout->addLayout(buttonLayout);

    // Abbrechen: Dialog schließen, nichts speichern
    connect(abbrechenButton, &QPushButton::clicked, this, &QDialog::reject);
    // Speichern: Eingaben prüfen und in die Datenbank schreiben
    connect(speichernButton, &QPushButton::clicked, this, &HuhnHinzufuegenDialog::validiereUndSpeichere);
}

void HuhnHinzufuegenDialog::validiereUndSpeichere()
{
    // --- 1. Eingaben lesen (Leerzeichen am Rand entfernen) ---
    const QString ringnr = m_ringnummer->text().trimmed();
    const QString rasse = m_rasse->text().trimmed();
    const QDate schlupfdatum = m_schlupfdatum->date();

    // --- 2. Eingaben prüfen ---
    if (ringnr.isEmpty()) {
        QMessageBox::warning(this, tr("Ungültige Eingabe"),
                             tr("Bitte eine Ringnummer eingeben."));
        m_ringnummer->setFocus();
        return;
    }
    if (rasse.isEmpty()) {
        QMessageBox::warning(this, tr("Ungültige Eingabe"),
                             tr("Bitte eine Rasse eingeben."));
        m_rasse->setFocus();
        return;
    }
    if (!schlupfdatum.isValid() || schlupfdatum > QDate::currentDate()) {
        QMessageBox::warning(this, tr("Ungültige Eingabe"),
                             tr("Das Schlupfdatum ist ungültig oder liegt in der Zukunft."));
        m_schlupfdatum->setFocus();
        return;
    }

    // --- 3. In die Datenbank speichern ---
    QSqlDatabase db = QSqlDatabase::database(); // vorhandene, bereits geöffnete Verbindung
    if (!db.isOpen()) {
        QMessageBox::critical(this, tr("Datenbankfehler"),
                              tr("Die Datenbank ist nicht geöffnet."));
        return;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO stammdaten (sd_ringnr, sd_schlupfdatum, sd_rasse) "
                  "VALUES (:ringnr, :schlupfdatum, :rasse)");
    query.bindValue(":ringnr", ringnr);
    query.bindValue(":schlupfdatum", schlupfdatum);
    query.bindValue(":rasse", rasse);

    if (!query.exec()) {
        // Häufigster Fehler: Ringnummer existiert schon (PRIMARY KEY)
        QMessageBox::critical(this, tr("Speichern fehlgeschlagen"),
                              tr("Das Huhn konnte nicht gespeichert werden.\n")
                                  .arg(query.lastError().text()));
        return;
    }

    // --- 4. Erfolg: Dialog mit Ergebnis "Accepted" schließen ---
    QMessageBox::information(this, tr("Gespeichert"),
                             tr("Das Huhn mit der Ringnummer %1 wurde gespeichert!").arg(ringnr));
    accept();
}
