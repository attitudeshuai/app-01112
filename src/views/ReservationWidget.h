#ifndef RESERVATIONWIDGET_H
#define RESERVATIONWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QComboBox>
#include <QDateTimeEdit>

class ReservationWidget : public QWidget {
    Q_OBJECT

public:
    explicit ReservationWidget(QWidget* parent = nullptr);
    void refreshData();

signals:
    void dataChanged();

private slots:
    void onNewReservation();
    void onCheckIn();
    void onCheckOut();
    void onCancel();
    void onFilterChanged();

private:
    void setupUI();
    void loadReservations();
    void showNewReservationDialog();

    QComboBox* m_statusFilter;
    QTableWidget* m_reservationTable;
    QPushButton* m_newButton;
    QPushButton* m_checkInButton;
    QPushButton* m_checkOutButton;
    QPushButton* m_cancelButton;
};

#endif // RESERVATIONWIDGET_H
