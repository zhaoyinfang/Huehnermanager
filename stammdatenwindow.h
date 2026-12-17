#ifndef STAMMDATENWINDOW_H
#define STAMMDATENWINDOW_H

#include <QDialog>

class QTableWidget;
class QPushButton;

class StammdatenWindow : public QDialog
{
    Q_OBJECT

public:
    explicit StammdatenWindow(QWidget *parent = nullptr);

private:
    void ladeStammdaten();
    void loescheAngehakte();
    void zeigeAnpassung();
    QTableWidget *m_tabelle = nullptr;
    QPushButton *m_aktualisieren = nullptr;
    QPushButton *m_loeschen = nullptr;
};

#endif // STAMMDATENWINDOW_H
