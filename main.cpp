#include "database.h"
#include "formsplash.h"
#include "mainwindow.h"

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    // Zentrierung des Rahmen
    qputenv("QT_QPA_PLATFORM", "xcb");

    QApplication a(argc, argv);

    // 1. Splash-Screen auf dem Heap anlegen und anzeigen.
    //    WA_DeleteOnClose: Das Objekt wird beim Schließen vollständig gelöscht.
    auto *splash = new FormSplash;
    splash->setAttribute(Qt::WA_DeleteOnClose);
    splash->show();
    QApplication::processEvents();   // Splash zeichnen, bevor die Datenbank (blockierend) geöffnet wird

    // 2. Datenbankverbindung zu SQL Server aufbauen (Splash bleibt solange sichtbar)
    Database db;
    QString fehler;
    if (!db.oeffnen(&fehler)) {
        splash->close();
        QMessageBox::critical(nullptr, QObject::tr("Verbindungsfehler"),
                              QObject::tr("Verbindung zum SQL Server fehlgeschlagen:\n%1").arg(fehler));
        return 1;
    }

    // 3. Hauptfenster anlegen (bekommt die Datenbank), aber noch NICHT anzeigen
    MainWindow w(&db);

    // 4. Nach 3 Sekunden: ZUERST das Hauptfenster zeigen, DANN den Splash schließen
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
