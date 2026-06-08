#ifndef STYLEHELPER_H
#define STYLEHELPER_H

#include <QString>
#include <QColor>

class StyleHelper {
public:
    // 主题色
    static QColor primaryColor() { return QColor("#2563EB"); }
    static QColor successColor() { return QColor("#10B981"); }
    static QColor warningColor() { return QColor("#F59E0B"); }
    static QColor dangerColor() { return QColor("#EF4444"); }
    static QColor backgroundColor() { return QColor("#F3F4F6"); }
    static QColor cardColor() { return QColor("#FFFFFF"); }
    static QColor textPrimaryColor() { return QColor("#1F2937"); }
    static QColor textSecondaryColor() { return QColor("#6B7280"); }
    static QColor borderColor() { return QColor("#E5E7EB"); }

    // 获取全局样式表
    static QString getGlobalStyleSheet();
    
    // 获取按钮样式
    static QString getPrimaryButtonStyle();
    static QString getSuccessButtonStyle();
    static QString getDangerButtonStyle();
    static QString getDefaultButtonStyle();

    // 获取卡片样式
    static QString getCardStyle();
    
    // 获取输入框样式
    static QString getInputStyle();
    
    // 获取表格样式
    static QString getTableStyle();

    // 获取状态标签样式
    static QString getStatusLabelStyle(const QColor& color);
};

#endif // STYLEHELPER_H
