#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "bestandsliste.h"
#include "database.h"
#include "legeerfassendialog.h"
#include "stammdatenwindow.h"

#include <QAction>
#include <QDate>
#include <QDebug>
#include <QDesktopServices>
#include <QFileDialog>
#include <QGuiApplication>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QFont>
#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QScreen>
#include <QStatusBar>
#include <QStringList>
#include <QToolBar>
#include <QToolButton>
#include <QUrl>

MainWindow::MainWindow(Database *db, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_db(db)
{
    ui->setupUi(this);

    erstelleMenues();
    erstelleSymbolleiste();
    erstelleZentraleAnsicht();

    statusBar()->showMessage(tr("Bereit"));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::zentrieren()
{
    const QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen)
        return;
    move(screen->availableGeometry().center() - rect().center());
}

// ---------------------------------------------------------------------------
// Menüleiste
// ---------------------------------------------------------------------------
void MainWindow::erstelleMenues()
{
    // --- Hühnerverwaltung (aktiv) ---
    m_menuHuehner = menuBar()->addMenu(tr("Hühnerverwaltung"));
    m_actStammdaten    = m_menuHuehner->addAction(tr("Stammdaten verwalten"));
    m_actBestandsliste = m_menuHuehner->addAction(tr("Bestandsliste drucken"));

    connect(m_actStammdaten,    &QAction::triggered, this, &MainWindow::onStammdatenVerwalten);
    connect(m_actBestandsliste, &QAction::triggered, this, &MainWindow::onBestandslisteDrucken);

    // --- Legeleistung (aktiv) ---
    m_menuLege = menuBar()->addMenu(tr("Legeleistung"));
    m_actMessungStarten      = m_menuLege->addAction(tr("Legemessung starten"));
    m_actLegeErfassen        = m_menuLege->addAction(tr("Legeleistung erfassen"));
    m_actMessungAbschliessen = m_menuLege->addAction(tr("Legemessung abschließen"));

    connect(m_actMessungStarten,      &QAction::triggered, this, &MainWindow::onLegemessungStarten);
    connect(m_actLegeErfassen,        &QAction::triggered, this, &MainWindow::onLegeleistungErfassen);
    connect(m_actMessungAbschliessen, &QAction::triggered, this, &MainWindow::onLegemessungAbschliessen);

    // --- Sprachwechsel ---
    QMenu *menuSprache = menuBar()->addMenu(tr("Sprache"));
    QAction *actionDeutsch = menuSprache->addAction(tr("Deutsch"));
    QAction *actionEnglisch = menuSprache->addAction(tr("Englisch"));

    QMenu *menuHuehner = m_menuHuehner;
    QMenu *menuLege = m_menuLege;

    connect(actionDeutsch, &QAction::triggered, this, [=]() {
        menuHuehner->setTitle(QStringLiteral("Hühnerverwaltung"));
        menuLege->setTitle(QStringLiteral("Legeleistung"));
        menuSprache->setTitle(QStringLiteral("Sprache"));
    });
    connect(actionEnglisch, &QAction::triggered, this, [=]() {
        menuHuehner->setTitle(QStringLiteral("Chicken Management"));
        menuLege->setTitle(QStringLiteral("Egg-Laying"));
        menuSprache->setTitle(QStringLiteral("Language"));
    });

    // --- Erweiterungen (e): sichtbar, aber nicht benutzbar ---
    addErweiterungsMenue(tr("Fütterung"));
    addErweiterungsMenue(tr("Zucht"));
    addErweiterungsMenue(tr("Krankheiten"));
    addErweiterungsMenue(tr("Medikamentengabe"));
    addErweiterungsMenue(tr("Pflege"));
    addErweiterungsMenue(tr("Tierarzt"));
    addErweiterungsMenue(tr("Sonstiges"));
}

QMenu *MainWindow::addErweiterungsMenue(const QString &titel)
{
    QMenu *menu = menuBar()->addMenu(titel);
    menu->setEnabled(false);   // ausgegraut, nicht anklickbar
    menu->menuAction()->setToolTip(tr("Erweiterung - noch nicht verfügbar"));
    m_erweiterungen.append(menu);
    return menu;
}

// ---------------------------------------------------------------------------
// Symbolleiste
// ---------------------------------------------------------------------------
void MainWindow::erstelleSymbolleiste()
{
    m_toolBar = addToolBar(tr("Hauptleiste"));
    m_toolBar->setMovable(false);
    m_toolBar->setIconSize(QSize(32, 32));
    m_toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);   // nur Symbole, Text als Tooltip

    // Symbole und Tooltips der aktiven Aktionen (gelten auch für die Menüeinträge)
    m_actStammdaten->setIcon(emojiIcon(QStringLiteral("\U0001F4CB")));          // Klemmbrett
    m_actBestandsliste->setIcon(emojiIcon(QStringLiteral("\U0001F5A8")));       // Drucker
    m_actMessungStarten->setIcon(emojiIcon(QStringLiteral("\u25B6\uFE0F")));    // Start
    m_actLegeErfassen->setIcon(emojiIcon(QStringLiteral("\U0001F95A")));        // Ei
    m_actMessungAbschliessen->setIcon(emojiIcon(QStringLiteral("\u2705")));     // Haken

    m_actStammdaten->setToolTip(tr("Stammdaten verwalten"));
    m_actBestandsliste->setToolTip(tr("Bestandsliste drucken"));
    m_actMessungStarten->setToolTip(tr("Legemessung starten"));
    m_actLegeErfassen->setToolTip(tr("Legeleistung erfassen"));
    m_actMessungAbschliessen->setToolTip(tr("Legemessung abschließen"));

    // Gruppe 1: Hühnerverwaltung
    m_toolBar->addAction(m_actStammdaten);
    m_toolBar->addAction(m_actBestandsliste);
    m_toolBar->addSeparator();

    // Gruppe 2: Legeleistung
    m_toolBar->addAction(m_actMessungStarten);
    m_toolBar->addAction(m_actLegeErfassen);
    m_toolBar->addAction(m_actMessungAbschliessen);
    m_toolBar->addSeparator();

    // Gruppe 3: nur "Sonstiges" (e) - sichtbar, aber deaktiviert
    // (unabhängig von der Menüleiste, kennt m_erweiterungen nicht)
    QAction *sonstiges = m_toolBar->addAction(emojiIcon(QStringLiteral("\u22EF")), tr("Sonstiges"));
    sonstiges->setEnabled(false);   // ausgegraut, nicht anklickbar
    sonstiges->setToolTip(tr("Sonstiges (Erweiterung - noch nicht verfügbar)"));
}

