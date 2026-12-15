#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QList>
#include <QMainWindow>

class Database;
class QAction;
class QIcon;
class QMenu;
class QToolBar;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief Hauptfenster des Hühnermanagers.
 *
 * Enthält Menüleiste, Symbolleiste und Statusleiste.
 * Aktiv sind: Hühnerverwaltung und Legeleistung.
 * Die Erweiterungen (e) sind sichtbar, aber deaktiviert.
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /// db: geöffnete Datenbank (muss länger leben als das Fenster)
    explicit MainWindow(Database *db, QWidget *parent = nullptr);
    ~MainWindow();

    /// Fenster in der Bildschirmmitte positionieren
    void zentrieren();

private slots:
    // --- Hühnerverwaltung ---
    void onStammdatenVerwalten();
    void onBestandslisteDrucken();

    // --- Legeleistung ---
    void onLegemessungStarten();
    void onLegeleistungErfassen();
    void onLegemessungAbschliessen();

private:
    /// Menüleiste aufbauen (aktive Punkte + deaktivierte Erweiterungen)
    void erstelleMenues();

    /// Symbolleiste aufbauen (verwendet dieselben Menüs wie die Menüleiste)
    void erstelleSymbolleiste();

    /// Zentrales Widget (vorerst nur ein Hühnerbild)
    void erstelleZentraleAnsicht();

    /// Erzeugt ein Symbol (Icon) aus einem Emoji-Zeichen
    static QIcon emojiIcon(const QString &emoji);

    /// Legt ein deaktiviertes Erweiterungs-Menü an (sichtbar, nicht benutzbar)
    QMenu *addErweiterungsMenue(const QString &titel);

    /// Platzhalter für noch nicht implementierte Funktionen (Meldung in Statusleiste)
    void zeigePlatzhalter(const QString &funktion, int schritt);

    Ui::MainWindow *ui;
    Database *m_db = nullptr;            ///< Datenbankzugriff (gehört main.cpp)

    QMenu *m_menuHuehner = nullptr;      ///< Hühnerverwaltung
    QMenu *m_menuLege = nullptr;         ///< Legeleistung
    QList<QMenu *> m_erweiterungen;      ///< (e) Fütterung ... Sonstiges

    QAction *m_actStammdaten = nullptr;
    QAction *m_actBestandsliste = nullptr;
    QAction *m_actMessungStarten = nullptr;
    QAction *m_actLegeErfassen = nullptr;
    QAction *m_actMessungAbschliessen = nullptr;

    QToolBar *m_toolBar = nullptr;
};

#endif // MAINWINDOW_H
