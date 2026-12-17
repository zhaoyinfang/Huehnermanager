#ifndef HUHNANPASSUNGDIALOG_H
#define HUHNANPASSUNGDIALOG_H

#include <QDialog>
#include <QMap>
#include <QString>

namespace Ui {
class HuhnAnpassungDialog;
}

class HuhnAnpassungDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HuhnAnpassungDialog(QWidget *parent = nullptr);
    ~HuhnAnpassungDialog();

    // Zeigt die Werte eines Datensatzes an (Schlüssel = Spaltenname, z. B. "sd_name")
    void setzeDaten(const QMap<QString, QString> &daten);

    // aktualisieren und speichen den Datensatz in die Datenbank
private slots:
    void updateSpeichern();

private:
    Ui::HuhnAnpassungDialog *ui;
};

#endif // HUHNANPASSUNGDIALOG_H
