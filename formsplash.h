#ifndef FORMSPLASH_H
#define FORMSPLASH_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class FormSplash;
}
QT_END_NAMESPACE

/**
 * @brief Splash-Screen, der beim Programmstart angezeigt wird.
 *
 * Zeigt Programmname, ein Hühnerbild (aus der Ressourcendatei)
 * und den Namen des Autors. Nach SPLASH_DAUER_MS Millisekunden
 * sendet das Fenster das Signal fertig(); main.cpp schließt es dann
 * und zeigt das Hauptfenster.
 */
class FormSplash : public QWidget
{
    Q_OBJECT

public:
    explicit FormSplash(QWidget *parent = nullptr);
    ~FormSplash();

    /// Anzeigedauer in Millisekunden (laut Aufgabe 3 Sekunden)
    static constexpr int SPLASH_DAUER_MS = 3000;

signals:
    /// Wird nach Ablauf der Anzeigedauer gesendet
    void fertig();

protected:
    /// Startet den Timer erst, wenn das Fenster wirklich sichtbar ist
    void showEvent(QShowEvent *event) override;

private:
    /// Fenster in der Bildschirmmitte positionieren
    void zentrieren();

    Ui::FormSplash *ui;
    bool m_timerGestartet = false;
};

#endif // FORMSPLASH_H
