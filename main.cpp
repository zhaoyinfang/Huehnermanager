#include "formsplash.h"
#include <QApplication>
#include <QWidget>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QWidget mainWindow;
    FormSplash splash;
    QObject::connect(&splash, &FormSplash::fertig, &mainWindow, [&]() { mainWindow.show(); splash.close(); });
    splash.show();
    return app.exec();
}
