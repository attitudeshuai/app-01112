#include "UserRepository.h"
#include "DatabaseManager.h"
#include "Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

UserRepository& UserRepository::instance() {
    static UserRepository instance;
    return instance;
}

std::optional<User> UserRepository::findById(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("SELECT * FROM users WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return mapRow(query);
    }
    return std::nullopt;
}

std::optional<User> UserRepository::findByUsername(const QString& username) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("SELECT * FROM users WHERE username = :username");
    query.bindValue(":username", username);

    if (query.exec() && query.next()) {
        return mapRow(query);
    }
    return std::nullopt;
}

QList<User> UserRepository::findAll() {
    QList<User> users;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    if (query.exec("SELECT * FROM users ORDER BY id")) {
        while (query.next()) {
            users.append(mapRow(query));
        }
    }
    return users;
}

bool UserRepository::create(User& user) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        INSERT INTO users (username, password, real_name, role, phone, status)
        VALUES (:username, :password, :real_name, :role, :phone, :status)
    )");
    query.bindValue(":username", user.getUsername());
    query.bindValue(":password", user.getPassword());
    query.bindValue(":real_name", user.getRealName());
    query.bindValue(":role", static_cast<int>(user.getRole()));
    query.bindValue(":phone", user.getPhone());
    query.bindValue(":status", static_cast<int>(user.getStatus()));

    if (query.exec()) {
        user.setId(query.lastInsertId().toInt());
        Logger::info("UserRepository", QString("创建用户成功: %1").arg(user.getUsername()));
        return true;
    }
    Logger::error("UserRepository", "创建用户失败: " + query.lastError().text());
    return false;
}

bool UserRepository::update(const User& user) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        UPDATE users SET
            username = :username,
            password = :password,
            real_name = :real_name,
            role = :role,
            phone = :phone,
            status = :status
        WHERE id = :id
    )");
    query.bindValue(":id", user.getId());
    query.bindValue(":username", user.getUsername());
    query.bindValue(":password", user.getPassword());
    query.bindValue(":real_name", user.getRealName());
    query.bindValue(":role", static_cast<int>(user.getRole()));
    query.bindValue(":phone", user.getPhone());
    query.bindValue(":status", static_cast<int>(user.getStatus()));

    if (query.exec()) {
        Logger::info("UserRepository", QString("更新用户成功: %1").arg(user.getUsername()));
        return true;
    }
    Logger::error("UserRepository", "更新用户失败: " + query.lastError().text());
    return false;
}

bool UserRepository::remove(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("DELETE FROM users WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec()) {
        Logger::info("UserRepository", QString("删除用户成功: ID=%1").arg(id));
        return true;
    }
    Logger::error("UserRepository", "删除用户失败: " + query.lastError().text());
    return false;
}

int UserRepository::count() {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    if (query.exec("SELECT COUNT(*) FROM users") && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

User UserRepository::mapRow(const QSqlQuery& query) {
    User user;
    user.setId(query.value("id").toInt());
    user.setUsername(query.value("username").toString());
    user.setPassword(query.value("password").toString());
    user.setRealName(query.value("real_name").toString());
    user.setRole(static_cast<UserRole>(query.value("role").toInt()));
    user.setPhone(query.value("phone").toString());
    user.setStatus(static_cast<UserStatus>(query.value("status").toInt()));
    user.setCreatedAt(query.value("created_at").toDateTime());
    return user;
}
