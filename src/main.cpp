#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QMessageBox>
#include <QLibraryInfo>
#include <QPalette>
#include <QStyleFactory>
#include "DatabaseManager.h"
#include "LoginDialog.h"
#include "MainWindow.h"
#include "Logger.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // 设置应用程序信息
    app.setApplicationName("座位管理系统");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("SeatManagement");

    // 强制使用浅色主题，不跟随系统深色模式
    QPalette lightPalette;
    lightPalette.setColor(QPalette::Window, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::WindowText, QColor("#1E293B"));
    lightPalette.setColor(QPalette::Base, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::AlternateBase, QColor("#F8FAFC"));
    lightPalette.setColor(QPalette::ToolTipBase, QColor("#1E293B"));
    lightPalette.setColor(QPalette::ToolTipText, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::Text, QColor("#1E293B"));
    lightPalette.setColor(QPalette::Button, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::ButtonText, QColor("#1E293B"));
    lightPalette.setColor(QPalette::BrightText, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::Link, QColor("#2563EB"));
    lightPalette.setColor(QPalette::Highlight, QColor("#2563EB"));
    lightPalette.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::Light, QColor("#FFFFFF"));
    lightPalette.setColor(QPalette::Midlight, QColor("#F1F5F9"));
    lightPalette.setColor(QPalette::Dark, QColor("#64748B"));
    lightPalette.setColor(QPalette::Mid, QColor("#94A3B8"));
    lightPalette.setColor(QPalette::Shadow, QColor("#1E293B"));
    app.setPalette(lightPalette);

    // Qt6默认已启用高DPI支持，无需手动设置

    // 加载 Qt 中文翻译（将 Yes/No/OK/Cancel 等按钮翻译为中文）
    QTranslator qtTranslator;
    if (qtTranslator.load(QLocale::Chinese, "qtbase", "_",
                          QLibraryInfo::path(QLibraryInfo::TranslationsPath))) {
        app.installTranslator(&qtTranslator);
    }

    // 初始化日志
    Logger::setLogLevel(LogLevel::Debug);
    Logger::info("Application", "座位管理系统启动");

    // 初始化数据库
    if (!DatabaseManager::instance().initialize()) {
        QMessageBox::critical(nullptr, "错误", "数据库初始化失败，程序即将退出。");
        Logger::error("Application", "数据库初始化失败");
        return -1;
    }

    int exitCode = 0;
    do {
        // 显示登录对话框
        LoginDialog loginDialog;
        if (loginDialog.exec() != QDialog::Accepted) {
            Logger::info("Application", "用户取消登录");
            break;
        }

        // 显示主窗口
        MainWindow mainWindow;
        mainWindow.show();

        exitCode = app.exec();
        
    } while (exitCode == 1000); // 1000 表示需要重新登录

    Logger::info("Application", "座位管理系统退出");
    return exitCode == 1000 ? 0 : exitCode;
}
