#include "dbmanager.h"

#include <QDateTime>
#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

DbManager &DbManager::instance()
{
    static DbManager manager;
    return manager;
}

bool DbManager::open(const QString &filePath, QString *errorMessage)
{
    close();

    m_db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    m_db.setDatabaseName(filePath);

    if (!m_db.open()) {
        if (errorMessage)
            *errorMessage = m_db.lastError().text();
        return false;
    }

    if (!createTables(errorMessage) || !seedData(errorMessage)) {
        m_db.close();
        return false;
    }
    return true;
}

void DbManager::close()
{
    if (m_db.isValid()) {
        m_db.close();
    }
    m_db = QSqlDatabase();
    if (QSqlDatabase::contains(m_connectionName))
        QSqlDatabase::removeDatabase(m_connectionName);
}

QSqlDatabase DbManager::database() const
{
    return m_db;
}

bool DbManager::isOpen() const
{
    return m_db.isValid() && m_db.isOpen();
}

bool DbManager::createTables(QString *errorMessage)
{
    QSqlQuery query(m_db);
     const QStringList statements = {
        QStringLiteral("CREATE TABLE IF NOT EXISTS User ("
                       "ID TEXT PRIMARY KEY, FULLNAME TEXT NOT NULL, "
                       "USERNAME TEXT NOT NULL UNIQUE, PASSWORD TEXT NOT NULL)"),
        QStringLiteral("CREATE TABLE IF NOT EXISTS Patient ("
                       "ID TEXT PRIMARY KEY, ID_CARD TEXT NOT NULL UNIQUE, NAME TEXT NOT NULL, "
                       "SEX INTEGER NOT NULL DEFAULT 0, DOB TEXT, HEIGHT REAL DEFAULT 0, "
                       "WEIGHT REAL DEFAULT 0, MOBILEPHONE TEXT, AGE INTEGER DEFAULT 0, "
                       "CREATEDTIMESTAMP TEXT)")
    };

    for (const QString &sql : statements) {
        if (!query.exec(sql)) {
            if (errorMessage)
                *errorMessage = query.lastError().text();
            return false;
        }
    }
    return true;
}

bool DbManager::seedData(QString *errorMessage)
{
    QSqlQuery query(m_db);

    if (!query.exec(QStringLiteral("SELECT COUNT(*) FROM User")) || !query.next()) {
        if (errorMessage)
            *errorMessage = query.lastError().text();
        return false;
    }
    if (query.value(0).toInt() == 0) {
        if (!query.exec(QStringLiteral(
                "INSERT INTO User (ID, FULLNAME, USERNAME, PASSWORD) "
                "VALUES ('U001', '管理员', 'admin', '123456')"))) {
            if (errorMessage)
                *errorMessage = query.lastError().text();
            return false;
        }
    }

    if (!query.exec(QStringLiteral("SELECT COUNT(*) FROM Patient")) || !query.next()) {
        if (errorMessage)
            *errorMessage = query.lastError().text();
        return false;
    }
    if (query.value(0).toInt() == 0) {
        const QString now = QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"));
        const QStringList patients = {
            QStringLiteral("INSERT INTO Patient VALUES ('P001','441900199001011234','张伟',1,'1990-01-01',175.5,70.0,'13800138001',36,'%1')").arg(now),
            QStringLiteral("INSERT INTO Patient VALUES ('P002','441900199505124567','李娜',0,'1995-05-12',162.0,52.5,'13900139002',31,'%1')").arg(now),
            QStringLiteral("INSERT INTO Patient VALUES ('P003','441900198803037890','王强',1,'1988-03-03',180.0,82.0,'13700137003',38,'%1')").arg(now),
            QStringLiteral("INSERT INTO Patient VALUES ('P004','441900200010108765','陈静',0,'2000-10-10',158.5,48.0,'13600136004',26,'%1')").arg(now),
            QStringLiteral("INSERT INTO Patient VALUES ('P005','441900197707074321','刘洋',1,'1977-07-07',172.0,75.0,'13500135005',49,'%1')").arg(now)
        };
        for (const QString &sql : patients) {
            if (!query.exec(sql)) {
                if (errorMessage)
                    *errorMessage = query.lastError().text();
                return false;
            }
        }
    }
    return true;
}

