#ifndef USER_H
#define USER_H

#include <QString>
#include <QDateTime>

enum class UserRole {
    Normal = 0,
    Admin = 1
};

enum class UserStatus {
    Disabled = 0,
    Enabled = 1
};

class User {
public:
    User() = default;
    User(int id, const QString& username, const QString& password,
         const QString& realName, UserRole role, const QString& phone,
         UserStatus status, const QDateTime& createdAt);

    // Getters
    int getId() const { return m_id; }
    QString getUsername() const { return m_username; }
    QString getPassword() const { return m_password; }
    QString getRealName() const { return m_realName; }
    UserRole getRole() const { return m_role; }
    QString getPhone() const { return m_phone; }
    UserStatus getStatus() const { return m_status; }
    QDateTime getCreatedAt() const { return m_createdAt; }

    // Setters
    void setId(int id) { m_id = id; }
    void setUsername(const QString& username) { m_username = username; }
    void setPassword(const QString& password) { m_password = password; }
    void setRealName(const QString& realName) { m_realName = realName; }
    void setRole(UserRole role) { m_role = role; }
    void setPhone(const QString& phone) { m_phone = phone; }
    void setStatus(UserStatus status) { m_status = status; }
    void setCreatedAt(const QDateTime& createdAt) { m_createdAt = createdAt; }

    bool isAdmin() const { return m_role == UserRole::Admin; }
    bool isEnabled() const { return m_status == UserStatus::Enabled; }

    static QString roleToString(UserRole role);
    static QString statusToString(UserStatus status);

private:
    int m_id = 0;
    QString m_username;
    QString m_password;
    QString m_realName;
    UserRole m_role = UserRole::Normal;
    QString m_phone;
    UserStatus m_status = UserStatus::Enabled;
    QDateTime m_createdAt;
};

#endif // USER_H
