#ifndef DBMANAGER_H
#define DBMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DbManager
{
public:
    static DbManager &instance();

    bool open(const QString &filePath, QString *errorMessage = nullptr);
    void close();
    QSqlDatabase database() const;
    bool isOpen() const;

private:
    DbManager() = default;
    DbManager(const DbManager &) = delete;
    DbManager &operator=(const DbManager &) = delete;

    bool createTables(QString *errorMessage);
    bool seedData(QString *errorMessage);

    QSqlDatabase m_db;
    QString m_connectionName = QStringLiteral("hospital_main");
};

#endif
