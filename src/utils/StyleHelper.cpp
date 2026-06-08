#include "StyleHelper.h"

QString StyleHelper::getGlobalStyleSheet() {
    return R"(
        * {
            font-family: -apple-system, BlinkMacSystemFont, "SF Pro Display", "SF Pro Text", "Helvetica Neue", "PingFang SC", "Microsoft YaHei", sans-serif;
            outline: none;
        }
        
        QMainWindow {
            background-color: #F8FAFC;
        }
        
        QWidget {
            font-size: 13px;
            color: #1E293B;
        }
        
        QLabel {
            color: #1E293B;
            background: transparent;
        }
        
        /* 输入框 - Linear/Notion 风格 */
        QLineEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox, QDateTimeEdit {
            padding: 10px 14px;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            background-color: #FFFFFF;
            selection-background-color: #3B82F6;
            selection-color: #FFFFFF;
            min-height: 18px;
            color: #1E293B;
        }
        
        QLineEdit:focus, QTextEdit:focus, QSpinBox:focus, QComboBox:focus, QDateTimeEdit:focus {
            border: 2px solid #3B82F6;
            padding: 9px 13px;
        }
        
        QLineEdit:hover, QTextEdit:hover, QSpinBox:hover, QComboBox:hover, QDateTimeEdit:hover {
            border-color: #CBD5E1;
        }
        
        /* QSpinBox 箭头按钮隐藏 */
        QSpinBox::up-button, QSpinBox::down-button,
        QDoubleSpinBox::up-button, QDoubleSpinBox::down-button {
            width: 0px;
            border: none;
        }
        
        /* QDateTimeEdit 上下箭头隐藏 */
        QDateTimeEdit::up-button, QDateTimeEdit::down-button {
            width: 0px;
            border: none;
        }
        
        QDateTimeEdit:!focus {
            border-color: #E2E8F0;
        }
        
        /* QDateTimeEdit 下拉按钮 - 日历图标风格 */
        QDateTimeEdit::drop-down {
            border: none;
            border-left: 1px solid #E2E8F0;
            width: 40px;
            subcontrol-position: right center;
            background-color: #F8FAFC;
            border-top-right-radius: 9px;
            border-bottom-right-radius: 9px;
        }
        
        QDateTimeEdit::drop-down:hover {
            background-color: #EFF6FF;
        }
        
        QDateTimeEdit::down-arrow {
            width: 16px;
            height: 16px;
            image: none;
        }
        
        /* QCalendarWidget 整体样式 */
        QCalendarWidget {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
            padding: 8px;
        }
        
        QCalendarWidget QWidget {
            alternate-background-color: #F8FAFC;
        }
        
        /* 导航栏 */
        QCalendarWidget QWidget#qt_calendar_navigationbar {
            background-color: #FFFFFF;
            border: none;
            padding: 8px 4px;
            margin-bottom: 8px;
        }
        
        QCalendarWidget QToolButton {
            color: #1E293B;
            background-color: transparent;
            border: none;
            border-radius: 6px;
            padding: 6px 10px;
            font-weight: 600;
            font-size: 14px;
            margin: 2px;
        }
        
        QCalendarWidget QToolButton:hover {
            background-color: #EFF6FF;
            color: #2563EB;
        }
        
        QCalendarWidget QToolButton:pressed {
            background-color: #DBEAFE;
        }
        
        QCalendarWidget QToolButton#qt_calendar_prevmonth,
        QCalendarWidget QToolButton#qt_calendar_nextmonth {
            font-size: 16px;
            font-weight: bold;
            min-width: 32px;
            min-height: 32px;
            border-radius: 8px;
        }
        
        /* 月份年份选择菜单 */
        QCalendarWidget QMenu {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 8px;
            padding: 6px;
        }
        
        QCalendarWidget QMenu::item {
            padding: 8px 16px;
            border-radius: 6px;
            margin: 2px;
        }
        
        QCalendarWidget QMenu::item:selected {
            background-color: #EFF6FF;
            color: #2563EB;
        }
        
        QCalendarWidget QSpinBox {
            background-color: #F8FAFC;
            border: 1px solid #E2E8F0;
            border-radius: 6px;
            padding: 4px 8px;
            font-size: 14px;
            font-weight: 600;
        }
        
        /* 日历表格样式 */
        QCalendarWidget QTableView {
            border: none;
            background-color: #FFFFFF;
            outline: none;
            selection-background-color: transparent;
        }
        
        QCalendarWidget QAbstractItemView {
            background-color: #FFFFFF;
            color: #374151;
            selection-background-color: #2563EB;
            selection-color: #FFFFFF;
            font-size: 13px;
            outline: none;
            border-radius: 6px;
        }
        
        QCalendarWidget QAbstractItemView:enabled {
            color: #1E293B;
        }
        
        QCalendarWidget QAbstractItemView:disabled {
            color: #D1D5DB;
        }
        
        /* 星期标题行 */
        QCalendarWidget QHeaderView::section {
            background-color: #FFFFFF;
            color: #6B7280;
            font-size: 11px;
            font-weight: 600;
            padding: 8px 4px;
            border: none;
            text-transform: uppercase;
        }
        
        QLineEdit:disabled, QTextEdit:disabled {
            background-color: #F1F5F9;
            color: #94A3B8;
            border-color: #E2E8F0;
        }
        
        QLineEdit::placeholder {
            color: #94A3B8;
        }
        
        /* 下拉框 - 强制白色主题 */
        QComboBox {
            padding-right: 32px;
            background-color: #FFFFFF;
            color: #1E293B;
        }
        
        QComboBox::drop-down {
            border: none;
            width: 32px;
            subcontrol-position: right center;
            background-color: transparent;
        }
        
        QComboBox::down-arrow {
            width: 12px;
            height: 12px;
        }
        
        /* 下拉列表弹窗 - 强制白色背景 */
        QComboBox QAbstractItemView {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
            selection-background-color: #EFF6FF;
            selection-color: #2563EB;
            padding: 6px;
            outline: none;
            min-width: 200px;
            color: #1E293B;
        }
        
        QComboBox QAbstractItemView::item {
            padding: 10px 14px;
            border-radius: 8px;
            margin: 2px 4px;
            min-height: 20px;
            background-color: #FFFFFF;
            color: #1E293B;
        }
        
        QComboBox QAbstractItemView::item:hover {
            background-color: #F1F5F9;
            color: #1E293B;
        }
        
        QComboBox QAbstractItemView::item:selected {
            background-color: #EFF6FF;
            color: #2563EB;
        }
        
        /* QListView 弹窗样式 */
        QComboBox QListView {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
            padding: 6px;
            outline: none;
            color: #1E293B;
        }
        
        QComboBox QListView::item {
            background-color: #FFFFFF;
            color: #1E293B;
            padding: 10px 14px;
            border-radius: 8px;
            margin: 2px 4px;
        }
        
        QComboBox QListView::item:hover {
            background-color: #F1F5F9;
        }
        
        QComboBox QListView::item:selected {
            background-color: #EFF6FF;
            color: #2563EB;
        }
        
        /* 按钮 - 基础样式 */
        QPushButton {
            padding: 10px 18px;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            background-color: #FFFFFF;
            color: #475569;
            font-weight: 500;
            font-size: 13px;
            min-height: 18px;
        }
        
        QPushButton:hover {
            background-color: #F8FAFC;
            border-color: #CBD5E1;
        }
        
        QPushButton:pressed {
            background-color: #F1F5F9;
        }
        
        QPushButton:disabled {
            background-color: #F8FAFC;
            color: #94A3B8;
            border-color: #E2E8F0;
        }
        
        /* 表格 - Linear 风格 */
        QTableWidget {
            background-color: #FFFFFF;
            border: none;
            border-radius: 0px;
            gridline-color: transparent;
            outline: none;
            selection-background-color: transparent;
        }
        
        QTableWidget::item {
            padding: 16px 14px;
            border: none;
            border-bottom: 1px solid #F1F5F9;
            color: #334155;
        }
        
        QTableWidget::item:selected {
            background-color: #F0F9FF;
            color: #1E293B;
        }
        
        QTableWidget::item:hover {
            background-color: #F8FAFC;
        }
        
        QHeaderView::section {
            background-color: #FAFAFA;
            padding: 14px;
            border: none;
            border-bottom: 1px solid #E2E8F0;
            font-weight: 600;
            font-size: 12px;
            color: #64748B;
            text-transform: uppercase;
            letter-spacing: 0.5px;
        }
        
        QHeaderView::section:first {
            border-top-left-radius: 12px;
        }
        
        QHeaderView::section:last {
            border-top-right-radius: 12px;
        }
        
        /* 滚动条 - 极简风格 */
        QScrollBar:vertical {
            background-color: transparent;
            width: 8px;
            margin: 4px 2px;
            border-radius: 4px;
        }
        
        QScrollBar::handle:vertical {
            background-color: #CBD5E1;
            border-radius: 4px;
            min-height: 40px;
        }
        
        QScrollBar::handle:vertical:hover {
            background-color: #94A3B8;
        }
        
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
            background: none;
        }
        
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: none;
        }
        
        QScrollBar:horizontal {
            background-color: transparent;
            height: 8px;
            margin: 2px 4px;
            border-radius: 4px;
        }
        
        QScrollBar::handle:horizontal {
            background-color: #CBD5E1;
            border-radius: 4px;
            min-width: 40px;
        }
        
        QScrollBar::handle:horizontal:hover {
            background-color: #94A3B8;
        }
        
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {
            width: 0px;
            background: none;
        }
        
        /* Tab 组件 */
        QTabWidget::pane {
            border: 1px solid #E2E8F0;
            border-radius: 12px;
            background-color: #FFFFFF;
            top: -1px;
        }
        
        QTabBar::tab {
            padding: 12px 20px;
            margin-right: 4px;
            background-color: transparent;
            border: none;
            border-bottom: 2px solid transparent;
            font-weight: 500;
            color: #64748B;
        }
        
        QTabBar::tab:selected {
            color: #2563EB;
            border-bottom: 2px solid #2563EB;
        }
        
        QTabBar::tab:hover:!selected {
            color: #475569;
        }
        
        /* 分组框 */
        QGroupBox {
            font-weight: 600;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
            margin-top: 16px;
            padding: 20px 16px 16px 16px;
            background-color: #FFFFFF;
        }
        
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 16px;
            padding: 0 8px;
            color: #475569;
            font-size: 13px;
        }
        
        /* 消息框 */
        QMessageBox {
            background-color: #FFFFFF;
        }
        
        QMessageBox QLabel {
            color: #334155;
            font-size: 14px;
            padding: 8px 0;
        }
        
        QMessageBox QPushButton {
            min-width: 90px;
            min-height: 36px;
        }
        
        /* 对话框 */
        QDialog {
            background-color: #FFFFFF;
        }
        
        /* 工具提示 - 现代风格 */
        QToolTip {
            background-color: #1E293B;
            color: #FFFFFF;
            border: none;
            padding: 8px 14px;
            border-radius: 8px;
            font-size: 12px;
            font-weight: 500;
        }
        
        /* 菜单 */
        QMenu {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
            padding: 8px;
        }
        
        QMenu::item {
            padding: 10px 16px;
            border-radius: 8px;
            margin: 2px 4px;
        }
        
        QMenu::item:selected {
            background-color: #F1F5F9;
        }
        
        QMenu::separator {
            height: 1px;
            background-color: #E2E8F0;
            margin: 6px 12px;
        }
    )";
}

