#include "formsplash.h"
#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    // Zentrierung des Rahmen
    qputenv("QT_QPA_PLATFORM", "xcb");

    QApplication a(argc, argv);

    // Hauptfenster anlegen, aber noch NICHT anzeigen
    MainWindow w;

    // 1. Splash-Screen auf dem Heap anlegen und anzeigen.
    //    WA_DeleteOnClose: Das Objekt wird beim Schließen vollständig gelöscht.
    auto *splash = new FormSplash;
    splash->setAttribute(Qt::WA_DeleteOnClose);
    splash->show();

    // 2. Nach 3 Sekunden: ZUERST das Hauptfenster zeigen, DANN den Splash schließen
    //    (so gibt es nie einen Moment ohne sichtbares Fenster).
    QObject::connect(splash, &FormSplash::fertig, &w, [splash, &w]() {
        w.zentrieren();
        w.show();
        w.raise();
        w.activateWindow();
        splash->hide();
        splash->close();
    });

    return a.exec();
}
