#include "DatabaseManager.h"
#include "Logger.h"
#include "PasswordHelper.h"
#include <QFile>
#include <QTextStream>
#include <QCoreApplication>
#include <QDir>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::~DatabaseManager() {
    if (m_database.isOpen()) {
        m_database.close();
    }
}

bool DatabaseManager::initialize(const QString& dbPath) {
    if (m_connected) {
        return true;
    }

    m_database = QSqlDatabase::addDatabase("QSQLITE");
    m_database.setDatabaseName(dbPath);

    if (!m_database.open()) {
        Logger::error("DatabaseManager", "无法打开数据库: " + m_database.lastError().text());
        return false;
    }

    // 启用外键约束
    QSqlQuery query(m_database);
    query.exec("PRAGMA foreign_keys = ON");

    // 创建表结构
    if (!createTables()) {
        Logger::error("DatabaseManager", "创建表结构失败");
        return false;
    }

    // 插入初始数据
    if (!insertInitialData()) {
        Logger::warning("DatabaseManager", "插入初始数据时出现警告");
    }

    m_connected = true;
    Logger::info("DatabaseManager", "数据库初始化成功");
    return true;
}

bool DatabaseManager::isConnected() const {
    return m_connected && m_database.isOpen();
}

QSqlDatabase& DatabaseManager::database() {
    return m_database;
}

QSqlQuery DatabaseManager::createQuery() {
    return QSqlQuery(m_database);
}

bool DatabaseManager::createTables() {
    QSqlQuery query(m_database);

    // 用户表
    QString createUsersTable = R"(
        CREATE TABLE IF NOT EXISTS users (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            username VARCHAR(50) UNIQUE NOT NULL,
            password VARCHAR(255) NOT NULL,
            real_name VARCHAR(50),
            role INTEGER DEFAULT 0,
            phone VARCHAR(20),
            status INTEGER DEFAULT 1,
            created_at DATETIME DEFAULT (datetime('now','localtime'))
        )
    )";

    if (!query.exec(createUsersTable)) {
        Logger::error("DatabaseManager", "创建users表失败: " + query.lastError().text());
        return false;
    }

    // 区域表
    QString createAreasTable = R"(
        CREATE TABLE IF NOT EXISTS areas (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name VARCHAR(100) NOT NULL,
            description TEXT,
            capacity INTEGER DEFAULT 0,
            status INTEGER DEFAULT 1,
            created_at DATETIME DEFAULT (datetime('now','localtime'))
        )
    )";

    if (!query.exec(createAreasTable)) {
        Logger::error("DatabaseManager", "创建areas表失败: " + query.lastError().text());
        return false;
    }

    // 座位表
    QString createSeatsTable = R"(
        CREATE TABLE IF NOT EXISTS seats (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            area_id INTEGER NOT NULL,
            seat_number VARCHAR(20) NOT NULL,
            status INTEGER DEFAULT 0,
            description TEXT,
            created_at DATETIME DEFAULT (datetime('now','localtime')),
            FOREIGN KEY (area_id) REFERENCES areas(id) ON DELETE CASCADE
        )
    )";

    if (!query.exec(createSeatsTable)) {
        Logger::error("DatabaseManager", "创建seats表失败: " + query.lastError().text());
        return false;
    }

    // 预约表
    QString createReservationsTable = R"(
        CREATE TABLE IF NOT EXISTS reservations (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER NOT NULL,
            seat_id INTEGER NOT NULL,
            start_time DATETIME NOT NULL,
            end_time DATETIME NOT NULL,
            status INTEGER DEFAULT 0,
            check_in_time DATETIME,
            created_at DATETIME DEFAULT (datetime('now','localtime')),
            FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
            FOREIGN KEY (seat_id) REFERENCES seats(id) ON DELETE CASCADE
        )
    )";

    if (!query.exec(createReservationsTable)) {
        Logger::error("DatabaseManager", "创建reservations表失败: " + query.lastError().text());
        return false;
    }

    // 操作日志表
    QString createLogsTable = R"(
        CREATE TABLE IF NOT EXISTS operation_logs (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            user_id INTEGER,
            username VARCHAR(50),
            action VARCHAR(50) NOT NULL,
            target_type VARCHAR(50),
            target_id INTEGER,
            detail TEXT,
            created_at DATETIME DEFAULT (datetime('now','localtime'))
        )
    )";

    if (!query.exec(createLogsTable)) {
        Logger::error("DatabaseManager", "创建operation_logs表失败: " + query.lastError().text());
        return false;
    }

    // 创建索引
    query.exec("CREATE INDEX IF NOT EXISTS idx_seats_area ON seats(area_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_reservations_user ON reservations(user_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_reservations_seat ON reservations(seat_id)");
    query.exec("CREATE INDEX IF NOT EXISTS idx_reservations_status ON reservations(status)");

    return true;
}

