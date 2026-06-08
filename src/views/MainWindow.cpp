#include "MainWindow.h"
#include "DashboardWidget.h"
#include "SeatManagementWidget.h"
#include "AreaManagementWidget.h"
#include "ReservationWidget.h"
#include "UserManagementWidget.h"
#include "AuthService.h"
#include "StyleHelper.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QApplication>
#include <QMessageBox>
#include <QGraphicsDropShadowEffect>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUI();
    updateUserInfo();
    setActiveNavButton(0);
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    setWindowTitle("座位管理系统");
    setMinimumSize(1280, 800);
    resize(1440, 900);

    // 应用全局样式
    qApp->setStyleSheet(StyleHelper::getGlobalStyleSheet());

    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(m_centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    createSidebar();
    createContent();

    mainLayout->addWidget(m_sidebar);
    mainLayout->addWidget(m_stackedWidget, 1);
}

void MainWindow::createSidebar() {
    m_sidebar = new QWidget(this);
    m_sidebar->setFixedWidth(260);
    m_sidebar->setStyleSheet(R"(
        QWidget#sidebar {
            background-color: #0F172A;
        }
    )");
    m_sidebar->setObjectName("sidebar");

    QVBoxLayout* sidebarLayout = new QVBoxLayout(m_sidebar);
    sidebarLayout->setContentsMargins(0, 0, 0, 0);
    sidebarLayout->setSpacing(0);

    // Logo 区域 - 简洁设计
    QWidget* logoWidget = new QWidget(this);
    logoWidget->setFixedHeight(72);
    logoWidget->setStyleSheet("background: transparent;");
    QHBoxLayout* logoLayout = new QHBoxLayout(logoWidget);
    logoLayout->setContentsMargins(20, 0, 20, 0);
    logoLayout->setSpacing(12);

    // Logo 图标容器
    QLabel* logoIcon = new QLabel(this);
    logoIcon->setFixedSize(36, 36);
    logoIcon->setAlignment(Qt::AlignCenter);
    logoIcon->setText("🪑");
    logoIcon->setStyleSheet(R"(
        QLabel {
            background-color: #3B82F6;
            border-radius: 10px;
            font-size: 18px;
        }
    )");
    
    QLabel* logoText = new QLabel("座位管理", this);
    logoText->setStyleSheet(R"(
        font-size: 17px;
        font-weight: 700;
        color: #FFFFFF;
        background: transparent;
        letter-spacing: 0.5px;
    )");

    logoLayout->addWidget(logoIcon);
    logoLayout->addWidget(logoText);
    logoLayout->addStretch();

    sidebarLayout->addWidget(logoWidget);

    // 用户信息卡片 - 现代简约风格
    QWidget* userContainer = new QWidget(this);
    userContainer->setStyleSheet("background: transparent;");
    QVBoxLayout* userContainerLayout = new QVBoxLayout(userContainer);
    userContainerLayout->setContentsMargins(16, 8, 16, 16);
    userContainerLayout->setSpacing(0);

    QWidget* userCard = new QWidget(this);
    userCard->setStyleSheet(R"(
        QWidget#userCard {
            background-color: #1E293B;
            border-radius: 12px;
            border: 1px solid #334155;
        }
    )");
    userCard->setObjectName("userCard");
    userCard->setFixedHeight(72);
    
    QHBoxLayout* userLayout = new QHBoxLayout(userCard);
    userLayout->setContentsMargins(14, 0, 14, 0);
    userLayout->setSpacing(12);

    // 用户头像
    QLabel* avatarLabel = new QLabel(this);
    avatarLabel->setFixedSize(40, 40);
    avatarLabel->setStyleSheet(R"(
        QLabel {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #6366F1, stop:1 #8B5CF6);
            border-radius: 20px;
            color: #FFFFFF;
            font-size: 16px;
            font-weight: 600;
        }
    )");
    avatarLabel->setAlignment(Qt::AlignCenter);
    avatarLabel->setText("U");

    QVBoxLayout* userInfoLayout = new QVBoxLayout();
    userInfoLayout->setSpacing(2);
    userInfoLayout->setContentsMargins(0, 0, 0, 0);

    m_userNameLabel = new QLabel(this);
    m_userNameLabel->setStyleSheet("font-size: 14px; font-weight: 600; color: #F1F5F9; background: transparent;");

    m_userRoleLabel = new QLabel(this);
    m_userRoleLabel->setStyleSheet("font-size: 12px; color: #64748B; background: transparent;");

    userInfoLayout->addStretch();
    userInfoLayout->addWidget(m_userNameLabel);
    userInfoLayout->addWidget(m_userRoleLabel);
    userInfoLayout->addStretch();

    userLayout->addWidget(avatarLabel);
    userLayout->addLayout(userInfoLayout);
    userLayout->addStretch();

    userContainerLayout->addWidget(userCard);
    sidebarLayout->addWidget(userContainer);

    // 导航分组标签
    QLabel* navTitle = new QLabel("菜单", this);
    navTitle->setStyleSheet(R"(
        font-size: 11px;
        font-weight: 600;
        color: #475569;
        background: transparent;
        padding-left: 20px;
        letter-spacing: 1px;
        text-transform: uppercase;
    )");
    sidebarLayout->addWidget(navTitle);
    sidebarLayout->addSpacing(8);

    // 导航菜单 - Linear 风格
    QWidget* navWidget = new QWidget(this);
    navWidget->setStyleSheet("background: transparent;");
    QVBoxLayout* navLayout = new QVBoxLayout(navWidget);
    navLayout->setContentsMargins(12, 0, 12, 0);
    navLayout->setSpacing(4);

    struct NavItem {
        QString icon;
        QString text;
        bool adminOnly;
    };

    QList<NavItem> navItems = {
        {"📊", "仪表盘", false},
        {"🪑", "座位管理", true},
        {"🏢", "区域管理", true},
        {"📅", "预约管理", false},
        {"👥", "用户管理", true}
    };

    bool isAdmin = AuthService::instance().isAdmin();

    int index = 0;
    for (const auto& item : navItems) {
        if (item.adminOnly && !isAdmin) {
            index++;
            continue;
        }

        QPushButton* btn = new QPushButton(this);
        btn->setText(QString("  %1    %2").arg(item.icon, item.text));
        btn->setFixedHeight(44);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setStyleSheet(R"(
            QPushButton {
                text-align: left;
                padding-left: 16px;
                border: none;
                border-radius: 10px;
                font-size: 14px;
                font-weight: 500;
                color: #94A3B8;
                background-color: transparent;
            }
            QPushButton:hover {
                background-color: #1E293B;
                color: #E2E8F0;
            }
        )");

        connect(btn, &QPushButton::clicked, this, [this, index]() {
            onNavigate(index);
        });

        m_navButtons.append(btn);
        navLayout->addWidget(btn);
        index++;
    }

    navLayout->addStretch();
    sidebarLayout->addWidget(navWidget, 1);

    // 底部区域
    QWidget* bottomWidget = new QWidget(this);
    bottomWidget->setStyleSheet("background: transparent;");
    bottomWidget->setFixedHeight(80);
    QVBoxLayout* bottomLayout = new QVBoxLayout(bottomWidget);
    bottomLayout->setContentsMargins(12, 0, 12, 20);

    // 分隔线
    QFrame* bottomLine = new QFrame(this);
    bottomLine->setFixedHeight(1);
    bottomLine->setStyleSheet("background-color: #1E293B;");
    bottomLayout->addWidget(bottomLine);
    bottomLayout->addSpacing(12);

    // 退出按钮
    QPushButton* logoutBtn = new QPushButton(this);
    logoutBtn->setText("  🚪    退出登录");
    logoutBtn->setFixedHeight(44);
    logoutBtn->setCursor(Qt::PointingHandCursor);
    logoutBtn->setStyleSheet(R"(
        QPushButton {
            text-align: left;
            padding-left: 16px;
            border: none;
            border-radius: 10px;
            font-size: 14px;
            font-weight: 500;
            color: #94A3B8;
            background-color: transparent;
        }
        QPushButton:hover {
            background-color: rgba(239, 68, 68, 0.15);
            color: #F87171;
        }
    )");
    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogout);

    bottomLayout->addWidget(logoutBtn);
    sidebarLayout->addWidget(bottomWidget);
}

