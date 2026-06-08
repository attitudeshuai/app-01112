#include "PasswordHelper.h"
#include <QCryptographicHash>
#include <QRandomGenerator>
#include <QByteArray>

QString PasswordHelper::hashPassword(const QString& password) {
    // 生成随机盐值
    QString salt = generateSalt();
    
    // 计算哈希
    QString hash = hashWithSalt(password, salt);
    
    // 返回格式: salt$hash
    return salt + SEPARATOR + hash;
}

bool PasswordHelper::verifyPassword(const QString& password, const QString& hashedPassword) {
    // 检查是否为旧格式（明文密码 - 用于向后兼容迁移期）
    // 如果存储的密码不包含分隔符，说明是明文密码（旧格式）
    if (!hashedPassword.contains(SEPARATOR)) {
        // 警告：这是为了向后兼容，生产环境应该迁移所有密码
        return password == hashedPassword;
    }
    
    // 分割盐值和哈希值
    int separatorIndex = hashedPassword.indexOf(SEPARATOR);
    if (separatorIndex < 0) {
        return false;
    }
    
    QString salt = hashedPassword.left(separatorIndex);
    QString storedHash = hashedPassword.mid(separatorIndex + 1);
    
    // 使用相同的盐值计算输入密码的哈希
    QString computedHash = hashWithSalt(password, salt);
    
    // 比较哈希值（使用常数时间比较防止时序攻击）
    if (storedHash.length() != computedHash.length()) {
        return false;
    }
    
    int result = 0;
    for (int i = 0; i < storedHash.length(); ++i) {
        result |= (storedHash.at(i).unicode() ^ computedHash.at(i).unicode());
    }
    
    return result == 0;
}

QString PasswordHelper::generateSalt(int length) {
    QByteArray saltBytes;
    saltBytes.reserve(length);
    
    QRandomGenerator* generator = QRandomGenerator::global();
    for (int i = 0; i < length; ++i) {
        saltBytes.append(static_cast<char>(generator->bounded(256)));
    }
    
    // 转换为十六进制字符串
    return QString(saltBytes.toHex());
}

QString PasswordHelper::hashWithSalt(const QString& password, const QString& salt) {
    // 组合密码和盐值
    QString combined = salt + password;
    
    // 使用 SHA-256 进行哈希
    QByteArray data = combined.toUtf8();
    QByteArray hash = QCryptographicHash::hash(data, QCryptographicHash::Sha256);
    
    // 转换为十六进制字符串
    return QString(hash.toHex());
}
