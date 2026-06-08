#include "AreaManagementWidget.h"
#include "SeatService.h"
#include "StyleHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QGridLayout>

AreaManagementWidget::AreaManagementWidget(QWidget* parent)
    : QWidget(parent) {
    setupUI();
    loadAreas();
}

void AreaManagementWidget::setupUI() {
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
    
    QLabel* titleLabel = new QLabel("区域管理", this);
    titleLabel->setStyleSheet(R"(
        font-size: 28px;
        font-weight: 700;
        color: #0F172A;
        letter-spacing: -0.5px;
    )");
    
    QLabel* subtitleLabel = new QLabel("管理和配置自习室区域", this);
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
    m_searchEdit->setPlaceholderText("搜索区域名称...");
    m_searchEdit->setFixedWidth(220);
    m_searchEdit->setFixedHeight(38);

    toolbarLayout->addWidget(m_searchEdit);
    toolbarLayout->addStretch();

    m_addButton = new QPushButton("添加区域", this);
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
    m_areaTable = new QTableWidget(this);
    m_areaTable->setColumnCount(6);
    m_areaTable->setHorizontalHeaderLabels({"ID", "区域名称", "描述", "容量", "状态", "创建时间"});
    m_areaTable->horizontalHeader()->setStretchLastSection(true);
    m_areaTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_areaTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_areaTable->verticalHeader()->setVisible(false);
    m_areaTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_areaTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_areaTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_areaTable->setAlternatingRowColors(false);
    m_areaTable->setShowGrid(false);
    m_areaTable->setFocusPolicy(Qt::NoFocus);
    m_areaTable->verticalHeader()->setDefaultSectionSize(56);
    m_areaTable->setStyleSheet(StyleHelper::getTableStyle());

    cardLayout->addWidget(m_areaTable);

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(cardFrame);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 8));
    shadow->setOffset(0, 4);
    cardFrame->setGraphicsEffect(shadow);

    mainLayout->addWidget(cardFrame, 1);

    // 连接信号
    connect(m_searchEdit, &QLineEdit::textChanged, this, &AreaManagementWidget::onSearchTextChanged);
    connect(m_addButton, &QPushButton::clicked, this, &AreaManagementWidget::onAddClicked);
    connect(m_editButton, &QPushButton::clicked, this, &AreaManagementWidget::onEditClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &AreaManagementWidget::onDeleteClicked);
}

void AreaManagementWidget::onSearchTextChanged(const QString& text) {
    Q_UNUSED(text);
    loadAreas();
}

void AreaManagementWidget::loadAreas() {
    QString searchText = m_searchEdit->text().trimmed().toLower();
    auto areas = SeatService::instance().getAllAreas();
    m_areaTable->setRowCount(0);

    for (const auto& area : areas) {
        // 搜索过滤
        if (!searchText.isEmpty() && 
            !area.getName().toLower().contains(searchText)) {
            continue;
        }

        int row = m_areaTable->rowCount();
        m_areaTable->insertRow(row);

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(area.getId()));
        idItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_areaTable->setItem(row, 0, idItem);
        
        m_areaTable->setItem(row, 1, new QTableWidgetItem(area.getName()));
        m_areaTable->setItem(row, 2, new QTableWidgetItem(area.getDescription()));
        
        QTableWidgetItem* capacityItem = new QTableWidgetItem(QString::number(area.getCapacity()));
        capacityItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_areaTable->setItem(row, 3, capacityItem);

        QTableWidgetItem* statusItem = new QTableWidgetItem(Area::statusToString(area.getStatus()));
        statusItem->setForeground(area.isEnabled() ? StyleHelper::successColor() : StyleHelper::dangerColor());
        m_areaTable->setItem(row, 4, statusItem);

        m_areaTable->setItem(row, 5, new QTableWidgetItem(area.getCreatedAt().toString("yyyy-MM-dd HH:mm")));
    }
}

void AreaManagementWidget::refreshData() {
    loadAreas();
}

void AreaManagementWidget::onAddClicked() {
    showEditDialog();
}

void AreaManagementWidget::onEditClicked() {
    int row = m_areaTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的区域");
        return;
    }

    int id = m_areaTable->item(row, 0)->text().toInt();
    auto area = SeatService::instance().getAreaById(id);
    if (area) {
        Area a = area.value();
        showEditDialog(&a);
    }
}