void MainWindow::createContent() {
    m_stackedWidget = new QStackedWidget(this);
    m_stackedWidget->setStyleSheet("background-color: #F8FAFC;");

    // 创建各个页面
    m_dashboardWidget = new DashboardWidget(this);
    m_stackedWidget->addWidget(m_dashboardWidget);

    bool isAdmin = AuthService::instance().isAdmin();

    if (isAdmin) {
        m_seatWidget = new SeatManagementWidget(this);
        m_stackedWidget->addWidget(m_seatWidget);
        connect(m_seatWidget, &SeatManagementWidget::dataChanged, this, &MainWindow::onDataChanged);

        m_areaWidget = new AreaManagementWidget(this);
        m_stackedWidget->addWidget(m_areaWidget);
        connect(m_areaWidget, &AreaManagementWidget::dataChanged, this, &MainWindow::onDataChanged);
    }

    m_reservationWidget = new ReservationWidget(this);
    m_stackedWidget->addWidget(m_reservationWidget);
    connect(m_reservationWidget, &ReservationWidget::dataChanged, this, &MainWindow::onDataChanged);

    if (isAdmin) {
        m_userWidget = new UserManagementWidget(this);
        m_stackedWidget->addWidget(m_userWidget);
    }
}

void MainWindow::updateUserInfo() {
    const User* user = AuthService::instance().getCurrentUser();
    if (user) {
        QString displayName = user->getRealName().isEmpty() ? user->getUsername() : user->getRealName();
        m_userNameLabel->setText(displayName);
        m_userRoleLabel->setText(User::roleToString(user->getRole()));
    }
}

