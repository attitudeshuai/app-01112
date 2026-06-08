#ifndef PASSWORDHELPER_H
#define PASSWORDHELPER_H

#include <QString>

/**
 * @brief 密码安全工具类
 * 
 * 提供密码哈希和验证功能，使用 SHA-256 算法配合随机盐值
 * 确保密码安全存储，防止明文密码泄露风险
 */
class PasswordHelper {
public:
    /**
     * @brief 对密码进行哈希处理
     * 
     * 使用 SHA-256 算法对密码进行哈希，自动生成随机盐值
     * 返回格式: "salt$hash" (盐值和哈希值以$分隔)
     * 
     * @param password 原始密码
     * @return 哈希后的密码字符串（包含盐值）
     */
    static QString hashPassword(const QString& password);
    
    /**
     * @brief 验证密码是否匹配
     * 
     * 从存储的哈希密码中提取盐值，对输入密码进行相同处理后比对
     * 
     * @param password 用户输入的原始密码
     * @param hashedPassword 数据库中存储的哈希密码（包含盐值）
     * @return true 密码匹配，false 密码不匹配
     */
    static bool verifyPassword(const QString& password, const QString& hashedPassword);
    
private:
    /**
     * @brief 生成随机盐值
     * @param length 盐值长度（字节数）
     * @return 十六进制格式的盐值字符串
     */
    static QString generateSalt(int length = 16);
    
    /**
     * @brief 使用指定盐值对密码进行哈希
     * @param password 原始密码
     * @param salt 盐值
     * @return SHA-256 哈希值（十六进制格式）
     */
    static QString hashWithSalt(const QString& password, const QString& salt);
    
    // 分隔符：用于分隔盐值和哈希值
    static constexpr char SEPARATOR = '$';
};

#endif // PASSWORDHELPER_H
