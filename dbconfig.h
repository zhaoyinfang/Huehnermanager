#ifndef DBCONFIG_H
#define DBCONFIG_H

#include <QString>

// Zugangsdaten zur SQL-Server-Datenbank.


namespace DbConfig {
const QString Treiber   = QStringLiteral("ODBC Driver 18 for SQL Server");
const QString Server    = QStringLiteral("localhost");
const QString Datenbank = QStringLiteral("huehnermanager");
const QString Benutzer  = QStringLiteral("sa");
const QString Passwort  = QStringLiteral("7b%pL>Wg");
}

#endif // DBCONFIG_H
