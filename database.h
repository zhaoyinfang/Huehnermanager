#ifndef DATABASE_H
#define DATABASE_H

#include <QList>
#include <QString>

#include "huhn.h"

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

    /// Löscht alle Legemessdaten (delete from legedaten), um eine neue Messung zu starten.
    /// Bei Fehler: false und Text in *fehler.
    bool legedatenLeeren(QString *fehler = nullptr);

    /// Liefert alle Hühner (nur Stammdaten), sortiert nach Ringnummer
    QList<Huhn> alleHuehner() const;
};

#endif // DATABASE_H
