#ifndef USERMANAGEMENTWIDGET_H
#define USERMANAGEMENTWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include "User.h"

class UserManagementWidget : public QWidget {
    Q_OBJECT

public:
    explicit UserManagementWidget(QWidget* parent = nullptr);
    void refreshData();

private slots:
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearchTextChanged(const QString& text);

private:
    void setupUI();
    void loadUsers();
    void showEditDialog(const User* user = nullptr);

    QTableWidget* m_userTable;
    QLineEdit* m_searchEdit;
    QPushButton* m_addButton;
    QPushButton* m_editButton;
    QPushButton* m_deleteButton;
};

#endif // USERMANAGEMENTWIDGET_H
