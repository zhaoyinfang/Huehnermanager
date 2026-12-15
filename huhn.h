#ifndef HUHN_H
#define HUHN_H

#include <QDate>
#include <QString>

/**
 * Stammdaten eines Huhns (Tabelle stammdaten).
 * Legeleistung und Eiergewicht sind bewusst NICHT enthalten,
 * denn die Bestandsliste für das Veterinäramt zeigt sie nicht an.
 */
struct Huhn
{
    QString ringNr;            ///< sd_ringnr (Primärschlüssel)
    QString name;              ///< sd_name
    QDate   schlupfdatum;      ///< sd_schlupfdatum
    QString rasse;             ///< sd_rasse
    QString geschlecht;        ///< sd_geschlecht: "m" / "w"
    QString stamm;             ///< sd_stamm, z. B. "A2"
    QString federfarbe;        ///< sd_federfarbe
    QString kammfarbe;         ///< sd_kammfarbe
    int     gewicht = 0;       ///< sd_gewicht in Gramm
    QString vertraeglichkeit;  ///< sd_vertraeglichkeit: "OK" / "NOK"
    QString eierfarbe;         ///< sd_eierfarbe
};

#endif // HUHN_H
