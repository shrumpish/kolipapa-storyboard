#include <QApplication>
#include <QDir>
#include <QStandardPaths>
#include "ui/MainWindow.h"

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    MainWindow win(dir + "/project.sbd");
    win.show();
    return app.exec();
}
