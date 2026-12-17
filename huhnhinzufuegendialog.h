#ifndef HUHNHINZUFUEGENDIALOG_H
#define HUHNHINZUFUEGENDIALOG_H

#include <QDialog>

/** Leerer Dialog zum Hinzufügen eines Huhns (Inhalt folgt später). */
class HuhnHinzufuegenDialog : public QDialog
{
    Q_OBJECT
public:
    explicit HuhnHinzufuegenDialog(QWidget *parent = nullptr);
};

#endif // HUHNHINZUFUEGENDIALOG_H
