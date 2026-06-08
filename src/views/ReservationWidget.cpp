#include "ReservationWidget.h"
#include "ReservationService.h"
#include "SeatService.h"
#include "AuthService.h"
#include "StyleHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QLabel>
#include <QGraphicsDropShadowEffect>
#include <QGridLayout>

ReservationWidget::ReservationWidget(QWidget* parent)
    : QWidget(parent) {
    setupUI();
    loadReservations();
}

void ReservationWidget::setupUI() {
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
    
    QLabel* titleLabel = new QLabel("预约管理", this);
    titleLabel->setStyleSheet(R"(
        font-size: 28px;
        font-weight: 700;
        color: #0F172A;
        letter-spacing: -0.5px;
    )");
    
    QLabel* subtitleLabel = new QLabel("管理座位预约和签到签退", this);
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

    // 状态筛选
    QLabel* filterLabel = new QLabel("状态", this);
    filterLabel->setStyleSheet("color: #64748B; font-weight: 500; font-size: 13px;");
    m_statusFilter = new QComboBox(this);
    m_statusFilter->setMinimumWidth(140);
    m_statusFilter->setFixedHeight(38);
    m_statusFilter->addItem("全部", -1);
    m_statusFilter->addItem("待签到", 0);
    m_statusFilter->addItem("使用中", 1);
    m_statusFilter->addItem("已完成", 2);
    m_statusFilter->addItem("已取消", 3);
    m_statusFilter->addItem("已超时", 4);

    toolbarLayout->addWidget(filterLabel);
    toolbarLayout->addWidget(m_statusFilter);
    toolbarLayout->addStretch();

    // 操作按钮
    m_newButton = new QPushButton("新建预约", this);
    m_newButton->setStyleSheet(StyleHelper::getPrimaryButtonStyle());
    m_newButton->setFixedHeight(38);
    m_newButton->setMinimumWidth(100);
    m_newButton->setCursor(Qt::PointingHandCursor);

    m_checkInButton = new QPushButton("签到", this);
    m_checkInButton->setStyleSheet(StyleHelper::getSuccessButtonStyle());
    m_checkInButton->setFixedHeight(38);
    m_checkInButton->setMinimumWidth(72);
    m_checkInButton->setCursor(Qt::PointingHandCursor);

    m_checkOutButton = new QPushButton("签退", this);
    m_checkOutButton->setStyleSheet(StyleHelper::getDefaultButtonStyle());
    m_checkOutButton->setFixedHeight(38);
    m_checkOutButton->setMinimumWidth(72);
    m_checkOutButton->setCursor(Qt::PointingHandCursor);

    m_cancelButton = new QPushButton("取消", this);
    m_cancelButton->setStyleSheet(StyleHelper::getDangerButtonStyle());
    m_cancelButton->setFixedHeight(38);
    m_cancelButton->setMinimumWidth(72);
    m_cancelButton->setCursor(Qt::PointingHandCursor);

    toolbarLayout->addWidget(m_newButton);
    toolbarLayout->addWidget(m_checkInButton);
    toolbarLayout->addWidget(m_checkOutButton);
    toolbarLayout->addWidget(m_cancelButton);

    cardLayout->addWidget(toolbarWidget);

    // 分隔线
    QFrame* separator = new QFrame(this);
    separator->setFixedHeight(1);
    separator->setStyleSheet("background-color: #F1F5F9;");
    cardLayout->addWidget(separator);

    // 表格
    m_reservationTable = new QTableWidget(this);
    m_reservationTable->setColumnCount(8);
    m_reservationTable->setHorizontalHeaderLabels({
        "ID", "用户", "座位", "区域", "开始时间", "结束时间", "状态", "创建时间"
    });
    m_reservationTable->horizontalHeader()->setStretchLastSection(true);
    m_reservationTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_reservationTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_reservationTable->verticalHeader()->setVisible(false);
    m_reservationTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_reservationTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_reservationTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_reservationTable->setAlternatingRowColors(false);
    m_reservationTable->setShowGrid(false);
    m_reservationTable->setFocusPolicy(Qt::NoFocus);
    m_reservationTable->verticalHeader()->setDefaultSectionSize(56);
    m_reservationTable->setStyleSheet(StyleHelper::getTableStyle());

    cardLayout->addWidget(m_reservationTable);

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(cardFrame);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 8));
    shadow->setOffset(0, 4);
    cardFrame->setGraphicsEffect(shadow);

    mainLayout->addWidget(cardFrame, 1);

    // 连接信号
    connect(m_statusFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ReservationWidget::onFilterChanged);
    connect(m_newButton, &QPushButton::clicked, this, &ReservationWidget::onNewReservation);
    connect(m_checkInButton, &QPushButton::clicked, this, &ReservationWidget::onCheckIn);
    connect(m_checkOutButton, &QPushButton::clicked, this, &ReservationWidget::onCheckOut);
    connect(m_cancelButton, &QPushButton::clicked, this, &ReservationWidget::onCancel);
}

