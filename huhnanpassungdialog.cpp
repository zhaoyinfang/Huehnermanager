#include "huhnanpassungdialog.h"
#include "ui_huhnanpassungdialog.h"

HuhnAnpassungDialog::HuhnAnpassungDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::HuhnAnpassungDialog)
{
    ui->setupUi(this);
}

HuhnAnpassungDialog::~HuhnAnpassungDialog()
{
    delete ui;
}
