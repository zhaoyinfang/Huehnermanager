#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QAction>
#include <QDebug>
#include <QGuiApplication>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QFont>
#include <QIcon>
#include <QPainter>
#include <QPixmap>
#include <QScreen>
#include <QStatusBar>
#include <QStringList>
#include <QToolBar>
#include <QToolButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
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

void MainWindow::onStammdatenVerwalten()     { zeigePlatzhalter(tr("Stammdaten verwalten"), 8); }
void MainWindow::onBestandslisteDrucken()    { zeigePlatzhalter(tr("Bestandsliste drucken"), 13); }
void MainWindow::onLegemessungStarten()      { zeigePlatzhalter(tr("Legemessung starten"), 10); }
void MainWindow::onLegeleistungErfassen()    { zeigePlatzhalter(tr("Legeleistung erfassen"), 11); }
void MainWindow::onLegemessungAbschliessen() { zeigePlatzhalter(tr("Legemessung abschließen"), 12); }
