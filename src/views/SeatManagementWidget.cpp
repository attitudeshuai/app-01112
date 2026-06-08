#include "SeatManagementWidget.h"
#include "SeatService.h"
#include "StyleHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QTextEdit>
#include <QGridLayout>

SeatManagementWidget::SeatManagementWidget(QWidget* parent)
    : QWidget(parent) {
    setupUI();
    loadAreas();
    loadSeats();
}

void SeatManagementWidget::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 36, 40, 36);
    mainLayout->setSpacing(24);

    // 标题区域
    QWidget* headerWidget = new QWidget(this);
    headerWidget->setStyleSheet("background: transparent;");
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(0);
    
    QVBoxLayout* titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(6);
    
    QLabel* titleLabel = new QLabel("座位管理", this);
    titleLabel->setStyleSheet(R"(
        font-size: 28px;
        font-weight: 700;
        color: #0F172A;
        letter-spacing: -0.5px;
    )");
    
    QLabel* subtitleLabel = new QLabel("管理和配置所有座位信息", this);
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

    // 区域筛选
    QLabel* filterLabel = new QLabel("区域", this);
    filterLabel->setStyleSheet("color: #64748B; font-weight: 500; font-size: 13px;");
    m_areaFilterCombo = new QComboBox(this);
    m_areaFilterCombo->setMinimumWidth(180);
    m_areaFilterCombo->setFixedHeight(38);

    // 搜索框
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("搜索座位编号...");
    m_searchEdit->setFixedWidth(200);
    m_searchEdit->setFixedHeight(38);

    toolbarLayout->addWidget(filterLabel);
    toolbarLayout->addWidget(m_areaFilterCombo);
    toolbarLayout->addSpacing(8);
    toolbarLayout->addWidget(m_searchEdit);
    toolbarLayout->addStretch();

    // 操作按钮
    m_addButton = new QPushButton("添加座位", this);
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
    m_seatTable = new QTableWidget(this);
    m_seatTable->setColumnCount(6);
    m_seatTable->setHorizontalHeaderLabels({"ID", "座位编号", "所属区域", "状态", "描述", "创建时间"});
    m_seatTable->horizontalHeader()->setStretchLastSection(true);
    m_seatTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_seatTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_seatTable->verticalHeader()->setVisible(false);
    m_seatTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_seatTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_seatTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_seatTable->setAlternatingRowColors(false);
    m_seatTable->setShowGrid(false);
    m_seatTable->setFocusPolicy(Qt::NoFocus);
    m_seatTable->verticalHeader()->setDefaultSectionSize(56);
    m_seatTable->setStyleSheet(StyleHelper::getTableStyle());

    cardLayout->addWidget(m_seatTable);

    // 添加阴影
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(cardFrame);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 8));
    shadow->setOffset(0, 4);
    cardFrame->setGraphicsEffect(shadow);

    mainLayout->addWidget(cardFrame, 1);

    // 连接信号
    connect(m_areaFilterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SeatManagementWidget::onAreaFilterChanged);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &SeatManagementWidget::onSearchTextChanged);
    connect(m_addButton, &QPushButton::clicked, this, &SeatManagementWidget::onAddClicked);
    connect(m_editButton, &QPushButton::clicked, this, &SeatManagementWidget::onEditClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &SeatManagementWidget::onDeleteClicked);
}

void SeatManagementWidget::loadAreas() {
    m_areaFilterCombo->clear();
    m_areaFilterCombo->addItem("全部区域", -1);
    
    auto areas = SeatService::instance().getAllAreas();
    for (const auto& area : areas) {
        m_areaFilterCombo->addItem(area.getName(), area.getId());
    }
}

