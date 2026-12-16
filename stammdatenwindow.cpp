#include "stammdatenwindow.h"

StammdatenWindow::StammdatenWindow(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Stammdaten verwalten"));
    resize(480, 320);
}
