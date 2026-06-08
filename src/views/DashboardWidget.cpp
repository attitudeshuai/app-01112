#include "DashboardWidget.h"
#include "SeatService.h"
#include "ReservationService.h"
#include "StyleHelper.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QGraphicsDropShadowEffect>
#include <QLabel>
#include <QTimer>

DashboardWidget::DashboardWidget(QWidget* parent)
    : QWidget(parent) {
    setupUI();
    
    // 定时刷新
    m_refreshTimer = new QTimer(this);
    connect(m_refreshTimer, &QTimer::timeout, this, &DashboardWidget::refreshData);
    m_refreshTimer->start(30000); // 30秒刷新一次
    
    refreshData();
}

void DashboardWidget::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 36, 40, 36);
    mainLayout->setSpacing(28);

    // 标题区域 - 现代简约风格
    QWidget* headerWidget = new QWidget(this);
    headerWidget->setStyleSheet("background: transparent;");
    QVBoxLayout* headerLayout = new QVBoxLayout(headerWidget);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(6);
    
    QLabel* titleLabel = new QLabel("仪表盘", this);
    titleLabel->setStyleSheet(R"(
        font-size: 28px;
        font-weight: 700;
        color: #0F172A;
        letter-spacing: -0.5px;
    )");
    
    QLabel* subtitleLabel = new QLabel("查看实时数据和预约概况", this);
    subtitleLabel->setStyleSheet("font-size: 14px; color: #64748B;");
    
    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(subtitleLabel);
    mainLayout->addWidget(headerWidget);

    // 统计卡片区域
    createStatCards();

    // 最近预约表格
    createRecentTable();
}

void DashboardWidget::createStatCards() {
    QHBoxLayout* cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);

    // 总座位数 - 蓝色主题
    QFrame* totalCard = createStatCard("总座位数", "0", "📊", "#3B82F6", "#EFF6FF");
    m_totalSeatsLabel = totalCard->findChild<QLabel*>("valueLabel");
    cardsLayout->addWidget(totalCard);

    // 可用座位 - 绿色主题
    QFrame* availableCard = createStatCard("可用座位", "0", "✅", "#10B981", "#ECFDF5");
    m_availableSeatsLabel = availableCard->findChild<QLabel*>("valueLabel");
    cardsLayout->addWidget(availableCard);

    // 今日预约 - 紫色主题
    QFrame* todayCard = createStatCard("今日预约", "0", "📅", "#8B5CF6", "#F5F3FF");
    m_todayReservationsLabel = todayCard->findChild<QLabel*>("valueLabel");
    cardsLayout->addWidget(todayCard);

    // 使用中 - 橙色主题
    QFrame* inUseCard = createStatCard("使用中", "0", "🔥", "#F59E0B", "#FFFBEB");
    m_inUseLabel = inUseCard->findChild<QLabel*>("valueLabel");
    cardsLayout->addWidget(inUseCard);

    static_cast<QVBoxLayout*>(layout())->addLayout(cardsLayout);
}

QFrame* DashboardWidget::createStatCard(const QString& title, const QString& value, 
                                         const QString& icon, const QColor& color) {
    return createStatCard(title, value, icon, color.name(), "#F8FAFC");
}