QString StyleHelper::getPrimaryButtonStyle() {
    return R"(
        QPushButton {
            background-color: #2563EB;
            color: #FFFFFF;
            border: none;
            padding: 11px 22px;
            border-radius: 10px;
            font-weight: 600;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #1D4ED8;
        }
        QPushButton:pressed {
            background-color: #1E40AF;
        }
        QPushButton:disabled {
            background-color: #93C5FD;
        }
    )";
}

QString StyleHelper::getSuccessButtonStyle() {
    return R"(
        QPushButton {
            background-color: #10B981;
            color: #FFFFFF;
            border: none;
            padding: 11px 22px;
            border-radius: 10px;
            font-weight: 600;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #059669;
        }
        QPushButton:pressed {
            background-color: #047857;
        }
    )";
}

QString StyleHelper::getDangerButtonStyle() {
    return R"(
        QPushButton {
            background-color: #FFFFFF;
            color: #EF4444;
            border: 1px solid #FCA5A5;
            padding: 11px 22px;
            border-radius: 10px;
            font-weight: 600;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #FEF2F2;
            border-color: #EF4444;
        }
        QPushButton:pressed {
            background-color: #FEE2E2;
        }
    )";
}

QString StyleHelper::getDefaultButtonStyle() {
    return R"(
        QPushButton {
            background-color: #FFFFFF;
            color: #475569;
            border: 1px solid #E2E8F0;
            padding: 11px 22px;
            border-radius: 10px;
            font-weight: 500;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #F8FAFC;
            border-color: #CBD5E1;
        }
        QPushButton:pressed {
            background-color: #F1F5F9;
        }
    )";
}

