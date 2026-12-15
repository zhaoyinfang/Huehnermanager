#include "database.h"
#include "dbconfig.h"

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QStringList>

Database::Database() {}

Database::~Database()
{
    schliessen();
}

bool Database::oeffnen(QString *fehler)
{
    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QODBC"));

    // Verbindungstext aus den Zugangsdaten in dbconfig.h zusammensetzen
    db.setDatabaseName(QStringLiteral("DRIVER={%1};SERVER=%2;DATABASE=%3;UID=%4;PWD=%5;"
                                      "TrustServerCertificate=yes;")
                           .arg(QLatin1String(DbConfig::Treiber),
                                QLatin1String(DbConfig::Server),
                                QLatin1String(DbConfig::Datenbank),
                                QLatin1String(DbConfig::Benutzer),
                                QLatin1String(DbConfig::Passwort)));

    if (!db.open()) {
        qDebug() << "Datenbank konnte nicht geöffnet werden:" << db.lastError().text();
        qDebug() << "Verfügbare Qt-SQL-Treiber:" << QSqlDatabase::drivers();
        if (fehler)
            *fehler = db.lastError().text();
        return false;
    }

    qDebug() << "Datenbankverbindung steht.";
    return true;
}

void Database::schliessen()
{
    if (!QSqlDatabase::contains(QSqlDatabase::defaultConnection))
        return;

    {   // eigener Block: das QSqlDatabase-Objekt muss vor removeDatabase() verschwinden
        QSqlDatabase db = QSqlDatabase::database();
        if (db.isOpen())
            db.close();
    }
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
}
