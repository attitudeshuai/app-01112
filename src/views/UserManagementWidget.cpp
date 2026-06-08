#include "UserManagementWidget.h"
#include "AuthService.h"
#include "StyleHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>

UserManagementWidget::UserManagementWidget(QWidget* parent)
    : QWidget(parent) {
    setupUI();
    loadUsers();
}

void UserManagementWidget::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 36, 40, 36);
    mainLayout->setSpacing(24);

    // 标题区域
    QWidget* headerWidget = new QWidget(this);
    headerWidget->setStyleSheet("background: transparent;");
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    
    QVBoxLayout* titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(6);
    
    QLabel* titleLabel = new QLabel("用户管理", this);
    titleLabel->setStyleSheet(R"(
        font-size: 28px;
        font-weight: 700;
        color: #0F172A;
        letter-spacing: -0.5px;
    )");
    
    QLabel* subtitleLabel = new QLabel("管理系统用户和权限", this);
    subtitleLabel->setStyleSheet("font-size: 14px; color: #64748B;");
    
    titleLayout->addWidget(titleLabel);
    titleLayout->addWidget(subtitleLabel);
    headerLayout->addLayout(titleLayout);
    headerLayout->addStretch();
    mainLayout->addWidget(headerWidget);

    // 表格卡片
    QFrame* cardFrame = new QFrame(this);
    cardFrame->setObjectName("tableCard");
    cardFrame->setStyleSheet(R"(
        QFrame#tableCard {
            background-color: #FFFFFF;
            border-radius: 16px;
            border: 1px solid #E2E8F0;
        }
    )");
    
    QVBoxLayout* cardLayout = new QVBoxLayout(cardFrame);
    cardLayout->setContentsMargins(0, 0, 0, 0);
    cardLayout->setSpacing(0);

    // 工具栏
    QWidget* toolbarWidget = new QWidget(this);
    toolbarWidget->setStyleSheet("background: transparent;");
    QHBoxLayout* toolbarLayout = new QHBoxLayout(toolbarWidget);
    toolbarLayout->setContentsMargins(24, 16, 24, 16);
    toolbarLayout->setSpacing(12);

    // 搜索框
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索用户名或姓名...");
    m_searchEdit->setFixedWidth(220);
    m_searchEdit->setFixedHeight(38);
    
    toolbarLayout->addWidget(m_searchEdit);
    toolbarLayout->addStretch();

    m_addButton = new QPushButton("添加用户", this);
    m_addButton->setStyleSheet(StyleHelper::getPrimaryButtonStyle());
    m_addButton->setFixedHeight(38);
    m_addButton->setMinimumWidth(100);
    m_addButton->setCursor(Qt::PointingHandCursor);

    m_editButton = new QPushButton("编辑", this);
    m_editButton->setStyleSheet(StyleHelper::getDefaultButtonStyle());
    m_editButton->setFixedHeight(38);
    m_editButton->setMinimumWidth(72);
    m_editButton->setCursor(Qt::PointingHandCursor);

    m_deleteButton = new QPushButton("删除", this);
    m_deleteButton->setStyleSheet(StyleHelper::getDangerButtonStyle());
    m_deleteButton->setFixedHeight(38);
    m_deleteButton->setMinimumWidth(72);
    m_deleteButton->setCursor(Qt::PointingHandCursor);

    toolbarLayout->addWidget(m_addButton);
    toolbarLayout->addWidget(m_editButton);
    toolbarLayout->addWidget(m_deleteButton);

    cardLayout->addWidget(toolbarWidget);

    // 分隔线
    QFrame* separator = new QFrame(this);
    separator->setFixedHeight(1);
    separator->setStyleSheet("background-color: #F1F5F9;");
    cardLayout->addWidget(separator);

    // 表格
    m_userTable = new QTableWidget(this);
    m_userTable->setColumnCount(7);
    m_userTable->setHorizontalHeaderLabels({"ID", "用户名", "姓名", "角色", "手机号", "状态", "创建时间"});
    m_userTable->horizontalHeader()->setStretchLastSection(true);
    m_userTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_userTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_userTable->verticalHeader()->setVisible(false);
    m_userTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_userTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_userTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_userTable->setAlternatingRowColors(false);
    m_userTable->setShowGrid(false);
    m_userTable->setFocusPolicy(Qt::NoFocus);
    m_userTable->verticalHeader()->setDefaultSectionSize(56);
    m_userTable->setStyleSheet(StyleHelper::getTableStyle());

    cardLayout->addWidget(m_userTable);

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(cardFrame);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 8));
    shadow->setOffset(0, 4);
    cardFrame->setGraphicsEffect(shadow);

    mainLayout->addWidget(cardFrame, 1);

    // 连接信号
    connect(m_searchEdit, &QLineEdit::textChanged, this, &UserManagementWidget::onSearchTextChanged);
    connect(m_addButton, &QPushButton::clicked, this, &UserManagementWidget::onAddClicked);
    connect(m_editButton, &QPushButton::clicked, this, &UserManagementWidget::onEditClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &UserManagementWidget::onDeleteClicked);
}

