#include "bestandsliste.h"

#include <QFileInfo>
#include <QMarginsF>
#include <QPageLayout>
#include <QPageSize>
#include <QPrinter>
#include <QStringList>
#include <QTextDocument>

QString Bestandsliste::erzeugeHtml(const QList<Huhn> &huehner, const QDate &stichtag)
{
    QString h;
    h += QStringLiteral("<html><body style=\"font-family:sans-serif; font-size:8pt;\">");
    h += QStringLiteral("<h2>%1</h2>").arg(tr("Bestandsliste - Hühnerzuchtverein").toHtmlEscaped());
    h += QStringLiteral("<p>%1: %2 &nbsp;&nbsp;&nbsp; %3: %4</p>")
             .arg(tr("Stichtag").toHtmlEscaped(), stichtag.toString("dd.MM.yyyy"),
                  tr("Anzahl Tiere").toHtmlEscaped(), QString::number(huehner.size()));

    h += QStringLiteral("<table border=\"1\" cellspacing=\"0\" cellpadding=\"3\" width=\"100%\">");

    // Kopfzeile (11 Spalten, ohne Legeleistung und Eiergewicht)
    const QStringList kopf = {
        tr("Ring-Nr."), tr("Name"), tr("Schlupfdatum"), tr("Rasse"), tr("Geschlecht"),
        tr("Stamm"), tr("Federfarbe"), tr("Kammfarbe"), tr("Gewicht (g)"),
        tr("Verträglichkeit"), tr("Eierfarbe")
    };
    h += QStringLiteral("<tr bgcolor=\"#dddddd\">");
    for (const QString &s : kopf)
        h += QStringLiteral("<th>%1</th>").arg(s.toHtmlEscaped());
    h += QStringLiteral("</tr>");

    // Eine Zeile pro Huhn
    for (const Huhn &x : huehner) {
        const QStringList zellen = {
            x.ringNr, x.name, x.schlupfdatum.toString("dd.MM.yyyy"), x.rasse, x.geschlecht,
            x.stamm, x.federfarbe, x.kammfarbe, QString::number(x.gewicht),
            x.vertraeglichkeit, x.eierfarbe
        };
        h += QStringLiteral("<tr>");
        for (const QString &s : zellen)
            h += QStringLiteral("<td>%1</td>").arg(s.toHtmlEscaped());   // Sonderzeichen entschärfen
        h += QStringLiteral("</tr>");
    }

    h += QStringLiteral("</table></body></html>");
    return h;
}

bool Bestandsliste::speichereAlsPdf(const QList<Huhn> &huehner, const QString &dateiPfad)
{
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);        // PDF-Datei statt echtem Drucker
    printer.setOutputFileName(dateiPfad);

    // A4 quer, damit die 11 Spalten auf ein Blatt passen
    printer.setPageLayout(QPageLayout(QPageSize(QPageSize::A4), QPageLayout::Landscape,
                                      QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter));

    QTextDocument doc;
    doc.setHtml(erzeugeHtml(huehner, QDate::currentDate()));
    doc.print(&printer);                                 // schreibt das PDF

    return QFileInfo(dateiPfad).size() > 0;              // Datei existiert und ist nicht leer
}
