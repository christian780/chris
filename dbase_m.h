#ifndef DBASE_M_H
#define DBASE_M_H

#include <QObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

class DatabaseManager : public QObject
{
    Q_OBJECT

public:
    enum class DbType { SQLite, MySQL };

    static DatabaseManager& instance();  // Singleton access
    bool connect(DbType type,
                 const QString& dbName,
                 const QString& host = QString(),
                 int port = 3306,
                 const QString& username = QString(),
                 const QString& password = QString());

    QSqlDatabase& db();
    QString lastError() const;


    private:
        explicit DatabaseManager(QObject* parent = nullptr);
        ~DatabaseManager();

        DatabaseManager(const DatabaseManager&) = delete;
        DatabaseManager& operator=(const DatabaseManager&) = delete;

        QSqlDatabase m_db;
        QString m_lastError;
    };


#endif // DBASE_M_H
