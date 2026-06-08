#include "SeatService.h"
#include "AreaRepository.h"
#include "SeatRepository.h"
#include "Logger.h"

SeatService& SeatService::instance() {
    static SeatService instance;
    return instance;
}

// 区域管理
bool SeatService::createArea(Area& area, QString& errorMsg) {
    if (area.getName().isEmpty()) {
        errorMsg = "区域名称不能为空";
        return false;
    }

    if (!AreaRepository::instance().create(area)) {
        errorMsg = "创建区域失败";
        return false;
    }
    return true;
}

bool SeatService::updateArea(const Area& area, QString& errorMsg) {
    if (area.getName().isEmpty()) {
        errorMsg = "区域名称不能为空";
        return false;
    }

    if (!AreaRepository::instance().update(area)) {
        errorMsg = "更新区域失败";
        return false;
    }
    return true;
}

bool SeatService::deleteArea(int id, QString& errorMsg) {
    // 检查区域下是否有座位
    int seatCount = SeatRepository::instance().countByArea(id);
    if (seatCount > 0) {
        errorMsg = QString("该区域下有 %1 个座位，请先删除座位").arg(seatCount);
        return false;
    }

    if (!AreaRepository::instance().remove(id)) {
        errorMsg = "删除区域失败";
        return false;
    }
    return true;
}

QList<Area> SeatService::getAllAreas() {
    return AreaRepository::instance().findAll();
}

QList<Area> SeatService::getEnabledAreas() {
    return AreaRepository::instance().findEnabled();
}

std::optional<Area> SeatService::getAreaById(int id) {
    return AreaRepository::instance().findById(id);
}

// 座位管理
bool SeatService::createSeat(Seat& seat, QString& errorMsg) {
    if (seat.getSeatNumber().isEmpty()) {
        errorMsg = "座位编号不能为空";
        return false;
    }

    if (seat.getAreaId() <= 0) {
        errorMsg = "请选择所属区域";
        return false;
    }

    // 检查区域是否存在
    auto area = AreaRepository::instance().findById(seat.getAreaId());
    if (!area) {
        errorMsg = "所选区域不存在";
        return false;
    }

    if (!SeatRepository::instance().create(seat)) {
        errorMsg = "创建座位失败";
        return false;
    }
    return true;
}

bool SeatService::updateSeat(const Seat& seat, QString& errorMsg) {
    if (seat.getSeatNumber().isEmpty()) {
        errorMsg = "座位编号不能为空";
        return false;
    }

    if (!SeatRepository::instance().update(seat)) {
        errorMsg = "更新座位失败";
        return false;
    }
    return true;
}

bool SeatService::deleteSeat(int id, QString& errorMsg) {
    // 检查座位状态
    auto seat = SeatRepository::instance().findById(id);
    if (!seat) {
        errorMsg = "座位不存在";
        return false;
    }

    if (seat->getStatus() == SeatStatus::Occupied || seat->getStatus() == SeatStatus::Reserved) {
        errorMsg = "座位正在使用中，无法删除";
        return false;
    }

    if (!SeatRepository::instance().remove(id)) {
        errorMsg = "删除座位失败";
        return false;
    }
    return true;
}

bool SeatService::updateSeatStatus(int id, SeatStatus status, QString& errorMsg) {
    auto seat = SeatRepository::instance().findById(id);
    if (!seat) {
        errorMsg = "座位不存在";
        return false;
    }

    if (!SeatRepository::instance().updateStatus(id, status)) {
        errorMsg = "更新座位状态失败";
        return false;
    }
    return true;
}

QList<Seat> SeatService::getAllSeats() {
    return SeatRepository::instance().findAll();
}

QList<Seat> SeatService::getSeatsByArea(int areaId) {
    return SeatRepository::instance().findByAreaId(areaId);
}

QList<Seat> SeatService::getAvailableSeats(int areaId) {
    return SeatRepository::instance().findAvailable(areaId);
}

std::optional<Seat> SeatService::getSeatById(int id) {
    return SeatRepository::instance().findById(id);
}

// 统计
AreaStats SeatService::getAreaStats(int areaId) {
    AreaStats stats;
    QList<Seat> seats = (areaId > 0) ? getSeatsByArea(areaId) : getAllSeats();

    for (const auto& seat : seats) {
        stats.totalSeats++;
        switch (seat.getStatus()) {
            case SeatStatus::Available: stats.availableSeats++; break;
            case SeatStatus::Occupied: stats.occupiedSeats++; break;
            case SeatStatus::Reserved: stats.reservedSeats++; break;
            case SeatStatus::Maintenance: stats.maintenanceSeats++; break;
        }
    }
    return stats;
}

int SeatService::getTotalSeatCount() {
    return SeatRepository::instance().count();
}

int SeatService::getAvailableSeatCount() {
    return SeatRepository::instance().countByStatus(SeatStatus::Available);
}
