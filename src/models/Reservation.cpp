#include "Reservation.h"
#include <QColor>

Reservation::Reservation(int id, int userId, int seatId, const QDateTime& startTime,
                         const QDateTime& endTime, ReservationStatus status,
                         const QDateTime& checkInTime, const QDateTime& createdAt)
    : m_id(id), m_userId(userId), m_seatId(seatId), m_startTime(startTime),
      m_endTime(endTime), m_status(status), m_checkInTime(checkInTime),
      m_createdAt(createdAt) {}

QString Reservation::statusToString(ReservationStatus status) {
    switch (status) {
        case ReservationStatus::Pending: return "待签到";
        case ReservationStatus::InUse: return "使用中";
        case ReservationStatus::Completed: return "已完成";
        case ReservationStatus::Cancelled: return "已取消";
        case ReservationStatus::Timeout: return "已超时";
        default: return "未知";
    }
}

QColor Reservation::statusToColor(ReservationStatus status) {
    switch (status) {
        case ReservationStatus::Pending: return QColor("#F59E0B");   // 橙色
        case ReservationStatus::InUse: return QColor("#2563EB");     // 蓝色
        case ReservationStatus::Completed: return QColor("#10B981"); // 绿色
        case ReservationStatus::Cancelled: return QColor("#6B7280"); // 灰色
        case ReservationStatus::Timeout: return QColor("#EF4444");   // 红色
        default: return QColor("#9CA3AF");
    }
}
