#include "huhnhinzufuegendialog.h"

#include <QDate>
#include <QDateEdit>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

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
    // (ohne Parent, es wird unten in das äußere Layout eingefügt)
    auto *formular = new QFormLayout;
    formular->addRow(tr("Ringnummer:"), ringnrEdit);
    formular->addRow(tr("Schlupfdatum:"), schlupfdatumEdit);
    formular->addRow(tr("Rasse:"), rasseEdit);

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
}
