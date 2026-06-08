#ifndef SEATMANAGEMENTWIDGET_H
#define SEATMANAGEMENTWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QComboBox>
#include <QPushButton>
#include <QLineEdit>
#include "Seat.h"

class SeatManagementWidget : public QWidget {
    Q_OBJECT

public:
    explicit SeatManagementWidget(QWidget* parent = nullptr);
    void refreshData();

signals:
    void dataChanged();

private slots:
    void onAreaFilterChanged(int index);
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onStatusChanged();
    void onSearchTextChanged(const QString& text);

private:
    void setupUI();
    void loadAreas();
    void loadSeats();
    void showEditDialog(const Seat* seat = nullptr);

    QComboBox* m_areaFilterCombo;
    QLineEdit* m_searchEdit;
    QTableWidget* m_seatTable;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
};

#endif // SEATMANAGEMENTWIDGET_H