QFrame* DashboardWidget::createStatCard(const QString& title, const QString& value, 
                                         const QString& icon, const QString& accentColor,
                                         const QString& bgTint) {
    QFrame* card = new QFrame(this);
    card->setStyleSheet(QString(R"(
        QFrame {
            background-color: #FFFFFF;
            border-radius: 16px;
            border: none;
        }
    )"));

    // 添加精致阴影
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(24);
    shadow->setColor(QColor(0, 0, 0, 10));
    shadow->setOffset(0, 4);
    card->setGraphicsEffect(shadow);

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);

    // 图标容器 - 带背景色
    QLabel* iconContainer = new QLabel(icon, this);
    iconContainer->setFixedSize(48, 48);
    iconContainer->setAlignment(Qt::AlignCenter);
    iconContainer->setStyleSheet(QString(R"(
        QLabel {
            background-color: %1;
            border-radius: 12px;
            font-size: 22px;
        }
    )").arg(bgTint));

    // 数据区域
    QVBoxLayout* dataLayout = new QVBoxLayout();
    dataLayout->setSpacing(4);
    
    QLabel* titleLabel = new QLabel(title, this);
    titleLabel->setStyleSheet("font-size: 13px; font-weight: 500; color: #64748B;");
    
    QLabel* valueLabel = new QLabel(value, this);
    valueLabel->setObjectName("valueLabel");
    valueLabel->setStyleSheet(QString(R"(
        font-size: 36px;
        font-weight: 700;
        color: %1;
        letter-spacing: -1px;
    )").arg(accentColor));

    dataLayout->addWidget(titleLabel);
    dataLayout->addWidget(valueLabel);

    layout->addWidget(iconContainer);
    layout->addLayout(dataLayout);
    layout->addStretch();

    return card;
}

void DashboardWidget::createRecentTable() {
    QFrame* tableFrame = new QFrame(this);
    tableFrame->setStyleSheet(R"(
        QFrame#tableCard {
            background-color: #FFFFFF;
            border-radius: 16px;
            border: 1px solid #E2E8F0;
        }
    )");
    tableFrame->setObjectName("tableCard");

    QVBoxLayout* frameLayout = new QVBoxLayout(tableFrame);
    frameLayout->setContentsMargins(0, 0, 0, 0);
    frameLayout->setSpacing(0);

    // 标题区域
    QWidget* headerWidget = new QWidget(this);
    headerWidget->setStyleSheet("background: transparent;");
    QHBoxLayout* headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(24, 20, 24, 20);
    
    QLabel* titleLabel = new QLabel("最近预约", this);
    titleLabel->setStyleSheet("font-size: 16px; font-weight: 600; color: #0F172A;");
    
    QLabel* hintLabel = new QLabel("实时更新", this);
    hintLabel->setStyleSheet(R"(
        font-size: 12px;
        color: #10B981;
        padding: 4px 12px;
        background-color: #ECFDF5;
        border-radius: 12px;
        font-weight: 500;
    )");
    
    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(hintLabel);
    frameLayout->addWidget(headerWidget);

    // 分隔线
    QFrame* separator = new QFrame(this);
    separator->setFixedHeight(1);
    separator->setStyleSheet("background-color: #F1F5F9;");
    frameLayout->addWidget(separator);

    // 表格
    m_recentTable = new QTableWidget(this);
    m_recentTable->setColumnCount(6);
    m_recentTable->setHorizontalHeaderLabels({"预约ID", "用户", "座位", "区域", "时间段", "状态"});
    m_recentTable->horizontalHeader()->setStretchLastSection(true);
    m_recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_recentTable->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_recentTable->verticalHeader()->setVisible(false);
    m_recentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_recentTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recentTable->setAlternatingRowColors(false);
    m_recentTable->setShowGrid(false);
    m_recentTable->setFocusPolicy(Qt::NoFocus);
    m_recentTable->verticalHeader()->setDefaultSectionSize(56);
    m_recentTable->setStyleSheet(StyleHelper::getTableStyle());

    frameLayout->addWidget(m_recentTable);

    // 添加阴影
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(tableFrame);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 8));
    shadow->setOffset(0, 4);
    tableFrame->setGraphicsEffect(shadow);

    static_cast<QVBoxLayout*>(layout())->addWidget(tableFrame, 1);
}

void DashboardWidget::refreshData() {
    updateStatistics();
    updateRecentReservations();
}

void DashboardWidget::updateStatistics() {
    // 座位统计
    int totalSeats = SeatService::instance().getTotalSeatCount();
    int availableSeats = SeatService::instance().getAvailableSeatCount();

    // 预约统计
    ReservationStats stats = ReservationService::instance().getStatistics();

    m_totalSeatsLabel->setText(QString::number(totalSeats));
    m_availableSeatsLabel->setText(QString::number(availableSeats));
    m_todayReservationsLabel->setText(QString::number(stats.totalToday));
    m_inUseLabel->setText(QString::number(stats.inUseCount));
}

void DashboardWidget::updateRecentReservations() {
    auto reservations = ReservationService::instance().getTodayReservations();
    
    m_recentTable->setRowCount(0);
    
    int displayCount = qMin(reservations.size(), 10);
    for (int i = 0; i < displayCount; ++i) {
        const auto& r = reservations[i];
        int row = m_recentTable->rowCount();
        m_recentTable->insertRow(row);

        // ID
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(r.getId()));
        idItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_recentTable->setItem(row, 0, idItem);
        
        m_recentTable->setItem(row, 1, new QTableWidgetItem(r.getUserName()));
        m_recentTable->setItem(row, 2, new QTableWidgetItem(r.getSeatNumber()));
        m_recentTable->setItem(row, 3, new QTableWidgetItem(r.getAreaName()));
        m_recentTable->setItem(row, 4, new QTableWidgetItem(
            r.getStartTime().toString("HH:mm") + " - " + r.getEndTime().toString("HH:mm")));

        // 状态标签
        QTableWidgetItem* statusItem = new QTableWidgetItem(Reservation::statusToString(r.getStatus()));
        statusItem->setForeground(Reservation::statusToColor(r.getStatus()));
        m_recentTable->setItem(row, 5, statusItem);
    }
}
