#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("2048");

    MainWindow window;
    window.resize(400, 500);
    window.show();

    return app.exec();
}