void SeatManagementWidget::loadSeats() {
    int areaId = m_areaFilterCombo->currentData().toInt();
    QString searchText = m_searchEdit->text().trimmed().toLower();

    QList<Seat> seats;
    if (areaId > 0) {
        seats = SeatService::instance().getSeatsByArea(areaId);
    } else {
        seats = SeatService::instance().getAllSeats();
    }

    m_seatTable->setRowCount(0);

    for (const auto& seat : seats) {
        // 搜索过滤
        if (!searchText.isEmpty() && 
            !seat.getSeatNumber().toLower().contains(searchText)) {
            continue;
        }

        int row = m_seatTable->rowCount();
        m_seatTable->insertRow(row);

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(seat.getId()));
        idItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_seatTable->setItem(row, 0, idItem);
        
        m_seatTable->setItem(row, 1, new QTableWidgetItem(seat.getSeatNumber()));
        m_seatTable->setItem(row, 2, new QTableWidgetItem(seat.getAreaName()));

        // 状态
        QTableWidgetItem* statusItem = new QTableWidgetItem(Seat::statusToString(seat.getStatus()));
        statusItem->setForeground(Seat::statusToColor(seat.getStatus()));
        statusItem->setData(Qt::UserRole, static_cast<int>(seat.getStatus()));
        m_seatTable->setItem(row, 3, statusItem);

        m_seatTable->setItem(row, 4, new QTableWidgetItem(seat.getDescription()));
        m_seatTable->setItem(row, 5, new QTableWidgetItem(seat.getCreatedAt().toString("yyyy-MM-dd HH:mm")));
    }
}

void SeatManagementWidget::refreshData() {
    loadAreas();
    loadSeats();
}

void SeatManagementWidget::onAreaFilterChanged(int index) {
    Q_UNUSED(index);
    loadSeats();
}

void SeatManagementWidget::onSearchTextChanged(const QString& text) {
    Q_UNUSED(text);
    loadSeats();
}

void SeatManagementWidget::onAddClicked() {
    showEditDialog();
}

void SeatManagementWidget::onEditClicked() {
    int row = m_seatTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要编辑的座位");
        return;
    }

    int id = m_seatTable->item(row, 0)->text().toInt();
    auto seat = SeatService::instance().getSeatById(id);
    if (seat) {
        Seat s = seat.value();
        showEditDialog(&s);
    }
}

