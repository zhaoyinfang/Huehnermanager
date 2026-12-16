#include "database.h"
#include "dbconfig.h"
#include "legedaten.h"

#include <QDebug>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>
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
                           .arg(DbConfig::Treiber,
                                DbConfig::Server,
                                DbConfig::Datenbank,
                                DbConfig::Benutzer,
                                DbConfig::Passwort));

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

QList<Huhn> Database::alleHuehner() const
{
    QList<Huhn> liste;

    QSqlQuery q;   // nutzt die Standardverbindung
    if (!q.exec(QStringLiteral(
            "SELECT sd_ringnr, sd_name, sd_schlupfdatum, sd_rasse, sd_geschlecht, "
            "sd_stamm, sd_federfarbe, sd_kammfarbe, sd_gewicht, "
            "sd_vertraeglichkeit, sd_eierfarbe "
            "FROM stammdaten ORDER BY sd_ringnr"))) {
        qDebug() << "alleHuehner fehlgeschlagen:" << q.lastError().text();
        return liste;
    }

    while (q.next()) {
        Huhn h;
        h.ringNr           = q.value(0).toString();
        h.name             = q.value(1).toString();
        h.schlupfdatum     = q.value(2).toDate();
        h.rasse            = q.value(3).toString();
        h.geschlecht       = q.value(4).toString();
        h.stamm            = q.value(5).toString();
        h.federfarbe       = q.value(6).toString();
        h.kammfarbe        = q.value(7).toString();
        h.gewicht          = q.value(8).toInt();
        h.vertraeglichkeit = q.value(9).toString();
        h.eierfarbe        = q.value(10).toString();
        liste.append(h);
    }
    return liste;
}


bool Database::legeDatenSpeichern(const Legedaten &daten, QString *fehler)
{
    QSqlQuery q;
    q.prepare(QStringLiteral(
        "INSERT INTO legedaten (lm_datum, lm_ring_nr, lm_markierungs_farbe, lm_anzahl, lm_gewicht) "
        "VALUES (:datum, :ringNr, :farbe, :anzahl, :gewicht)"));
    q.bindValue(QStringLiteral(":datum"), daten.datum);
    q.bindValue(QStringLiteral(":ringNr"), daten.ringNr);
    if (daten.markierungsFarbe.isEmpty())
        q.bindValue(QStringLiteral(":farbe"), QVariant());
    else
        q.bindValue(QStringLiteral(":farbe"), daten.markierungsFarbe);
    q.bindValue(QStringLiteral(":anzahl"), daten.anzahl);
    q.bindValue(QStringLiteral(":gewicht"), daten.gesamtGewicht);

    if (!q.exec()) {
        qDebug() << "legeDatenSpeichern fehlgeschlagen:" << q.lastError().text();
        if (fehler)
            *fehler = q.lastError().text();
        return false;
    }
    return true;
}

bool Database::legedatenLeeren(QString *fehler)
{
    QSqlQuery q;   // nutzt die Standardverbindung
    if (!q.exec(QStringLiteral("DELETE FROM legedaten"))) {
        qDebug() << "legedatenLeeren fehlgeschlagen:" << q.lastError().text();
        if (fehler)
            *fehler = q.lastError().text();
        return false;
    }
    return true;
}

bool Database::legemessungAbschliessen(QString *fehler)
{
    QSqlQuery query;

    // 1. Messdaten kumulieren und in Zwischentabelle speichern
    //    Legeleistung = Eier * 365 / Tage des Zählzeitraums
    const QString sqlStatistik = QStringLiteral(
        "SELECT lm_ring_nr AS ring_nr, "
        "       SUM(lm_anzahl) * 365 / "
        "         (SELECT DATEDIFF(day, MIN(lm_datum), MAX(lm_datum)) + 1 FROM legedaten) "
        "         AS anzahl, "
        "       SUM(lm_gewicht) / SUM(lm_anzahl) AS schnittgewicht "
        "INTO legestatistik "
        "FROM legedaten "
        "GROUP BY lm_ring_nr");

    if (!query.exec(sqlStatistik)) {
        if (fehler)
            *fehler = query.lastError().text();
        return false;
    }

    // 2. Werte in die Stammdaten übernehmen
    const QString sqlUpdate = QStringLiteral(
        "UPDATE stammdaten "
        "SET sd_legeleistung = (SELECT anzahl FROM legestatistik "
        "                       WHERE sd_ringnr = ring_nr), "
        "    sd_eiergewicht  = (SELECT schnittgewicht FROM legestatistik "
        "                       WHERE sd_ringnr = ring_nr)");

    const bool updateOk = query.exec(sqlUpdate);
    if (!updateOk && fehler)
        *fehler = query.lastError().text();

    // 3. Zwischentabelle immer löschen, auch wenn das Update fehlschlug
    if (!query.exec(QStringLiteral("DROP TABLE legestatistik"))) {
        if (fehler && fehler->isEmpty())
            *fehler = query.lastError().text();
        return false;
    }

    return updateOk;
}
