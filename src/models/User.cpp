#include "User.h"

User::User(int id, const QString& username, const QString& password,
           const QString& realName, UserRole role, const QString& phone,
           UserStatus status, const QDateTime& createdAt)
    : m_id(id), m_username(username), m_password(password),
      m_realName(realName), m_role(role), m_phone(phone),
      m_status(status), m_createdAt(createdAt) {}

QString User::roleToString(UserRole role) {
    switch (role) {
        case UserRole::Admin: return "管理员";
        case UserRole::Normal: return "普通用户";
        default: return "未知";
    }
}

QString User::statusToString(UserStatus status) {
    switch (status) {
        case UserStatus::Enabled: return "启用";
        case UserStatus::Disabled: return "禁用";
        default: return "未知";
    }
}
