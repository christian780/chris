#include "dbase_m.h"


DatabaseManager::DatabaseManager(QObject* parent) : QObject(parent) {}

DatabaseManager::~DatabaseManager()
{
    if (m_db.isOpen())
        m_db.close();
}

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connect(DbType type, const QString& dbName,
                              const QString& host, int port,
                              const QString& username, const QString& password)
{
    if (m_db.isOpen()) m_db.close();

    switch (type) {
    case DbType::SQLite:
        m_db = QSqlDatabase::addDatabase("QSQLITE");
        m_db.setDatabaseName(dbName);
        break;

    case DbType::MySQL:
        m_db = QSqlDatabase::addDatabase("QMYSQL");
        m_db.setHostName(host);
        m_db.setPort(port);
        m_db.setUserName(username);
        m_db.setPassword(password);
        m_db.setDatabaseName(dbName);
        break;
    }

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        qCritical() << "[DB ERROR]" << m_lastError;
        return false;
    }

    qDebug() << "[DB] Connection opened successfully";
    return true;
}

QSqlDatabase& DatabaseManager::db()
{
    return m_db;
}

QString DatabaseManager::lastError() const
{
    return m_lastError;
}
