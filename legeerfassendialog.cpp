#include "legeerfassendialog.h"
#include "ui_legeleistungdialog.h"

LegeErfassenDialog::LegeErfassenDialog(QWidget *parent)
    : QDialog(parent), ui(new Ui::LegeErfassenDialog)
{
    ui->setupUi(this);
    setWindowTitle(tr("Legeleistung erfassen"));
    setModal(true);
}

LegeErfassenDialog::~LegeErfassenDialog()
{
    delete ui;
}
