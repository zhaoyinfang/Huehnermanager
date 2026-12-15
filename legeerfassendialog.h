#ifndef LEGEEERFASSENDIALOG_H
#define LEGEEERFASSENDIALOG_H

#include <QDialog>

namespace Ui { class LegeErfassenDialog; }
class Database;

/** Dialog zur Eingabe einer einzelnen Legebeobachtung. */
class LegeErfassenDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LegeErfassenDialog(Database *db, QWidget *parent = nullptr);
    ~LegeErfassenDialog() override;

private slots:
    void validiereEtSpeichere();

private:
    Database *m_db = nullptr;
    Ui::LegeErfassenDialog *ui = nullptr;
};

#endif // LEGEEERFASSENDIALOG_H
