#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <memory>

class DatabaseManager {
public:
    static DatabaseManager& instance();
    
    bool initialize(const QString& dbPath = "seat_management.db");
    bool isConnected() const;
    QSqlDatabase& database();
    
    bool executeScript(const QString& scriptPath);
    QSqlQuery createQuery();
    
    // 禁用拷贝
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

private:
    DatabaseManager() = default;
    ~DatabaseManager();
    
    bool createTables();
    bool insertInitialData();
    
    QSqlDatabase m_database;
    bool m_connected = false;
};

#endif // DATABASEMANAGER_H