void AreaManagementWidget::onDeleteClicked() {
    int row = m_areaTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的区域");
        return;
    }

    int id = m_areaTable->item(row, 0)->text().toInt();
    QString areaName = m_areaTable->item(row, 1)->text();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认删除");
    msgBox.setText(QString("确定要删除区域 \"%1\" 吗？").arg(areaName));
    msgBox.setIcon(QMessageBox::Question);
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.exec();
    if (msgBox.clickedButton() == yesBtn) {
        QString errorMsg;
        if (SeatService::instance().deleteArea(id, errorMsg)) {
            QMessageBox::information(this, "成功", "区域删除成功");
            loadAreas();
            emit dataChanged();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}

void AreaManagementWidget::showEditDialog(const Area* area) {
    QDialog dialog(this);
    dialog.setWindowTitle(area ? "编辑区域" : "添加区域");
    dialog.setFixedSize(480, 460);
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

    // 区域名称
    QLabel* nameLabel = new QLabel("区域名称", &dialog);
    nameLabel->setStyleSheet(labelStyle);
    QLineEdit* nameEdit = new QLineEdit(&dialog);
    nameEdit->setFixedHeight(inputHeight);
    nameEdit->setPlaceholderText("例如: A区-静音阅读区");
    if (area) nameEdit->setText(area->getName());
    formLayout->addWidget(nameLabel, 0, 0);
    formLayout->addWidget(nameEdit, 0, 1);

    // 描述
    QLabel* descLabel = new QLabel("描述", &dialog);
    descLabel->setStyleSheet(labelStyle);
    descLabel->setAlignment(Qt::AlignTop);
    QTextEdit* descEdit = new QTextEdit(&dialog);
    descEdit->setFixedHeight(90);
    descEdit->setPlaceholderText("请输入区域描述信息");
    descEdit->setStyleSheet(R"(
        QTextEdit {
            padding: 10px 14px;
            border: 1px solid #E2E8F0;
            border-radius: 10px;
            background-color: #FFFFFF;
            font-size: 14px;
        }
        QTextEdit:focus {
            border: 2px solid #3B82F6;
        }
    )");
    if (area) descEdit->setText(area->getDescription());
    formLayout->addWidget(descLabel, 1, 0, Qt::AlignTop);
    formLayout->addWidget(descEdit, 1, 1);

    // 容量
    QLabel* capacityLabel = new QLabel("容量", &dialog);
    capacityLabel->setStyleSheet(labelStyle);
    QSpinBox* capacitySpin = new QSpinBox(&dialog);
    capacitySpin->setFixedHeight(inputHeight);
    capacitySpin->setRange(0, 1000);
    if (area) capacitySpin->setValue(area->getCapacity());
    formLayout->addWidget(capacityLabel, 2, 0);
    formLayout->addWidget(capacitySpin, 2, 1);

    // 状态
    QLabel* statusLabel = new QLabel("状态", &dialog);
    statusLabel->setStyleSheet(labelStyle);
    QComboBox* statusCombo = new QComboBox(&dialog);
    statusCombo->setFixedHeight(inputHeight);
    statusCombo->addItem("启用", 1);
    statusCombo->addItem("禁用", 0);
    if (area) {
        int idx = statusCombo->findData(area->getStatus());
        if (idx >= 0) statusCombo->setCurrentIndex(idx);
    }
    formLayout->addWidget(statusLabel, 3, 0);
    formLayout->addWidget(statusCombo, 3, 1);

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
    nameEdit->setFocus();

    if (dialog.exec() == QDialog::Accepted) {
        Area newArea;
        if (area) newArea.setId(area->getId());
        newArea.setName(nameEdit->text().trimmed());
        newArea.setDescription(descEdit->toPlainText().trimmed());
        newArea.setCapacity(capacitySpin->value());
        newArea.setStatus(statusCombo->currentData().toInt());

        QString errorMsg;
        bool success;
        if (area) {
            success = SeatService::instance().updateArea(newArea, errorMsg);
        } else {
            success = SeatService::instance().createArea(newArea, errorMsg);
        }

        if (success) {
            QMessageBox::information(this, "成功", area ? "区域更新成功" : "区域添加成功");
            loadAreas();
            emit dataChanged();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}
