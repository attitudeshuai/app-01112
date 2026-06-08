#ifndef USERREPOSITORY_H
#define USERREPOSITORY_H

#include "User.h"
#include <QList>
#include <optional>

class UserRepository {
public:
    static UserRepository& instance();

    std::optional<User> findById(int id);
    std::optional<User> findByUsername(const QString& username);
    QList<User> findAll();
    bool create(User& user);
    bool update(const User& user);
    bool remove(int id);
    int count();

    // 禁用拷贝
    UserRepository(const UserRepository&) = delete;
    UserRepository& operator=(const UserRepository&) = delete;

private:
    UserRepository() = default;
    User mapRow(const class QSqlQuery& query);
};

#endif // USERREPOSITORY_H
