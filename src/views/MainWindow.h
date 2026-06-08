#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

class DashboardWidget;
class SeatManagementWidget;
class AreaManagementWidget;
class ReservationWidget;
class UserManagementWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onNavigate(int index);
    void onLogout();
    void onDataChanged();

private:
    void setupUI();
    void createSidebar();
    void createContent();
    void updateUserInfo();
    void setActiveNavButton(int index);

    QWidget* m_centralWidget;
    QWidget* m_sidebar;
    QStackedWidget* m_stackedWidget;
    QLabel* m_userNameLabel;
    QLabel* m_userRoleLabel;

    QList<QPushButton*> m_navButtons;

    DashboardWidget* m_dashboardWidget;
    SeatManagementWidget* m_seatWidget;
    AreaManagementWidget* m_areaWidget;
    ReservationWidget* m_reservationWidget;
    UserManagementWidget* m_userWidget;
};

#endif // MAINWINDOW_H
