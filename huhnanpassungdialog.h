#ifndef HUHNANPASSUNGDIALOG_H
#define HUHNANPASSUNGDIALOG_H

#include <QDialog>

namespace Ui {
class HuhnAnpassungDialog;
}

class HuhnAnpassungDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HuhnAnpassungDialog(QWidget *parent = nullptr);
    ~HuhnAnpassungDialog();

private:
    Ui::HuhnAnpassungDialog *ui;
};

#endif // HUHNANPASSUNGDIALOG_H
