#ifndef BESTANDSLISTE_H
#define BESTANDSLISTE_H

#include <QCoreApplication>
#include <QDate>
#include <QList>
#include <QString>

#include "huhn.h"

/**
 * Erzeugt die jährliche Bestandsliste für das Veterinäramt.
 * Nur Stammdaten, ohne Legeleistung und Eiergewicht; je Huhn eine Zeile.
 */
class Bestandsliste
{
    // erlaubt tr() in einer Klasse ohne QObject (für die Übersetzung)
    Q_DECLARE_TR_FUNCTIONS(Bestandsliste)

public:
    /// Baut die Liste als HTML-Tabelle (eine Zeile pro Huhn)
    static QString erzeugeHtml(const QList<Huhn> &huehner, const QDate &stichtag);

    /// Schreibt die Liste als PDF (A4 quer). Gibt true bei Erfolg zurück.
    static bool speichereAlsPdf(const QList<Huhn> &huehner, const QString &dateiPfad);
};

#endif // BESTANDSLISTE_H
