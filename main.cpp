#include "formsplash.h"
#include <QApplication>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    FormSplash splash;
    splash.show();
    return app.exec();
}
