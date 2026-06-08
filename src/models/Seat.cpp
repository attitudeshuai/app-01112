#include "Seat.h"
#include <QColor>

Seat::Seat(int id, int areaId, const QString& seatNumber, SeatStatus status,
           const QString& description, const QDateTime& createdAt)
    : m_id(id), m_areaId(areaId), m_seatNumber(seatNumber),
      m_status(status), m_description(description), m_createdAt(createdAt) {}

QString Seat::statusToString(SeatStatus status) {
    switch (status) {
        case SeatStatus::Available: return "空闲";
        case SeatStatus::Occupied: return "占用";
        case SeatStatus::Reserved: return "预约中";
        case SeatStatus::Maintenance: return "维护中";
        default: return "未知";
    }
}

QColor Seat::statusToColor(SeatStatus status) {
    switch (status) {
        case SeatStatus::Available: return QColor("#10B981");   // 绿色
        case SeatStatus::Occupied: return QColor("#EF4444");    // 红色
        case SeatStatus::Reserved: return QColor("#F59E0B");    // 橙色
        case SeatStatus::Maintenance: return QColor("#6B7280"); // 灰色
        default: return QColor("#9CA3AF");
    }
}
