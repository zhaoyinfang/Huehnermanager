#include "formsplash.h"
#include "ui_formsplash.h"

#include <QDebug>
#include <QGuiApplication>
#include <QPixmap>
#include <QScreen>
#include <QShowEvent>
#include <QTimer>


static const QString AUTOR_NAME = QStringLiteral("Zhaoyin Fang");

FormSplash::FormSplash(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FormSplash)
{
    ui->setupUi(this);

    // Rahmenloses Fenster ohne Titelleiste, immer im Vordergrund
    setWindowFlags(Qt::SplashScreen | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);

    // Bild aus der Ressourcendatei (resources.qrc) laden
    QPixmap bild(QStringLiteral(":/images/henne.png"));
    if (bild.isNull()) {
        qDebug() << "FormSplash: Bild konnte nicht aus der Ressource geladen werden!";
    }
    ui->labelBild->setPixmap(bild);

    // Autor anzeigen (tr(), damit "by" später übersetzt werden kann)
    ui->labelAutor->setText(tr("by %1").arg(AUTOR_NAME));

    // zentrieren();
}

FormSplash::~FormSplash()
{
    delete ui;
}

void FormSplash::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);

    // Größe an den Inhalt (Bild + Labels) anpassen, danach mittig platzieren
    adjustSize();
    zentrieren();

    // Timer nur einmal starten, auch wenn show() mehrfach aufgerufen wird
    if (!m_timerGestartet) {
        m_timerGestartet = true;
        QTimer::singleShot(SPLASH_DAUER_MS, this, &FormSplash::fertig);
    }
}

void FormSplash::zentrieren()
{
    const QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen)
        return;
    move(screen->availableGeometry().center() - rect().center());
}
