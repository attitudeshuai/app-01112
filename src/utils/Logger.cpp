#include "Logger.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QDir>

LogLevel Logger::s_logLevel = LogLevel::Debug;

void Logger::debug(const QString& tag, const QString& message) {
    log(LogLevel::Debug, tag, message);
}

void Logger::info(const QString& tag, const QString& message) {
    log(LogLevel::Info, tag, message);
}

void Logger::warning(const QString& tag, const QString& message) {
    log(LogLevel::Warning, tag, message);
}

void Logger::error(const QString& tag, const QString& message) {
    log(LogLevel::Error, tag, message);
}

void Logger::setLogLevel(LogLevel level) {
    s_logLevel = level;
}

LogLevel Logger::getLogLevel() {
    return s_logLevel;
}

void Logger::log(LogLevel level, const QString& tag, const QString& message) {
    if (level < s_logLevel) {
        return;
    }

    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    QString levelStr = levelToString(level);
    QString logMessage = QString("[%1] [%2] [%3] %4")
        .arg(timestamp, levelStr, tag, message);

    // 输出到控制台
    switch (level) {
        case LogLevel::Debug:
            qDebug().noquote() << logMessage;
            break;
        case LogLevel::Info:
            qInfo().noquote() << logMessage;
            break;
        case LogLevel::Warning:
            qWarning().noquote() << logMessage;
            break;
        case LogLevel::Error:
            qCritical().noquote() << logMessage;
            break;
    }

    // 同时写入日志文件
    QDir logsDir("logs");
    if (!logsDir.exists()) {
        logsDir.mkpath(".");
    }

    QString logFileName = QString("logs/app_%1.log")
        .arg(QDate::currentDate().toString("yyyyMMdd"));
    
    QFile logFile(logFileName);
    if (logFile.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&logFile);
        stream << logMessage << "\n";
        logFile.close();
    }
}

QString Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::Debug: return "DEBUG";
        case LogLevel::Info: return "INFO ";
        case LogLevel::Warning: return "WARN ";
        case LogLevel::Error: return "ERROR";
        default: return "?????";
    }
}
