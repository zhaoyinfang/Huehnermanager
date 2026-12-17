#include "huhnanpassungdialog.h"
#include "ui_huhnanpassungdialog.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

#include <QDate>

HuhnAnpassungDialog::HuhnAnpassungDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HuhnAnpassungDialog)
{
    ui->setupUi(this);

    // Abbrechen schließt den Dialog
    connect(ui->buttonAbbrechen, &QPushButton::clicked, this, &QDialog::reject);

    // Bestätigen speichert die angepassten Datensätze
    connect(ui->buttonBestaetigen, &QPushButton::clicked, this, &HuhnAnpassungDialog::updateSpeichern);
}

HuhnAnpassungDialog::~HuhnAnpassungDialog()
{
    delete ui;
}

void HuhnAnpassungDialog::setzeDaten(const QMap<QString, QString> &daten)
{
    ui->editRingnr->setText(daten.value("sd_ringnr"));
    ui->editName->setText(daten.value("sd_name"));
    ui->editRasse->setText(daten.value("sd_rasse"));
    ui->editStamm->setText(daten.value("sd_stamm"));
    ui->editFederfarbe->setText(daten.value("sd_federfarbe"));
    ui->editKammfarbe->setText(daten.value("sd_kammfarbe"));
    ui->editEierfarbe->setText(daten.value("sd_eierfarbe"));

    // Datum: Der Tabellentext kommt aus QVariant::toString(), also ISO (yyyy-MM-dd),
    // eventuell mit Uhrzeit dahinter. Deshalb nur die ersten 10 Zeichen auswerten.
    const QDate datum = QDate::fromString(daten.value("sd_schlupfdatum").left(10), Qt::ISODate);
    if (datum.isValid())
        ui->dateSchlupfdatum->setDate(datum);

    // Zahlen
    ui->spinGewicht->setValue(daten.value("sd_gewicht").toInt());
    ui->spinLegeleistung->setValue(daten.value("sd_legeleistung").toInt());
    ui->spinEiergewicht->setValue(daten.value("sd_eiergewicht").toInt());

    // ComboBoxen: Eintrag über den Text suchen, sonst der leere Eintrag (Index 0)
    int index = ui->comboGeschlecht->findText(daten.value("sd_geschlecht"));
    ui->comboGeschlecht->setCurrentIndex(index >= 0 ? index : 0);

    index = ui->comboVertraeglichkeit->findText(daten.value("sd_vertraeglichkeit"));
    ui->comboVertraeglichkeit->setCurrentIndex(index >= 0 ? index : 0);
}

void HuhnAnpassungDialog::updateSpeichern()
{
    // --- Pflichtfelder prüfen ---
    if (ui->editRasse->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Eingabe unvollständig",
                             "Bitte eine Rasse eingeben. Das Feld darf nicht leer sein.");
        ui->editRasse->setFocus();
        return;
    }

    if (!ui->dateSchlupfdatum->date().isValid()
        || ui->dateSchlupfdatum->date() == ui->dateSchlupfdatum->minimumDate()) {
        QMessageBox::warning(this, "Eingabe unvollständig",
                             "Bitte ein Schlupfdatum eingeben. Das Feld darf nicht leer sein.");
        ui->dateSchlupfdatum->setFocus();
        return;
    }

    QString sql = "UPDATE stammdaten SET "
                  "sd_name = '" + ui->editName->text() + "', "
                                           "sd_schlupfdatum = '" + ui->dateSchlupfdatum->date().toString("yyyy-MM-dd") + "', "
                                                                          "sd_rasse = '" + ui->editRasse->text() + "', "
                                            "sd_geschlecht = '" + ui->comboGeschlecht->currentText() + "', "
                                                         "sd_stamm = '" + ui->editStamm->text() + "', "
                                            "sd_federfarbe = '" + ui->editFederfarbe->text() + "', "
                                                 "sd_kammfarbe = '" + ui->editKammfarbe->text() + "', "
                                                "sd_gewicht = " + QString::number(ui->spinGewicht->value()) + ", "
                                                                "sd_vertraeglichkeit = '" + ui->comboVertraeglichkeit->currentText() + "', "
                                                               "sd_eierfarbe = '" + ui->editEierfarbe->text() + "', "
                                                "sd_legeleistung = " + QString::number(ui->spinLegeleistung->value()) + ", "
                                                                     "sd_eiergewicht = " + QString::number(ui->spinEiergewicht->value()) + " "
                                                                    "WHERE sd_ringnr = '" + ui->editRingnr->text() + "'";

    QSqlQuery query;
    if (!query.exec(sql)) {
        QMessageBox::critical(this, "Fehler",
                              "Speichern fehlgeschlagen:\n" + query.lastError().text());
        return;
    }

    accept();
}
