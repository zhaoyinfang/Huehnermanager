#ifndef DATABASE_H
#define DATABASE_H

#include <QString>

/**
 * Zentrale Datenbankklasse (Microsoft SQL Server über ODBC).
 *
 * oeffnen() baut die Verbindung auf. Alle weiteren Abfragen
 * verwenden diese Standardverbindung von Qt.
 */
class Database
{
public:
    Database();
    ~Database();

    /// Verbindung zu SQL Server herstellen. Bei Fehler: false und Text in *fehler.
    bool oeffnen(QString *fehler = nullptr);

    /// Verbindung schließen
    void schliessen();
};

#endif // DATABASE_H