QIcon MainWindow::emojiIcon(const QString &emoji)
{
    // Emoji-Zeichen auf ein transparentes Pixmap zeichnen und als Icon verwenden
    QPixmap pm(64, 64);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    QFont f = p.font();
    f.setPixelSize(44);
    p.setFont(f);
    p.drawText(pm.rect(), Qt::AlignCenter, emoji);
    p.end();
    return QIcon(pm);
}

// ---------------------------------------------------------------------------
// Zentrale Ansicht (vorerst leer; später kommen hier die Stammdaten-Tabelle usw. hin)
// ---------------------------------------------------------------------------
void MainWindow::erstelleZentraleAnsicht()
{
    auto *leer = new QWidget(this);
    leer->setStyleSheet(QStringLiteral("background-color: #fdf6e3;"));
    setCentralWidget(leer);
}

// ---------------------------------------------------------------------------
// Slots (Platzhalter - werden in späteren Schritten gefüllt)
// ---------------------------------------------------------------------------
void MainWindow::zeigePlatzhalter(const QString &funktion, int schritt)
{
    qDebug() << "Menü gewählt:" << funktion;
    statusBar()->showMessage(
        tr("%1 - wird in Schritt %2 umgesetzt").arg(funktion).arg(schritt), 5000);
}

void MainWindow::onStammdatenVerwalten()
{
    auto *stammdatenFenster = new StammdatenWindow(this);
    stammdatenFenster->setGeometry(this->frameGeometry());
    stammdatenFenster->setAttribute(Qt::WA_DeleteOnClose);
    stammdatenFenster->show();
}

