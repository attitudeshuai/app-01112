#include "ReservationService.h"
#include "ReservationRepository.h"
#include "SeatRepository.h"
#include "Logger.h"

ReservationService& ReservationService::instance() {
    static ReservationService instance;
    return instance;
}

bool ReservationService::createReservation(Reservation& reservation, QString& errorMsg) {
    // 验证座位
    auto seat = SeatRepository::instance().findById(reservation.getSeatId());
    if (!seat) {
        errorMsg = "座位不存在";
        return false;
    }

    if (seat->getStatus() == SeatStatus::Maintenance) {
        errorMsg = "该座位正在维护中，无法预约";
        return false;
    }

    // 验证时间
    if (reservation.getStartTime() >= reservation.getEndTime()) {
        errorMsg = "结束时间必须晚于开始时间";
        return false;
    }

    if (reservation.getStartTime() < QDateTime::currentDateTime().addSecs(-300)) {
        errorMsg = "开始时间不能早于当前时间";
        return false;
    }

    // 检查时间冲突
    if (ReservationRepository::instance().hasConflict(
            reservation.getSeatId(), 
            reservation.getStartTime(), 
            reservation.getEndTime())) {
        errorMsg = "该时间段已被预约";
        return false;
    }

    reservation.setStatus(ReservationStatus::Pending);

    if (!ReservationRepository::instance().create(reservation)) {
        errorMsg = "创建预约失败";
        return false;
    }

    // 更新座位状态为预约中
    SeatRepository::instance().updateStatus(reservation.getSeatId(), SeatStatus::Reserved);

    return true;
}

bool ReservationService::cancelReservation(int id, QString& errorMsg) {
    auto reservation = ReservationRepository::instance().findById(id);
    if (!reservation) {
        errorMsg = "预约记录不存在";
        return false;
    }

    if (reservation->getStatus() == ReservationStatus::Completed ||
        reservation->getStatus() == ReservationStatus::Cancelled) {
        errorMsg = "该预约已结束或已取消";
        return false;
    }

    // 更新预约状态
    if (!ReservationRepository::instance().updateStatus(id, ReservationStatus::Cancelled)) {
        errorMsg = "取消预约失败";
        return false;
    }

    // 检查该座位是否还有其他预约，没有则恢复空闲状态
    auto seatReservations = ReservationRepository::instance().findBySeatId(reservation->getSeatId());
    bool hasActiveReservation = false;
    for (const auto& r : seatReservations) {
        if (r.getId() != id && 
            (r.getStatus() == ReservationStatus::Pending || 
             r.getStatus() == ReservationStatus::InUse)) {
            hasActiveReservation = true;
            break;
        }
    }

    if (!hasActiveReservation) {
        SeatRepository::instance().updateStatus(reservation->getSeatId(), SeatStatus::Available);
    }

    Logger::info("ReservationService", QString("取消预约成功: ID=%1").arg(id));
    return true;
}

bool ReservationService::checkIn(int id, QString& errorMsg) {
    auto reservation = ReservationRepository::instance().findById(id);
    if (!reservation) {
        errorMsg = "预约记录不存在";
        return false;
    }

    if (reservation->getStatus() != ReservationStatus::Pending) {
        errorMsg = "只有待签到的预约才能签到";
        return false;
    }

    // 检查是否在预约时间范围内（允许提前15分钟签到）
    QDateTime now = QDateTime::currentDateTime();
    QDateTime earliestCheckIn = reservation->getStartTime().addSecs(-15 * 60);
    
    if (now < earliestCheckIn) {
        errorMsg = "签到时间过早，请在预约开始前15分钟内签到";
        return false;
    }

    if (now.time() > reservation->getEndTime().time()) {
        // 预约已过期，标记为超时
        ReservationRepository::instance().updateStatus(id, ReservationStatus::Timeout);
        SeatRepository::instance().updateStatus(reservation->getSeatId(), SeatStatus::Available);
        errorMsg = "预约已超时";
        return false;
    }

    // 执行签到
    if (!ReservationRepository::instance().checkIn(id)) {
        errorMsg = "签到失败";
        return false;
    }

    // 更新座位状态为占用
    SeatRepository::instance().updateStatus(reservation->getSeatId(), SeatStatus::Occupied);

    Logger::info("ReservationService", QString("签到成功: ID=%1").arg(id));
    return true;
}

bool ReservationService::checkOut(int id, QString& errorMsg) {
    auto reservation = ReservationRepository::instance().findById(id);
    if (!reservation) {
        errorMsg = "预约记录不存在";
        return false;
    }

    if (reservation->getStatus() != ReservationStatus::InUse) {
        errorMsg = "只有使用中的预约才能签退";
        return false;
    }

    // 更新预约状态为已完成
    if (!ReservationRepository::instance().updateStatus(id, ReservationStatus::Completed)) {
        errorMsg = "签退失败";
        return false;
    }

    // 检查该座位是否还有其他预约
    auto seatReservations = ReservationRepository::instance().findBySeatId(reservation->getSeatId());
    bool hasActiveReservation = false;
    for (const auto& r : seatReservations) {
        if (r.getId() != id && 
            (r.getStatus() == ReservationStatus::Pending || 
             r.getStatus() == ReservationStatus::InUse)) {
            hasActiveReservation = true;
            break;
        }
    }

    // 更新座位状态
    if (hasActiveReservation) {
        SeatRepository::instance().updateStatus(reservation->getSeatId(), SeatStatus::Reserved);
    } else {
        SeatRepository::instance().updateStatus(reservation->getSeatId(), SeatStatus::Available);
    }

    Logger::info("ReservationService", QString("签退成功: ID=%1").arg(id));
    return true;
}

QList<Reservation> ReservationService::getAllReservations() {
    return ReservationRepository::instance().findAll();
}

QList<Reservation> ReservationService::getReservationsByUser(int userId) {
    return ReservationRepository::instance().findByUserId(userId);
}

QList<Reservation> ReservationService::getActiveReservations(int userId) {
    return ReservationRepository::instance().findActive(userId);
}

QList<Reservation> ReservationService::getTodayReservations() {
    return ReservationRepository::instance().findToday();
}

std::optional<Reservation> ReservationService::getReservationById(int id) {
    return ReservationRepository::instance().findById(id);
}

ReservationStats ReservationService::getStatistics() {
    return ReservationRepository::instance().getStatistics();
}
