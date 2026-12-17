#ifndef HUHNHINZUFUEGENDIALOG_H
#define HUHNHINZUFUEGENDIALOG_H

#include <QDialog>

class QLineEdit;
class QDateEdit;

class HuhnHinzufuegenDialog : public QDialog
{
    Q_OBJECT
public:
    explicit HuhnHinzufuegenDialog(QWidget *parent = nullptr);

private slots:
    // Prüft die drei Eingaben und speichert bei Erfolg in die Datenbank
    void validiereUndSpeichere();

private:
    QLineEdit *m_ringnummer = nullptr;
    QDateEdit *m_schlupfdatum = nullptr;
    QLineEdit *m_rasse = nullptr;
};

#endif // HUHNHINZUFUEGENDIALOG_H