void ReservationWidget::loadReservations() {
    int statusFilter = m_statusFilter->currentData().toInt();
    auto reservations = ReservationService::instance().getAllReservations();

    m_reservationTable->setRowCount(0);

    for (const auto& r : reservations) {
        // 筛选
        if (statusFilter >= 0 && static_cast<int>(r.getStatus()) != statusFilter) {
            continue;
        }

        int row = m_reservationTable->rowCount();
        m_reservationTable->insertRow(row);

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(r.getId()));
        idItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_reservationTable->setItem(row, 0, idItem);
        
        m_reservationTable->setItem(row, 1, new QTableWidgetItem(r.getUserName()));
        m_reservationTable->setItem(row, 2, new QTableWidgetItem(r.getSeatNumber()));
        m_reservationTable->setItem(row, 3, new QTableWidgetItem(r.getAreaName()));
        m_reservationTable->setItem(row, 4, new QTableWidgetItem(r.getStartTime().toString("MM-dd HH:mm")));
        m_reservationTable->setItem(row, 5, new QTableWidgetItem(r.getEndTime().toString("MM-dd HH:mm")));

        // 状态
        QTableWidgetItem* statusItem = new QTableWidgetItem(Reservation::statusToString(r.getStatus()));
        statusItem->setForeground(Reservation::statusToColor(r.getStatus()));
        statusItem->setData(Qt::UserRole, static_cast<int>(r.getStatus()));
        m_reservationTable->setItem(row, 6, statusItem);

        m_reservationTable->setItem(row, 7, new QTableWidgetItem(r.getCreatedAt().toString("MM-dd HH:mm")));
    }
}

void ReservationWidget::refreshData() {
    loadReservations();
}

void ReservationWidget::onFilterChanged() {
    loadReservations();
}

void ReservationWidget::onNewReservation() {
    showNewReservationDialog();
}

void ReservationWidget::onCheckIn() {
    int row = m_reservationTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要签到的预约");
        return;
    }

    int status = m_reservationTable->item(row, 6)->data(Qt::UserRole).toInt();
    if (status != 0) {
        QMessageBox::warning(this, "提示", "只有待签到状态的预约才能签到");
        return;
    }

    int id = m_reservationTable->item(row, 0)->text().toInt();
    QString errorMsg;
    if (ReservationService::instance().checkIn(id, errorMsg)) {
        QMessageBox::information(this, "成功", "签到成功！");
        loadReservations();
        emit dataChanged();
    } else {
        QMessageBox::critical(this, "错误", errorMsg);
    }
}

void ReservationWidget::onCheckOut() {
    int row = m_reservationTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要签退的预约");
        return;
    }

    int status = m_reservationTable->item(row, 6)->data(Qt::UserRole).toInt();
    if (status != 1) {
        QMessageBox::warning(this, "提示", "只有使用中的预约才能签退");
        return;
    }

    int id = m_reservationTable->item(row, 0)->text().toInt();
    QString errorMsg;
    if (ReservationService::instance().checkOut(id, errorMsg)) {
        QMessageBox::information(this, "成功", "签退成功！");
        loadReservations();
        emit dataChanged();
    } else {
        QMessageBox::critical(this, "错误", errorMsg);
    }
}

