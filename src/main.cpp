#include <QApplication>
#include <QFile>
#include <QTextCodec>
#include <QDebug>
#include "mainwindow.h"
#include "database/databasemanager.h"
#include "web/webserver.h"
#include "utils/logger.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qDebug() << "Step 1: Application created";

    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    qDebug() << "Step 2: Codec set";

    QFile styleFile(":/resources/style.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(styleFile.readAll());
        a.setStyleSheet(styleSheet);
        styleFile.close();
        qDebug() << "Step 3: Style loaded";
    } else {
        qDebug() << "Step 3: Style file not found";
    }

    qDebug() << "Step 4: Skipping logger initialization...";
    // Logger::instance()->init("exam_system.log");  // 暂时注释掉
    qDebug() << "Step 4: Logger skipped";

    qDebug() << "Step 5: Initializing database...";
    if (!DatabaseManager::instance().init("exam_database.db")) {
        qDebug() << "Failed to initialize database!";
    }

    qDebug() << "Step 6: Skipping web server...";
    WebServer::instance()->start(8080);

    qDebug() << "Step 7: About to create main window...";
    MainWindow w;
    qDebug() << "Step 8: Main window created, about to show...";
    w.show();
    qDebug() << "Step 9: Main window shown, entering event loop...";

    return a.exec();
}
