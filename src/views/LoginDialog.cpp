#include "LoginDialog.h"
#include "AuthService.h"
#include "StyleHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QKeyEvent>
#include <QGraphicsDropShadowEffect>

LoginDialog::LoginDialog(QWidget* parent)
    : QDialog(parent) {
    setupUI();
    applyStyles();
}

void LoginDialog::setupUI() {
    setWindowTitle("座位管理系统 - 登录");
    setFixedSize(440, 600);
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // 主容器
    QFrame* mainFrame = new QFrame(this);
    mainFrame->setObjectName("loginFrame");

    QVBoxLayout* mainLayout = new QVBoxLayout(mainFrame);
    mainLayout->setContentsMargins(40, 40, 40, 36);
    mainLayout->setSpacing(0);

    // Logo 区域
    QWidget* logoWidget = new QWidget(this);
    logoWidget->setStyleSheet("background: transparent;");
    QVBoxLayout* logoLayout = new QVBoxLayout(logoWidget);
    logoLayout->setContentsMargins(0, 0, 0, 0);
    logoLayout->setSpacing(12);
    logoLayout->setAlignment(Qt::AlignCenter);

    QLabel* logoIcon = new QLabel(this);
    logoIcon->setFixedSize(56, 56);
    logoIcon->setAlignment(Qt::AlignCenter);
    logoIcon->setText("🪑");
    logoIcon->setStyleSheet(R"(
        QLabel {
            background-color: #EFF6FF;
            border-radius: 14px;
            font-size: 26px;
        }
    )");

    QLabel* titleLabel = new QLabel("座位管理系统", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(R"(
        font-size: 22px;
        font-weight: 700;
        color: #0F172A;
        letter-spacing: -0.5px;
    )");

    QLabel* subtitleLabel = new QLabel("请登录您的账号", this);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setStyleSheet("font-size: 13px; color: #64748B;");

    logoLayout->addWidget(logoIcon, 0, Qt::AlignCenter);
    logoLayout->addSpacing(4);
    logoLayout->addWidget(titleLabel);
    logoLayout->addWidget(subtitleLabel);

    mainLayout->addWidget(logoWidget);
    mainLayout->addSpacing(16);

    // 错误提示 - 始终占据固定空间，通过透明度控制可见性
    m_errorLabel = new QLabel(this);
    m_errorLabel->setAlignment(Qt::AlignCenter);
    m_errorLabel->setFixedHeight(40);
    // 初始状态：完全透明（占位但不可见）
    m_errorLabel->setStyleSheet(R"(
        QLabel {
            color: transparent;
            font-size: 13px;
            font-weight: 500;
            padding: 10px 16px;
            background-color: transparent;
            border: 1px solid transparent;
            border-radius: 8px;
        }
    )");
    mainLayout->addWidget(m_errorLabel);
    mainLayout->addSpacing(4);

    // 表单区域
    QWidget* formWidget = new QWidget(this);
    formWidget->setStyleSheet("background: transparent;");
    QVBoxLayout* formLayout = new QVBoxLayout(formWidget);
    formLayout->setContentsMargins(0, 0, 0, 0);
    formLayout->setSpacing(16);

    // 用户名
    QVBoxLayout* usernameLayout = new QVBoxLayout();
    usernameLayout->setSpacing(6);
    QLabel* usernameLabel = new QLabel("用户名", this);
    usernameLabel->setStyleSheet("font-weight: 500; color: #374151; font-size: 13px;");
    m_usernameEdit = new QLineEdit(this);
    m_usernameEdit->setPlaceholderText("请输入用户名");
    m_usernameEdit->setFixedHeight(44);
    usernameLayout->addWidget(usernameLabel);
    usernameLayout->addWidget(m_usernameEdit);
    formLayout->addLayout(usernameLayout);

    // 密码
    QVBoxLayout* passwordLayout = new QVBoxLayout();
    passwordLayout->setSpacing(6);
    QLabel* passwordLabel = new QLabel("密码", this);
    passwordLabel->setStyleSheet("font-weight: 500; color: #374151; font-size: 13px;");
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setPlaceholderText("请输入密码");
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setFixedHeight(44);
    passwordLayout->addWidget(passwordLabel);
    passwordLayout->addWidget(m_passwordEdit);
    formLayout->addLayout(passwordLayout);

    mainLayout->addWidget(formWidget);
    mainLayout->addSpacing(24);

    // 登录按钮
    m_loginButton = new QPushButton("登 录", this);
    m_loginButton->setFixedHeight(48);
    m_loginButton->setCursor(Qt::PointingHandCursor);
    mainLayout->addWidget(m_loginButton);

    mainLayout->addSpacing(20);
    
    mainLayout->addStretch();

    // 外层布局 - 边距需要足够容纳阴影效果
    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(20, 20, 20, 20);
    outerLayout->addWidget(mainFrame);

    // 连接信号
    connect(m_loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(m_usernameEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);
}

void LoginDialog::applyStyles() {
    // 主框架样式
    findChild<QFrame*>("loginFrame")->setStyleSheet(R"(
        QFrame#loginFrame {
            background-color: #FFFFFF;
            border-radius: 20px;
        }
    )");

    // 添加阴影效果 - 减小模糊半径和偏移以适应边距
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 25));
    shadow->setOffset(0, 4);
    findChild<QFrame*>("loginFrame")->setGraphicsEffect(shadow);

    // 输入框样式
    QString inputStyle = R"(
        QLineEdit {
            padding: 12px 16px;
            border: 1px solid #E2E8F0;
            border-radius: 12px;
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
    m_usernameEdit->setStyleSheet(inputStyle);
    m_passwordEdit->setStyleSheet(inputStyle);

    // 按钮样式
    m_loginButton->setStyleSheet(R"(
        QPushButton {
            background-color: #2563EB;
            color: #FFFFFF;
            border: none;
            border-radius: 12px;
            font-size: 15px;
            font-weight: 600;
            letter-spacing: 2px;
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
    )");
}

void LoginDialog::showError(const QString& message) {
    m_errorLabel->setText(message);
    m_errorLabel->setStyleSheet(R"(
        QLabel {
            color: #DC2626;
            font-size: 13px;
            font-weight: 500;
            padding: 10px 16px;
            background-color: #FEF2F2;
            border: 1px solid #FECACA;
            border-radius: 8px;
        }
    )");
}

void LoginDialog::hideError() {
    m_errorLabel->setText("");
    m_errorLabel->setStyleSheet(R"(
        QLabel {
            color: transparent;
            font-size: 13px;
            font-weight: 500;
            padding: 10px 16px;
            background-color: transparent;
            border: 1px solid transparent;
            border-radius: 8px;
        }
    )");
}

void LoginDialog::onLoginClicked() {
    QString username = m_usernameEdit->text().trimmed();
    QString password = m_passwordEdit->text();

    if (username.isEmpty()) {
        showError("请输入用户名");
        m_usernameEdit->setFocus();
        return;
    }

    if (password.isEmpty()) {
        showError("请输入密码");
        m_passwordEdit->setFocus();
        return;
    }

    hideError();
    m_loginButton->setEnabled(false);
    m_loginButton->setText("登录中...");

    if (AuthService::instance().login(username, password)) {
        accept();
    } else {
        showError("用户名或密码错误");
        m_passwordEdit->clear();
        m_passwordEdit->setFocus();
        m_loginButton->setEnabled(true);
        m_loginButton->setText("登 录");
    }
}
