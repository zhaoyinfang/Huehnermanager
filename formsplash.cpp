#include "formsplash.h"
#include "ui_formsplash.h"
#include <QPixmap>
#include <QTimer>
static const QString AUTOR_NAME = QStringLiteral("Zhaoyin Fang");
FormSplash::FormSplash(QWidget *parent) : QWidget(parent), ui(new Ui::FormSplash)
{
    ui->setupUi(this);
    setWindowFlags(Qt::SplashScreen | Qt::FramelessWindowHint);
    ui->labelBild->setPixmap(QPixmap(QStringLiteral(":/images/henne.png")));
    ui->labelAutor->setText(tr("by %1").arg(AUTOR_NAME));
    QTimer::singleShot(3000, this, &FormSplash::fertig);
}
FormSplash::~FormSplash() { delete ui; }
