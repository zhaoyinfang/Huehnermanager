#include "huhnhinzufuegendialog.h"

#include <QDate>
#include <QDateEdit>
#include <QFormLayout>
#include <QLineEdit>

HuhnHinzufuegenDialog::HuhnHinzufuegenDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Huhn hinzufügen"));
    resize(600, 400);

    // Eingabefeld für die Ringnummer (Spalte sd_ringnr, max. 10 Zeichen)
    auto *ringnrEdit = new QLineEdit(this);
    ringnrEdit->setMaxLength(10);

    // Datumsfeld mit Kalender-Popup für das Schlupfdatum (Spalte sd_schlupfdatum)
    auto *schlupfdatumEdit = new QDateEdit(QDate::currentDate(), this);
    schlupfdatumEdit->setCalendarPopup(true);
    schlupfdatumEdit->setDisplayFormat("dd.MM.yyyy");
    schlupfdatumEdit->setMaximumDate(QDate::currentDate()); // kein Schlupfdatum in der Zukunft

    // Eingabefeld für die Rasse (Spalte sd_rasse, max. 30 Zeichen)
    auto *rasseEdit = new QLineEdit(this);
    rasseEdit->setMaxLength(30);

    // Formularlayout: links die Beschriftung, rechts das Eingabefeld
    auto *formular = new QFormLayout(this);
    formular->addRow(tr("Ringnummer:"), ringnrEdit);
    formular->addRow(tr("Schlupfdatum:"), schlupfdatumEdit);
    formular->addRow(tr("Rasse:"), rasseEdit);
}
