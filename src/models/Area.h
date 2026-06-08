#ifndef AREA_H
#define AREA_H

#include <QString>
#include <QDateTime>

class Area {
public:
    Area() = default;
    Area(int id, const QString& name, const QString& description,
         int capacity, int status, const QDateTime& createdAt);

    // Getters
    int getId() const { return m_id; }
    QString getName() const { return m_name; }
    QString getDescription() const { return m_description; }
    int getCapacity() const { return m_capacity; }
    int getStatus() const { return m_status; }
    QDateTime getCreatedAt() const { return m_createdAt; }

    // Setters
    void setId(int id) { m_id = id; }
    void setName(const QString& name) { m_name = name; }
    void setDescription(const QString& description) { m_description = description; }
    void setCapacity(int capacity) { m_capacity = capacity; }
    void setStatus(int status) { m_status = status; }
    void setCreatedAt(const QDateTime& createdAt) { m_createdAt = createdAt; }

    bool isEnabled() const { return m_status == 1; }
    static QString statusToString(int status);

private:
    int m_id = 0;
    QString m_name;
    QString m_description;
    int m_capacity = 0;
    int m_status = 1;
    QDateTime m_createdAt;
};

#endif // AREA_H