void ReservationWidget::onCancel() {
    int row = m_reservationTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "提示", "请先选择要取消的预约");
        return;
    }

    int status = m_reservationTable->item(row, 6)->data(Qt::UserRole).toInt();
    if (status >= 2) {
        QMessageBox::warning(this, "提示", "该预约无法取消");
        return;
    }

    int id = m_reservationTable->item(row, 0)->text().toInt();
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认取消");
    msgBox.setText("确定要取消该预约吗？");
    msgBox.setIcon(QMessageBox::Question);
    QPushButton* yesBtn = msgBox.addButton("确定", QMessageBox::YesRole);
    msgBox.addButton("取消", QMessageBox::NoRole);
    msgBox.exec();
    if (msgBox.clickedButton() == yesBtn) {
        QString errorMsg;
        if (ReservationService::instance().cancelReservation(id, errorMsg)) {
            QMessageBox::information(this, "成功", "预约已取消");
            loadReservations();
            emit dataChanged();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}

void ReservationWidget::showNewReservationDialog() {
    QDialog dialog(this);
    dialog.setWindowTitle("新建预约");
    dialog.setFixedSize(480, 440);
    dialog.setStyleSheet("QDialog { background-color: #FFFFFF; }");

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(32, 32, 32, 28);
    layout->setSpacing(24);

    // 使用网格布局实现对齐
    QGridLayout* formLayout = new QGridLayout();
    formLayout->setSpacing(16);
    formLayout->setColumnStretch(1, 1);

    // 标签样式 - 确保背景透明
    QString labelStyle = "font-weight: 500; color: #374151; font-size: 14px; background: transparent;";
    int inputHeight = 44;

    // 选择区域
    QLabel* areaLabel = new QLabel("选择区域", &dialog);
    areaLabel->setStyleSheet(labelStyle);
    QComboBox* areaCombo = new QComboBox(&dialog);
    areaCombo->setFixedHeight(inputHeight);
    auto areas = SeatService::instance().getEnabledAreas();
    for (const auto& area : areas) {
        areaCombo->addItem(area.getName(), area.getId());
    }
    formLayout->addWidget(areaLabel, 0, 0);
    formLayout->addWidget(areaCombo, 0, 1);

    // 选择座位
    QLabel* seatLabel = new QLabel("选择座位", &dialog);
    seatLabel->setStyleSheet(labelStyle);
    QComboBox* seatCombo = new QComboBox(&dialog);
    seatCombo->setFixedHeight(inputHeight);
    formLayout->addWidget(seatLabel, 1, 0);
    formLayout->addWidget(seatCombo, 1, 1);

    // 开始时间
    QLabel* startLabel = new QLabel("开始时间", &dialog);
    startLabel->setStyleSheet(labelStyle);
    QDateTimeEdit* startTimeEdit = new QDateTimeEdit(&dialog);
    startTimeEdit->setFixedHeight(inputHeight);
    startTimeEdit->setDateTime(QDateTime::currentDateTime().addSecs(300));
    startTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    startTimeEdit->setCalendarPopup(true);
    formLayout->addWidget(startLabel, 2, 0);
    formLayout->addWidget(startTimeEdit, 2, 1);

    // 结束时间
    QLabel* endLabel = new QLabel("结束时间", &dialog);
    endLabel->setStyleSheet(labelStyle);
    QDateTimeEdit* endTimeEdit = new QDateTimeEdit(&dialog);
    endTimeEdit->setFixedHeight(inputHeight);
    endTimeEdit->setDateTime(QDateTime::currentDateTime().addSecs(7500)); // 2小时后
    endTimeEdit->setDisplayFormat("yyyy-MM-dd HH:mm");
    endTimeEdit->setCalendarPopup(true);
    formLayout->addWidget(endLabel, 3, 0);
    formLayout->addWidget(endTimeEdit, 3, 1);

    layout->addLayout(formLayout);
    layout->addStretch();

    // 更新座位列表
    auto updateSeats = [&]() {
        seatCombo->clear();
        int areaId = areaCombo->currentData().toInt();
        auto seats = SeatService::instance().getAvailableSeats(areaId);
        for (const auto& seat : seats) {
            QString text = seat.getSeatNumber();
            if (!seat.getDescription().isEmpty()) {
                text += " (" + seat.getDescription() + ")";
            }
            seatCombo->addItem(text, seat.getId());
        }
    };
    connect(areaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), updateSeats);
    updateSeats();

    // 设置初始焦点到区域选择框，避免日期时间控件自动获得焦点
    areaCombo->setFocus();

    // 按钮
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);
    
    QPushButton* cancelBtn = new QPushButton("取消", &dialog);
    cancelBtn->setStyleSheet(StyleHelper::getDefaultButtonStyle());
    cancelBtn->setFixedSize(100, 44);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    
    QPushButton* confirmBtn = new QPushButton("确认预约", &dialog);
    confirmBtn->setStyleSheet(StyleHelper::getPrimaryButtonStyle());
    confirmBtn->setFixedSize(120, 44);
    confirmBtn->setCursor(Qt::PointingHandCursor);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelBtn);
    buttonLayout->addWidget(confirmBtn);
    layout->addLayout(buttonLayout);

    connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(confirmBtn, &QPushButton::clicked, &dialog, &QDialog::accept);

    if (dialog.exec() == QDialog::Accepted) {
        if (seatCombo->count() == 0) {
            QMessageBox::warning(this, "提示", "该区域没有可用座位");
            return;
        }

        Reservation reservation;
        reservation.setUserId(AuthService::instance().getCurrentUser()->getId());
        reservation.setSeatId(seatCombo->currentData().toInt());
        reservation.setStartTime(startTimeEdit->dateTime());
        reservation.setEndTime(endTimeEdit->dateTime());

        QString errorMsg;
        if (ReservationService::instance().createReservation(reservation, errorMsg)) {
            QMessageBox::information(this, "成功", "预约创建成功！");
            loadReservations();
            emit dataChanged();
        } else {
            QMessageBox::critical(this, "错误", errorMsg);
        }
    }
}
