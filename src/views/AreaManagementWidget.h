#ifndef AREAMANAGEMENTWIDGET_H
#define AREAMANAGEMENTWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include "Area.h"

class AreaManagementWidget : public QWidget {
    Q_OBJECT

public:
    explicit AreaManagementWidget(QWidget* parent = nullptr);
    void refreshData();

signals:
    void dataChanged();

private slots:
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearchTextChanged(const QString& text);

private:
    void setupUI();
    void loadAreas();
    void showEditDialog(const Area* area = nullptr);

    QTableWidget* m_areaTable;
    QLineEdit* m_searchEdit;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
};

#endif // AREAMANAGEMENTWIDGET_H
