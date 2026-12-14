#include "formsplash.h"
#include "widget.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    // Zentrierung des Rahmen
    qputenv("QT_QPA_PLATFORM", "xcb");

    QApplication a(argc, argv);

    // Hauptfenster anlegen, aber noch NICHT anzeigen
    Widget w;

    // 1. Splash-Screen anzeigen
    FormSplash splash;
    splash.show();

    // 2. Nach 3 Sekunden: Splash schließen, Hauptfenster zeigen
    QObject::connect(&splash, &FormSplash::fertig, &splash, [&splash, &w]() {
        splash.close();
        w.zentrieren();
        w.show();
    });

    return a.exec();
}
