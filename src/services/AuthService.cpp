#include "AuthService.h"
#include "UserRepository.h"
#include "Logger.h"
#include "PasswordHelper.h"

AuthService& AuthService::instance() {
    static AuthService instance;
    return instance;
}

bool AuthService::login(const QString& username, const QString& password) {
    auto userOpt = UserRepository::instance().findByUsername(username);
    if (!userOpt) {
        Logger::warning("AuthService", QString("登录失败: 用户不存在 - %1").arg(username));
        return false;
    }

    User user = userOpt.value();
    if (!user.isEnabled()) {
        Logger::warning("AuthService", QString("登录失败: 用户已禁用 - %1").arg(username));
        return false;
    }

    if (!PasswordHelper::verifyPassword(password, user.getPassword())) {
        Logger::warning("AuthService", QString("登录失败: 密码错误 - %1").arg(username));
        return false;
    }

    m_currentUser = std::make_unique<User>(user);
    Logger::info("AuthService", QString("用户登录成功: %1").arg(username));
    return true;
}

void AuthService::logout() {
    if (m_currentUser) {
        Logger::info("AuthService", QString("用户登出: %1").arg(m_currentUser->getUsername()));
        m_currentUser.reset();
    }
}

bool AuthService::isLoggedIn() const {
    return m_currentUser != nullptr;
}

const User* AuthService::getCurrentUser() const {
    return m_currentUser.get();
}

bool AuthService::isAdmin() const {
    return m_currentUser && m_currentUser->isAdmin();
}

bool AuthService::createUser(User& user, QString& errorMsg) {
    // 验证用户名
    if (user.getUsername().isEmpty()) {
        errorMsg = "用户名不能为空";
        return false;
    }

    if (user.getUsername().length() < 3) {
        errorMsg = "用户名长度至少3个字符";
        return false;
    }

    // 检查用户名是否已存在
    auto existing = UserRepository::instance().findByUsername(user.getUsername());
    if (existing) {
        errorMsg = "用户名已存在";
        return false;
    }

    // 验证密码
    if (user.getPassword().isEmpty()) {
        errorMsg = "密码不能为空";
        return false;
    }

    if (user.getPassword().length() < 6) {
        errorMsg = "密码长度至少6个字符";
        return false;
    }

    // 对密码进行哈希处理
    QString hashedPassword = PasswordHelper::hashPassword(user.getPassword());
    user.setPassword(hashedPassword);

    if (!UserRepository::instance().create(user)) {
        errorMsg = "创建用户失败";
        return false;
    }

    return true;
}

bool AuthService::updateUser(const User& user, QString& errorMsg) {
    // 验证用户名
    if (user.getUsername().isEmpty()) {
        errorMsg = "用户名不能为空";
        return false;
    }

    // 检查用户名是否被其他用户占用
    auto existing = UserRepository::instance().findByUsername(user.getUsername());
    if (existing && existing->getId() != user.getId()) {
        errorMsg = "用户名已被使用";
        return false;
    }

    if (!UserRepository::instance().update(user)) {
        errorMsg = "更新用户失败";
        return false;
    }

    return true;
}

bool AuthService::deleteUser(int id, QString& errorMsg) {
    // 不能删除自己
    if (m_currentUser && m_currentUser->getId() == id) {
        errorMsg = "不能删除当前登录用户";
        return false;
    }

    // 不能删除管理员
    auto user = UserRepository::instance().findById(id);
    if (user && user->isAdmin()) {
        errorMsg = "不能删除管理员账号";
        return false;
    }

    if (!UserRepository::instance().remove(id)) {
        errorMsg = "删除用户失败";
        return false;
    }

    return true;
}

QList<User> AuthService::getAllUsers() {
    return UserRepository::instance().findAll();
}

std::optional<User> AuthService::getUserById(int id) {
    return UserRepository::instance().findById(id);
}
