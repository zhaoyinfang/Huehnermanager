#ifndef FORMSPLASH_H
#define FORMSPLASH_H
#include <QWidget>
QT_BEGIN_NAMESPACE
namespace Ui { class FormSplash; }
QT_END_NAMESPACE
class FormSplash : public QWidget
{
    Q_OBJECT
public:
    explicit FormSplash(QWidget *parent = nullptr);
    ~FormSplash();
signals:
    void fertig();
private:
    Ui::FormSplash *ui;
};
#endif // FORMSPLASH_H
