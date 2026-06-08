#ifndef DASHBOARDWIDGET_H
#define DASHBOARDWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QTableWidget>
#include <QFrame>
#include <QTimer>

class DashboardWidget : public QWidget {
    Q_OBJECT

public:
    explicit DashboardWidget(QWidget* parent = nullptr);
    void refreshData();

private:
    void setupUI();
    void createStatCards();
    void createRecentTable();
    void updateStatistics();
    void updateRecentReservations();
    QFrame* createStatCard(const QString& title, const QString& value, 
                           const QString& icon, const QColor& color);
    QFrame* createStatCard(const QString& title, const QString& value, 
                           const QString& icon, const QString& accentColor,
                           const QString& bgTint);

    QLabel* m_totalSeatsLabel;
    QLabel* m_availableSeatsLabel;
    QLabel* m_todayReservationsLabel;
    QLabel* m_inUseLabel;
    QTableWidget* m_recentTable;
    QTimer* m_refreshTimer;
};

#endif // DASHBOARDWIDGET_H
