#include "Mono.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    Mono window;
    window.show();
    return app.exec();
}
