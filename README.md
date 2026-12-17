# Hühnermanager

![Hühnermanager Logo](images/henne.png)

Desktop-Programm für die Mitglieder eines Hühnerzuchtvereins. Es verwaltet die Stammdaten der Hühner, erfasst die Legeleistung der Hennen und erstellt die jährliche Bestandsliste für das Veterinäramt.

Projektaufgabe, entwickelt mit C++ und Qt (Qt Widgets, Qt Designer) und einer Microsoft-SQL-Server-Datenbank.

**Autor:** Zhaoyin Fang

## Funktionen

- **Splash-Screen** beim Programmstart mit Huhn-Bild (aus der Ressourcendatei), Programmname und Autor. Er schließt sich nach 3 Sekunden selbst, danach erscheint das Hauptfenster.
- **Hühnerverwaltung (Stammdaten)**
  - Hühner anzeigen, hinzufügen, aktualisieren und löschen
  - Datensätze werden in der Tabelle angehakt und dann gelöscht oder aktualisiert
  - Prüfung der Eingaben, z. B. dürfen Rasse und Schlupfdatum nicht leer sein
  - Die Ringnummer ist der Primärschlüssel und lässt sich beim Aktualisieren nicht ändern
- **Legeleistung (legedaten)**
  - *Legemessung starten:* leert die Tabelle `legedaten`
  - *Legeleistung erfassen:* eigenes Fenster für Datum, Ringnummer, Eierzahl und Eiergewicht einer Henne
  - *Legemessung abschließen:* wertet die Legedaten aus und überträgt Jahreslegeleistung und durchschnittliches Eiergewicht in die Stammdaten
- **Bestandsliste als PDF:** ein Blatt mit einer Zeile je Huhn, ohne Legeleistung und Eiergewicht
- **Mehrsprachigkeit:** deutsche und englische Oberfläche (noch nicht fertig)
- **Erweiterungen (e)** im Menü sichtbar, aber nicht benutzbar: Fütterung, Zucht, Krankheiten, Medikamentengabe, Pflege, Tierarzt, Sonstiges

## Berechnung der Legeleistung

Pro Henne gilt:

```
Legeleistung = gezählte Eier * 365 / Anzahl der Zähltage
Eiergewicht  = Summe der Eiergewichte / Summe der gezählten Eier
```

Die Zähltage ergeben sich aus dem ersten bis zum letzten Messdatum (beide Tage eingeschlossen). Die Berechnung läuft über SQL-Anweisungen mit einer Zwischentabelle `legestatistik`, die danach wieder gelöscht wird.

## Datenbank

Die Daten liegen ausnahmslos in einer Microsoft-SQL-Datenbank (`huehnermanager.db`) mit zwei Tabellen:

| Tabelle | Inhalt |
|---|---|
| `stammdaten` | Ein Datensatz je Huhn (Ringnummer, Name, Schlupfdatum, Rasse, Geschlecht, Stamm, Federfarbe, Kammfarbe, Gewicht, Verträglichkeit, Eierfarbe, Legeleistung, Eiergewicht) |
| `legedaten` | Einzelne Zählungen (Datum, Ringnummer, Markierungsfarbe, Anzahl, Gewicht) mit Fremdschlüssel auf `stammdaten` |

Das Skript zur Erstellung stammt aus der Aufgabenstellung.

## Voraussetzungen

- Qt 6.4.2 mit den Modulen Widgets, SQL und PrintSupport
- C++-Compiler passend zum Qt-Kit
- Qt Creator (empfohlen)

## Bauen und Starten

1. `Huehnermanager.pro` in Qt Creator öffnen
2. Kit auswählen und das Projekt bauen
3. Sicherstellen, dass die Datenbankdatei `huehnermanager.db` gefunden wird
4. Programm starten

## Projektstruktur

| Datei | Aufgabe |
|---|---|
| `main.cpp` | Programmstart, Splash-Screen |
| `mainwindow.*` | Hauptfenster mit Menü und Symbolleiste |
| `stammdatenwindow.*` | Fenster zur Hühnerverwaltung |
| `huhnhinzufuegendialog.*` | Dialog zum Hinzufügen eines Huhns |
| `huhnanpassungdialog.*` | Dialog zum Aktualisieren eines Huhns |
| `*.ui` | Oberflächen aus dem Qt Designer |
| Ressourcendatei (`.qrc`) | Bilder und Sprachdateien |


## Bekannte Einschränkungen

- Die SQL-Befehle zum Hinzufügen und Aktualisieren werden als Text zusammengesetzt, nicht mit gebundenen Parametern. Werte mit einfachem Anführungszeichen (z. B. `O'Neil`) lassen sich deshalb nicht speichern. Das ist für dieses Projekt so gewollt.
- Das Projekt wurde nicht automatisiert getestet.
- Die Erweiterungen (e) sind nur als Menüpunkte vorhanden und nicht implementiert.

## Lizenz

Das Projekt wurde im Rahmen einer Weiterbildung entwickelt, keine Lizenz vergeben.