void UserManagementWidget::onSearchTextChanged(const QString& text) {
    Q_UNUSED(text);
    loadUsers();
}

void UserManagementWidget::loadUsers() {
    QString searchText = m_searchEdit->text().trimmed().toLower();
    auto users = AuthService::instance().getAllUsers();
    m_userTable->setRowCount(0);

    for (const auto& user : users) {
        // 搜索过滤
        if (!searchText.isEmpty() && 
            !user.getUsername().toLower().contains(searchText) &&
            !user.getRealName().toLower().contains(searchText)) {
            continue;
        }

        int row = m_userTable->rowCount();
        m_userTable->insertRow(row);

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(user.getId()));
        idItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_userTable->setItem(row, 0, idItem);
        
        m_userTable->setItem(row, 1, new QTableWidgetItem(user.getUsername()));
        m_userTable->setItem(row, 2, new QTableWidgetItem(user.getRealName()));

        // 角色
        QTableWidgetItem* roleItem = new QTableWidgetItem(User::roleToString(user.getRole()));
        roleItem->setForeground(user.isAdmin() ? StyleHelper::primaryColor() : StyleHelper::textSecondaryColor());
        m_userTable->setItem(row, 3, roleItem);

        m_userTable->setItem(row, 4, new QTableWidgetItem(user.getPhone()));

        // 状态
        QTableWidgetItem* statusItem = new QTableWidgetItem(User::statusToString(user.getStatus()));
        statusItem->setForeground(user.isEnabled() ? StyleHelper::successColor() : StyleHelper::dangerColor());
        m_userTable->setItem(row, 5, statusItem);

        m_userTable->setItem(row, 6, new QTableWidgetItem(user.getCreatedAt().toString("yyyy-MM-dd HH:mm")));
    }
}

void UserManagementWidget::refreshData() {
    loadUsers();
}

void UserManagementWidget::onAddClicked() {
    showEditDialog();
}

void UserManagementWidget::onEditClicked() {
    int row = m_userTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的用户");
        return;
    }

    int id = m_userTable->item(row, 0)->text().toInt();
    auto user = AuthService::instance().getUserById(id);
    if (user) {
        User u = user.value();
        showEditDialog(&u);
    }
}

