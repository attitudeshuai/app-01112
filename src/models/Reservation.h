#ifndef RESERVATION_H
#define RESERVATION_H

#include <QString>
#include <QDateTime>

enum class ReservationStatus {
    Pending = 0,    // 待签到
    InUse = 1,      // 使用中
    Completed = 2,  // 已完成
    Cancelled = 3,  // 已取消
    Timeout = 4     // 超时
};

class Reservation {
public:
    Reservation() = default;
    Reservation(int id, int userId, int seatId, const QDateTime& startTime,
                const QDateTime& endTime, ReservationStatus status,
                const QDateTime& checkInTime, const QDateTime& createdAt);

    // Getters
    int getId() const { return m_id; }
    int getUserId() const { return m_userId; }
    int getSeatId() const { return m_seatId; }
    QDateTime getStartTime() const { return m_startTime; }
    QDateTime getEndTime() const { return m_endTime; }
    ReservationStatus getStatus() const { return m_status; }
    QDateTime getCheckInTime() const { return m_checkInTime; }
    QDateTime getCreatedAt() const { return m_createdAt; }
    QString getUserName() const { return m_userName; }
    QString getSeatNumber() const { return m_seatNumber; }
    QString getAreaName() const { return m_areaName; }

    // Setters
    void setId(int id) { m_id = id; }
    void setUserId(int userId) { m_userId = userId; }
    void setSeatId(int seatId) { m_seatId = seatId; }
    void setStartTime(const QDateTime& startTime) { m_startTime = startTime; }
    void setEndTime(const QDateTime& endTime) { m_endTime = endTime; }
    void setStatus(ReservationStatus status) { m_status = status; }
    void setCheckInTime(const QDateTime& checkInTime) { m_checkInTime = checkInTime; }
    void setCreatedAt(const QDateTime& createdAt) { m_createdAt = createdAt; }
    void setUserName(const QString& userName) { m_userName = userName; }
    void setSeatNumber(const QString& seatNumber) { m_seatNumber = seatNumber; }
    void setAreaName(const QString& areaName) { m_areaName = areaName; }

    static QString statusToString(ReservationStatus status);
    static QColor statusToColor(ReservationStatus status);

private:
    int m_id = 0;
    int m_userId = 0;
    int m_seatId = 0;
    QDateTime m_startTime;
    QDateTime m_endTime;
    ReservationStatus m_status = ReservationStatus::Pending;
    QDateTime m_checkInTime;
    QDateTime m_createdAt;
    // 关联字段
    QString m_userName;
    QString m_seatNumber;
    QString m_areaName;
};

#endif // RESERVATION_H