// Bestandsliste für das Veterinäramt als PDF speichern
void MainWindow::onBestandslisteDrucken()
{
    // 1. Daten aus der Datenbank holen
    const QList<Huhn> huehner = m_db->alleHuehner();
    if (huehner.isEmpty()) {
        QMessageBox::information(this, tr("Bestandsliste"), tr("Es sind keine Hühner erfasst."));
        return;
    }

    // 2. Speicherort wählen (Vorschlag: Bestandsliste_<Datum>.pdf)
    QString pfad = QFileDialog::getSaveFileName(
        this, tr("Bestandsliste speichern"),
        QStringLiteral("Bestandsliste_%1.pdf").arg(QDate::currentDate().toString("yyyy-MM-dd")),
        tr("PDF-Dateien (*.pdf)"));
    if (pfad.isEmpty())
        return;                                    // Abbruch durch den Benutzer
    if (!pfad.endsWith(QLatin1String(".pdf"), Qt::CaseInsensitive))
        pfad += QLatin1String(".pdf");

    // 3. PDF erzeugen und öffnen
    if (Bestandsliste::speichereAlsPdf(huehner, pfad)) {
        statusBar()->showMessage(tr("Bestandsliste gespeichert: %1").arg(pfad), 5000);
        QDesktopServices::openUrl(QUrl::fromLocalFile(pfad));
    } else {
        QMessageBox::warning(this, tr("Bestandsliste"),
                             tr("Die PDF-Datei konnte nicht erstellt werden."));
    }
}

void MainWindow::onLegemessungStarten()
{
    // Sicherheitsabfrage: das Löschen kann nicht rückgängig gemacht werden
    const auto antwort = QMessageBox::question(
        this, tr("Legemessung starten"),
        tr("Alle bisherigen Legemessdaten werden gelöscht.\n"
           "Möchten Sie eine neue Messung starten?"),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (antwort != QMessageBox::Yes)
        return;

    QString fehler;
    if (!m_db->legedatenLeeren(&fehler)) {
        QMessageBox::critical(this, tr("Legemessung starten"),
                              tr("Die Legedaten konnten nicht gelöscht werden:\n%1").arg(fehler));
        return;
    }

    QMessageBox::information(this, tr("Legemessung starten"),
                             tr("Die neue Legemessung wurde gestartet."));
}

void MainWindow::onLegeleistungErfassen()
{
    LegeErfassenDialog dialog(m_db, this);
    dialog.exec();
}

void MainWindow::onLegemessungAbschliessen()
{
    const auto antwort = QMessageBox::question(
        this,
        tr("Legemessung abschließen"),
        tr("Die Legedaten werden jetzt ausgewertet und in die "
           "Stammdaten übertragen.\n"
           "Vorhandene Werte für Legeleistung und Eiergewicht werden "
           "überschrieben. Fortfahren?"));

    if (antwort != QMessageBox::Yes)
        return;

    QString fehler;
    Database db;
    if (!db.oeffnen(&fehler)) {
        QMessageBox::critical(this, tr("Datenbankfehler"), fehler);
        return;
    }

    const bool ok = db.legemessungAbschliessen(&fehler);
    db.schliessen();

    if (ok) {
        QMessageBox::information(this, tr("Legemessung abschließen"),
                                 tr("Die Legemessung wurde erfolgreich ausgewertet."));
    } else {
        QMessageBox::critical(this, tr("Fehler bei der Auswertung"), fehler);
    }
}
