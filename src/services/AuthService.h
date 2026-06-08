#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include "User.h"
#include <QString>
#include <optional>
#include <memory>

class AuthService {
public:
    static AuthService& instance();

    bool login(const QString& username, const QString& password);
    void logout();
    bool isLoggedIn() const;
    const User* getCurrentUser() const;
    bool isAdmin() const;

    // 用户管理
    bool createUser(User& user, QString& errorMsg);
    bool updateUser(const User& user, QString& errorMsg);
    bool deleteUser(int id, QString& errorMsg);
    QList<User> getAllUsers();
    std::optional<User> getUserById(int id);

    // 禁用拷贝
    AuthService(const AuthService&) = delete;
    AuthService& operator=(const AuthService&) = delete;

private:
    AuthService() = default;
    std::unique_ptr<User> m_currentUser;
};

#endif // AUTHSERVICE_H
