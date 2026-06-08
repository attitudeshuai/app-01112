#ifndef LOGGER_H
#define LOGGER_H

#include <QString>
#include <QDateTime>

enum class LogLevel {
    Debug,
    Info,
    Warning,
    Error
};

class Logger {
public:
    static void debug(const QString& tag, const QString& message);
    static void info(const QString& tag, const QString& message);
    static void warning(const QString& tag, const QString& message);
    static void error(const QString& tag, const QString& message);

    static void setLogLevel(LogLevel level);
    static LogLevel getLogLevel();

private:
    static void log(LogLevel level, const QString& tag, const QString& message);
    static QString levelToString(LogLevel level);
    
    static LogLevel s_logLevel;
};

#endif // LOGGER_H
