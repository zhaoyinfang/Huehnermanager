#ifndef LEGEDATEN_H
#define LEGEDATEN_H

#include <QDate>
#include <QString>

// für Tabelle legedaten
struct Legedaten
{
    QDate datum;                 // lm_datum
    QString ringNr;              // lm_ring_nr
    QString markierungsFarbe;    // lm_markierungs_farbe (optional)
    int anzahl = 0;              // lm_anzahl
    double gesamtGewicht = 0.0;  // lm_gewicht in Gramm
};

#endif
