#include "huhnanpassungdialog.h"
#include "ui_huhnanpassungdialog.h"

#include <QDate>

HuhnAnpassungDialog::HuhnAnpassungDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HuhnAnpassungDialog)
{
    ui->setupUi(this);

    // Abbrechen schließt den Dialog. Bestätigen kommt im nächsten Schritt.
    connect(ui->buttonAbbrechen, &QPushButton::clicked, this, &QDialog::reject);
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
