#include "formsplash.h"
#include "mainwindow.h"
#include <QApplication>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    FormSplash splash;
    QObject::connect(&splash, &FormSplash::fertig, &window, [&]() { window.show(); splash.close(); });
    splash.show();
    return app.exec();
}
