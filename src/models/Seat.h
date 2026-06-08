#ifndef SEAT_H
#define SEAT_H

#include <QString>
#include <QDateTime>

enum class SeatStatus {
    Available = 0,  // 空闲
    Occupied = 1,   // 占用
    Reserved = 2,   // 预约中
    Maintenance = 3 // 维护
};

class Seat {
public:
    Seat() = default;
    Seat(int id, int areaId, const QString& seatNumber, SeatStatus status,
         const QString& description, const QDateTime& createdAt);

    // Getters
    int getId() const { return m_id; }
    int getAreaId() const { return m_areaId; }
    QString getSeatNumber() const { return m_seatNumber; }
    SeatStatus getStatus() const { return m_status; }
    QString getDescription() const { return m_description; }
    QDateTime getCreatedAt() const { return m_createdAt; }
    QString getAreaName() const { return m_areaName; }

    // Setters
    void setId(int id) { m_id = id; }
    void setAreaId(int areaId) { m_areaId = areaId; }
    void setSeatNumber(const QString& seatNumber) { m_seatNumber = seatNumber; }
    void setStatus(SeatStatus status) { m_status = status; }
    void setDescription(const QString& description) { m_description = description; }
    void setCreatedAt(const QDateTime& createdAt) { m_createdAt = createdAt; }
    void setAreaName(const QString& areaName) { m_areaName = areaName; }

    bool isAvailable() const { return m_status == SeatStatus::Available; }
    static QString statusToString(SeatStatus status);
    static QColor statusToColor(SeatStatus status);

private:
    int m_id = 0;
    int m_areaId = 0;
    QString m_seatNumber;
    SeatStatus m_status = SeatStatus::Available;
    QString m_description;
    QDateTime m_createdAt;
    QString m_areaName; // 关联字段
};

#endif // SEAT_H