bool DatabaseManager::insertInitialData() {
    QSqlQuery query(m_database);

    // 检查是否已有管理员账号
    query.prepare("SELECT COUNT(*) FROM users WHERE username = 'admin'");
    if (query.exec() && query.next() && query.value(0).toInt() > 0) {
        return true; // 已有数据，跳过初始化
    }

    // 插入默认管理员（使用哈希密码）
    QString adminHashedPassword = PasswordHelper::hashPassword("admin123");
    query.prepare(R"(
        INSERT INTO users (username, password, real_name, role, status)
        VALUES ('admin', :password, '系统管理员', 1, 1)
    )");
    query.bindValue(":password", adminHashedPassword);
    if (!query.exec()) {
        Logger::warning("DatabaseManager", "插入管理员失败: " + query.lastError().text());
    }

    // 插入测试用户（使用哈希密码）
    QString userHashedPassword = PasswordHelper::hashPassword("user123");
    query.prepare(R"(
        INSERT INTO users (username, password, real_name, role, phone, status)
        VALUES ('user', :password, '测试用户', 0, '13800138000', 1)
    )");
    query.bindValue(":password", userHashedPassword);
    query.exec();

    // 插入默认区域
    QStringList areaInserts = {
        "INSERT INTO areas (name, description, capacity, status) VALUES ('A区-静音阅读区', '安静的阅读学习区域，禁止交谈', 20, 1)",
        "INSERT INTO areas (name, description, capacity, status) VALUES ('B区-电脑学习区', '配备电源插座，适合电脑办公', 15, 1)",
        "INSERT INTO areas (name, description, capacity, status) VALUES ('C区-讨论交流区', '允许小声讨论，适合小组学习', 12, 1)"
    };

    for (const auto& sql : areaInserts) {
        query.exec(sql);
    }

    // 插入默认座位
    QStringList seatInserts = {
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (1, 'A-01', 0, '靠窗位置')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (1, 'A-02', 0, '靠窗位置')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (1, 'A-03', 0, NULL)",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (1, 'A-04', 0, NULL)",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (1, 'A-05', 3, '设备维护中')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (2, 'B-01', 0, '带电源插座')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (2, 'B-02', 0, '带电源插座')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (2, 'B-03', 0, '带电源插座')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (2, 'B-04', 0, NULL)",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (3, 'C-01', 0, '4人桌')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (3, 'C-02', 0, '4人桌')",
        "INSERT INTO seats (area_id, seat_number, status, description) VALUES (3, 'C-03', 0, '2人桌')"
    };

    for (const auto& sql : seatInserts) {
        query.exec(sql);
    }

    Logger::info("DatabaseManager", "初始数据插入完成");
    return true;
}

bool DatabaseManager::executeScript(const QString& scriptPath) {
    QFile file(scriptPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        Logger::error("DatabaseManager", "无法打开脚本文件: " + scriptPath);
        return false;
    }

    QTextStream in(&file);
    QString script = in.readAll();
    file.close();

    QStringList statements = script.split(';', Qt::SkipEmptyParts);
    QSqlQuery query(m_database);

    for (const QString& statement : statements) {
        QString trimmed = statement.trimmed();
        if (trimmed.isEmpty() || trimmed.startsWith("--")) {
            continue;
        }
        if (!query.exec(trimmed)) {
            Logger::warning("DatabaseManager", "执行语句失败: " + query.lastError().text());
        }
    }

    return true;
}