void SeatManagementWidget::onDeleteClicked() {
    int row = m_seatTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要删除的座位");
        return;
    }

    int id = m_seatTable->item(row, 0)->text().toInt();
    QString seatNumber = m_seatTable->item(row, 1)->text();

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认删除");
    msgBox.setText(QString("确定要删除座位 \"%1\" 吗？").arg(seatNumber));
    msgBox.setIcon(QMessageBox::Question);
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.exec();
    if (msgBox.clickedButton() == yesBtn) {
        QString errorMsg;
        if (SeatService::instance().deleteSeat(id, errorMsg)) {
            QMessageBox::information(this, "成功", "座位删除成功");
            loadSeats();
            emit dataChanged();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}

void SeatManagementWidget::onStatusChanged() {
    // 座位状态变更处理
    loadSeats();
    emit dataChanged();
}

void SeatManagementWidget::showEditDialog(const Seat* seat) {
    QDialog dialog(this);
    dialog.setWindowTitle(seat ? "编辑座位" : "添加座位");
    dialog.setFixedSize(440, 400);
    dialog.setStyleSheet("QDialog { background-color: #FFFFFF; }");

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(28, 28, 28, 24);
    layout->setSpacing(20);

    // 使用网格布局
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(16);
    formLayout->setColumnStretch(1, 1);

    QString labelStyle = "font-weight: 500; color: #374151; font-size: 14px; background: transparent;";
    int inputHeight = 42;

    // 所属区域
    QLabel* areaLabel = new QLabel("所属区域", &dialog);
    areaLabel->setStyleSheet(labelStyle);
    QComboBox* areaCombo = new QComboBox(&dialog);
    areaCombo->setFixedHeight(inputHeight);
    auto areas = SeatService::instance().getAllAreas();
    for (const auto& area : areas) {
        areaCombo->addItem(area.getName(), area.getId());
    }
    if (seat) {
        int idx = areaCombo->findData(seat->getAreaId());
        if (idx >= 0) areaCombo->setCurrentIndex(idx);
    }
    formLayout->addWidget(areaLabel, 0, 0);
    formLayout->addWidget(areaCombo, 0, 1);

    // 座位编号
    QLabel* numberLabel = new QLabel("座位编号", &dialog);
    numberLabel->setStyleSheet(labelStyle);
    QLineEdit* numberEdit = new QLineEdit(&dialog);
    numberEdit->setFixedHeight(inputHeight);
    numberEdit->setPlaceholderText("例如: A-01");
    if (seat) numberEdit->setText(seat->getSeatNumber());
    formLayout->addWidget(numberLabel, 1, 0);
    formLayout->addWidget(numberEdit, 1, 1);

    // 状态
    QLabel* statusLabel = new QLabel("状态", &dialog);
    statusLabel->setStyleSheet(labelStyle);
    QComboBox* statusCombo = new QComboBox(&dialog);
    statusCombo->setFixedHeight(inputHeight);
    statusCombo->addItem("空闲", static_cast<int>(SeatStatus::Available));
    statusCombo->addItem("占用", static_cast<int>(SeatStatus::Occupied));
    statusCombo->addItem("预约中", static_cast<int>(SeatStatus::Reserved));
    statusCombo->addItem("维护中", static_cast<int>(SeatStatus::Maintenance));
    if (seat) {
        int idx = statusCombo->findData(static_cast<int>(seat->getStatus()));
        if (idx >= 0) statusCombo->setCurrentIndex(idx);
    }
    formLayout->addWidget(statusLabel, 2, 0);
    formLayout->addWidget(statusCombo, 2, 1);

    // 描述
    QLabel* descLabel = new QLabel("描述", &dialog);
    descLabel->setStyleSheet(labelStyle);
    QLineEdit* descEdit = new QLineEdit(&dialog);
    descEdit->setFixedHeight(inputHeight);
    descEdit->setPlaceholderText("可选，座位描述信息");
    if (seat) descEdit->setText(seat->getDescription());
    formLayout->addWidget(descLabel, 3, 0);
    formLayout->addWidget(descEdit, 3, 1);

    layout->addLayout(formLayout);
    layout->addStretch();

    // 按钮
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton* cancelBtn = new QPushButton("取消", &dialog);
    cancelBtn->setStyleSheet(StyleHelper::getDefaultButtonStyle());
    cancelBtn->setFixedSize(100, 42);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    
    QPushButton* saveBtn = new QPushButton("保存", &dialog);
    saveBtn->setStyleSheet(StyleHelper::getPrimaryButtonStyle());
    saveBtn->setFixedSize(100, 42);
    saveBtn->setCursor(Qt::PointingHandCursor);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addWidget(saveBtn);
    layout->addLayout(buttonLayout);

    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(saveBtn, &QPushButton::clicked, &dialog, &QDialog::accept);

    // 设置初始焦点
    areaCombo->setFocus();

    if (dialog.exec() == QDialog::Accepted) {
        Seat newSeat;
        if (seat) newSeat.setId(seat->getId());
        newSeat.setAreaId(areaCombo->currentData().toInt());
        newSeat.setSeatNumber(numberEdit->text().trimmed());
        newSeat.setStatus(static_cast<SeatStatus>(statusCombo->currentData().toInt()));
        newSeat.setDescription(descEdit->text().trimmed());

        QString errorMsg;
        bool success;
        if (seat) {
            success = SeatService::instance().updateSeat(newSeat, errorMsg);
        } else {
            success = SeatService::instance().createSeat(newSeat, errorMsg);
        }

        if (success) {
            QMessageBox::information(this, "成功", seat ? "座位更新成功" : "座位添加成功");
            loadSeats();
            emit dataChanged();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}
