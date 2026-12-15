#ifndef LEGEERFASSENDIALOG_H
#define LEGEERFASSENDIALOG_H

#include <QDialog>

namespace Ui {
class LegeErfassenDialog;
}

class LegeErfassenDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LegeErfassenDialog(QWidget *parent = nullptr);
    ~LegeErfassenDialog();

private:
    Ui::LegeErfassenDialog *ui;
};

#endif