void MainWindow::onNavigate(int index) {
    // 根据用户角色调整索引
    bool isAdmin = AuthService::instance().isAdmin();
    int actualIndex = index;

    if (!isAdmin) {
        // 非管理员只能看到仪表盘和预约管理
        if (index == 0) actualIndex = 0;      // 仪表盘
        else if (index == 3) actualIndex = 1; // 预约管理
        else return;
    }

    if (actualIndex >= 0 && actualIndex < m_stackedWidget->count()) {
        m_stackedWidget->setCurrentIndex(actualIndex);
        setActiveNavButton(index);
    }
}

void MainWindow::setActiveNavButton(int index) {
    // 找到对应的按钮索引
    bool isAdmin = AuthService::instance().isAdmin();
    
    QList<int> visibleIndices;
    visibleIndices << 0; // 仪表盘
    if (isAdmin) {
        visibleIndices << 1 << 2; // 座位管理、区域管理
    }
    visibleIndices << 3; // 预约管理
    if (isAdmin) {
        visibleIndices << 4; // 用户管理
    }

    for (int i = 0; i < m_navButtons.size(); ++i) {
        bool isActive = (i < visibleIndices.size() && visibleIndices[i] == index);
        if (isActive) {
            m_navButtons[i]->setStyleSheet(R"(
                QPushButton {
                    text-align: left;
                    padding-left: 16px;
                    border: none;
                    border-radius: 10px;
                    font-size: 14px;
                    font-weight: 600;
                    color: #FFFFFF;
                    background-color: #3B82F6;
                }
                QPushButton:hover {
                    background-color: #2563EB;
                }
            )");
        } else {
            m_navButtons[i]->setStyleSheet(R"(
                QPushButton {
                    text-align: left;
                    padding-left: 16px;
                    border: none;
                    border-radius: 10px;
                    font-size: 14px;
                    font-weight: 500;
                    color: #94A3B8;
                    background-color: transparent;
                }
                QPushButton:hover {
                    background-color: #1E293B;
                    color: #E2E8F0;
                }
            )");
        }
    }
}

void MainWindow::onLogout() {
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认退出");
    msgBox.setText("确定要退出登录吗？");
    msgBox.setIcon(QMessageBox::Question);
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.exec();
    if (msgBox.clickedButton() == yesBtn) {
        AuthService::instance().logout();
        qApp->exit(1000); // 特殊退出码，表示需要重新登录
    }
}

void MainWindow::onDataChanged() {
    // 刷新仪表盘数据
    if (m_dashboardWidget) {
        m_dashboardWidget->refreshData();
    }
}
