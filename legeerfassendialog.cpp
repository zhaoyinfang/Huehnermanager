#include "legeerfassendialog.h"
#include "ui_legeleistungdialog.h"

#include "database.h"

#include <QDate>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QPushButton>
#include <QStyle>

LegeErfassenDialog::LegeErfassenDialog(Database *db, QWidget *parent)
    : QDialog(parent), m_db(db), ui(new Ui::LegeErfassenDialog)
{
    ui->setupUi(this);
    setWindowTitle(tr("Legeleistung erfassen"));
    setModal(true);
    ui->datum->setDate(QDate::currentDate());
    ui->huhnId->addItem(tr("Henne auswählen"), QString());
    if (m_db) {
        for (const Huhn &huhn : m_db->alleHuehner()) {
            if (huhn.geschlecht.compare(QLatin1String("w"), Qt::CaseInsensitive) == 0) {
                const QString anzeige = huhn.name.isEmpty()
                                            ? huhn.ringNr : QStringLiteral("%1 (%2)").arg(huhn.ringNr, huhn.name);
                ui->huhnId->addItem(anzeige, huhn.ringNr);
            }
        }
    }
    ui->buttonBox->button(QDialogButtonBox::Save)->setText(tr("Speichern"));
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText(tr("Abbrechen"));
    ui->buttonBox->button(QDialogButtonBox::Save)->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    ui->buttonBox->button(QDialogButtonBox::Cancel)->setIcon(style()->standardIcon(QStyle::SP_DialogCancelButton));
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &LegeErfassenDialog::validiereEtSpeichere);
}

LegeErfassenDialog::~LegeErfassenDialog()
{
    delete ui;
}

void LegeErfassenDialog::validiereEtSpeichere()
{
    if (!ui->datum->date().isValid()) {
        QMessageBox::warning(this, tr("Eingabe prüfen"), tr("Bitte ein gültiges Datum eingeben."));
        ui->datum->setFocus();
        return;
    }
    if (!ui->huhnId->currentData().isValid() || ui->huhnId->currentData().toString().isEmpty()) {
        QMessageBox::warning(this, tr("Eingabe prüfen"), tr("Bitte eine Henne auswählen."));
        ui->huhnId->setFocus();
        return;
    }
    if (ui->eierAnzahl->value() < 1) {
        QMessageBox::warning(this, tr("Eingabe prüfen"), tr("Bitte mindestens ein Ei eingeben."));
        ui->eierAnzahl->setFocus();
        return;
    }
    if (ui->gesamtGewicht->value() <= 0.0) {
        QMessageBox::warning(this, tr("Eingabe prüfen"), tr("Das Gesamtgewicht muss größer als 0 g sein."));
        ui->gesamtGewicht->setFocus();
        return;
    }

    Legedaten daten;
    daten.datum = ui->datum->date();
    daten.ringNr = ui->huhnId->currentData().toString();
    daten.markierungsFarbe = ui->farbe->text().trimmed();
    daten.anzahl = ui->eierAnzahl->value();
    daten.gesamtGewicht = ui->gesamtGewicht->value();

    QString fehler;
    if (!m_db)
        fehler = tr("Keine Datenbankverbindung verfügbar.");
    if (!m_db || !m_db->legeDatenSpeichern(daten, &fehler)) {
        QMessageBox::critical(this, tr("Speichern fehlgeschlagen"),
                              tr("Die Legedaten konnten nicht gespeichert werden:\n%1").arg(fehler));
        return;
    }
    QMessageBox::information(this, tr("Gespeichert"), tr("Diese Legeleistung wurde gespeichert!"));
    accept();
}
