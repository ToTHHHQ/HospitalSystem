#include "dbmanager.h"
#include "loginwindow.h"
#include "mainwindow.h"

#include <QApplication>
#include <QDir>
#include <QFont>
#include <QLibraryInfo>
#include <QLocale>
#include <QMessageBox>
#include <QTranslator>
#include <QProcessEnvironment>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("HospitalSystem"));

    QTranslator qtTranslator;
    if (qtTranslator.load(QLocale(QLocale::Chinese, QLocale::China), QStringLiteral("qt"),
                          QStringLiteral("_"), QLibraryInfo::path(QLibraryInfo::TranslationsPath)))
        app.installTranslator(&qtTranslator);
    QApplication::setStyle(QStyleFactory::create(QStringLiteral("windowsvista")));

    QFont appFont(QStringLiteral("Microsoft YaHei UI"));
    appFont.setPointSize(9);
    QApplication::setFont(appFont);

    QString dbPath = QProcessEnvironment::systemEnvironment().value(QStringLiteral("HOSPITAL_DB_PATH"));
    if (dbPath.isEmpty())
        dbPath = QDir(QApplication::applicationDirPath()).filePath(QStringLiteral("hospital.db"));

    QString errorMessage;
    if (!DbManager::instance().open(dbPath, &errorMessage)) {
        QMessageBox::critical(nullptr, QStringLiteral("数据库连接失败"),
                              QStringLiteral("无法打开数据库：%1\n错误信息：%2").arg(dbPath, errorMessage));
        return 1;
    }

    LoginWindow login;
    MainWindow *mainWindow = nullptr;
    QObject::connect(&login, &LoginWindow::loginSucceeded, [&](const QString &fullName) {
        mainWindow = new MainWindow(fullName);
        mainWindow->show();
        login.hide();
    });

    login.show();
    const int result = app.exec();

    delete mainWindow;
    DbManager::instance().close();
    return result;
}


