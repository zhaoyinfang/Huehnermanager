#ifndef STAMMDATENWINDOW_H
#define STAMMDATENWINDOW_H

#include <QDialog>

/** Minimales Fenster als erster Schritt für die Stammdatenverwaltung. */
class StammdatenWindow : public QDialog
{
    Q_OBJECT

public:
    explicit StammdatenWindow(QWidget *parent = nullptr);
};

#endif // STAMMDATENWINDOW_H