QString StyleHelper::getCardStyle() {
    return R"(
        QFrame {
            background-color: #FFFFFF;
            border: 1px solid #E2E8F0;
            border-radius: 16px;
        }
    )";
}

QString StyleHelper::getInputStyle() {
    return R"(
        QLineEdit {
            padding: 12px 16px;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            background-color: #FFFFFF;
            font-size: 14px;
            color: #1E293B;
        }
        QLineEdit:focus {
            border: 2px solid #3B82F6;
            padding: 11px 15px;
        }
        QLineEdit:hover {
            border-color: #CBD5E1;
        }
        QLineEdit::placeholder {
            color: #94A3B8;
        }
    )";
}

QString StyleHelper::getTableStyle() {
    return R"(
        QTableWidget {
            background-color: #FFFFFF;
            border: none;
            gridline-color: transparent;
            selection-background-color: transparent;
            outline: none;
        }
        QTableWidget::item {
            padding: 14px 16px;
            border-bottom: 1px solid #F1F5F9;
            color: #334155;
        }
        QTableWidget::item:selected {
            background-color: #F0F9FF;
            color: #1E293B;
        }
        QTableWidget::item:hover {
            background-color: #F8FAFC;
        }
        QHeaderView::section {
            background-color: #FAFAFA;
            padding: 14px 16px;
            border: none;
            border-bottom: 1px solid #E2E8F0;
            font-weight: 600;
            font-size: 12px;
            color: #64748B;
            text-transform: uppercase;
            letter-spacing: 0.3px;
        }
    )";
}

QString StyleHelper::getStatusLabelStyle(const QColor& color) {
    return QString(R"(
        QLabel {
            background-color: %1;
            color: #FFFFFF;
            padding: 6px 14px;
            border-radius: 14px;
            font-size: 12px;
            font-weight: 600;
        }
    )").arg(color.name());
}