void UserManagementWidget::onDeleteClicked() {
    int row = m_userTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的用户");
        return;
    }

    int id = m_userTable->item(row, 0)->text().toInt();
    QString username = m_userTable->item(row, 1)->text();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认删除");
    msgBox.setText(QString("确定要删除用户 \"%1\" 吗？").arg(username));
    msgBox.setIcon(QMessageBox::Question);
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.exec();
    if (msgBox.clickedButton() == yesBtn) {
        QString errorMsg;
        if (AuthService::instance().deleteUser(id, errorMsg)) {
            QMessageBox::information(this, "成功", "用户删除成功");
            loadUsers();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}

void UserManagementWidget::showEditDialog(const User* user) {
    QDialog dialog(this);
    dialog.setWindowTitle(user ? "编辑用户" : "添加用户");
    dialog.setFixedSize(480, 520);
    dialog.setStyleSheet("QDialog { background-color: #FFFFFF; }");

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(32, 32, 32, 28);
    layout->setSpacing(20);

    // 使用网格布局
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(16);
    formLayout->setColumnStretch(1, 1);

    QString labelStyle = "font-weight: 500; color: #374151; font-size: 14px; background: transparent;";
    int inputHeight = 44;

    // 用户名
    QLabel* usernameLabel = new QLabel("用户名", &dialog);
    usernameLabel->setStyleSheet(labelStyle);
    QLineEdit* usernameEdit = new QLineEdit(&dialog);
    usernameEdit->setFixedHeight(inputHeight);
    usernameEdit->setPlaceholderText("请输入用户名（至少3个字符）");
    if (user) usernameEdit->setText(user->getUsername());
    formLayout->addWidget(usernameLabel, 0, 0);
    formLayout->addWidget(usernameEdit, 0, 1);

    // 密码
    QLabel* passwordLabel = new QLabel("密码", &dialog);
    passwordLabel->setStyleSheet(labelStyle);
    QLineEdit* passwordEdit = new QLineEdit(&dialog);
    passwordEdit->setFixedHeight(inputHeight);
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setPlaceholderText(user ? "留空表示不修改密码" : "请输入密码（至少6个字符）");
    formLayout->addWidget(passwordLabel, 1, 0);
    formLayout->addWidget(passwordEdit, 1, 1);

    // 姓名
    QLabel* realNameLabel = new QLabel("姓名", &dialog);
    realNameLabel->setStyleSheet(labelStyle);
    QLineEdit* realNameEdit = new QLineEdit(&dialog);
    realNameEdit->setFixedHeight(inputHeight);
    realNameEdit->setPlaceholderText("请输入真实姓名");
    if (user) realNameEdit->setText(user->getRealName());
    formLayout->addWidget(realNameLabel, 2, 0);
    formLayout->addWidget(realNameEdit, 2, 1);

    // 手机号
    QLabel* phoneLabel = new QLabel("手机号", &dialog);
    phoneLabel->setStyleSheet(labelStyle);
    QLineEdit* phoneEdit = new QLineEdit(&dialog);
    phoneEdit->setFixedHeight(inputHeight);
    phoneEdit->setPlaceholderText("请输入手机号");
    if (user) phoneEdit->setText(user->getPhone());
    formLayout->addWidget(phoneLabel, 3, 0);
    formLayout->addWidget(phoneEdit, 3, 1);

    // 角色
    QLabel* roleLabel = new QLabel("角色", &dialog);
    roleLabel->setStyleSheet(labelStyle);
    QComboBox* roleCombo = new QComboBox(&dialog);
    roleCombo->setFixedHeight(inputHeight);
    roleCombo->addItem("普通用户", static_cast<int>(UserRole::Normal));
    roleCombo->addItem("管理员", static_cast<int>(UserRole::Admin));
    if (user) {
        int idx = roleCombo->findData(static_cast<int>(user->getRole()));
        if (idx >= 0) roleCombo->setCurrentIndex(idx);
    }
    formLayout->addWidget(roleLabel, 4, 0);
    formLayout->addWidget(roleCombo, 4, 1);

    // 状态
    QLabel* statusLabel = new QLabel("状态", &dialog);
    statusLabel->setStyleSheet(labelStyle);
    QComboBox* statusCombo = new QComboBox(&dialog);
    statusCombo->setFixedHeight(inputHeight);
    statusCombo->addItem("启用", static_cast<int>(UserStatus::Enabled));
    statusCombo->addItem("禁用", static_cast<int>(UserStatus::Disabled));
    if (user) {
        int idx = statusCombo->findData(static_cast<int>(user->getStatus()));
        if (idx >= 0) statusCombo->setCurrentIndex(idx);
    }
    formLayout->addWidget(statusLabel, 5, 0);
    formLayout->addWidget(statusCombo, 5, 1);

    layout->addLayout(formLayout);
    layout->addStretch();

    // 按钮
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton* cancelBtn = new QPushButton("取消", &dialog);
    cancelBtn->setStyleSheet(StyleHelper::getDefaultButtonStyle());
    cancelBtn->setFixedSize(100, 44);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    
    QPushButton* saveBtn = new QPushButton("保存", &dialog);
    saveBtn->setStyleSheet(StyleHelper::getPrimaryButtonStyle());
    saveBtn->setFixedSize(100, 44);
    saveBtn->setCursor(Qt::PointingHandCursor);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addWidget(saveBtn);
    layout->addLayout(buttonLayout);

    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(saveBtn, &QPushButton::clicked, &dialog, &QDialog::accept);

    // 设置初始焦点
    usernameEdit->setFocus();

    if (dialog.exec() == QDialog::Accepted) {
        User newUser;
        if (user) {
            newUser = *user;
        }
        newUser.setUsername(usernameEdit->text().trimmed());
        if (!passwordEdit->text().isEmpty()) {
            newUser.setPassword(passwordEdit->text());
        } else if (!user) {
            QMessageBox::warning(this, "提示", "请输入密码");
            return;
        }
        newUser.setRealName(realNameEdit->text().trimmed());
        newUser.setPhone(phoneEdit->text().trimmed());
        newUser.setRole(static_cast<UserRole>(roleCombo->currentData().toInt()));
        newUser.setStatus(static_cast<UserStatus>(statusCombo->currentData().toInt()));

        QString errorMsg;
        bool success;
        if (user) {
            success = AuthService::instance().updateUser(newUser, errorMsg);
        } else {
            success = AuthService::instance().createUser(newUser, errorMsg);
        }

        if (success) {
            QMessageBox::information(this, "成功", user ? "用户更新成功" : "用户添加成功");
            loadUsers();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}
