#ifndef SEATSERVICE_H
#define SEATSERVICE_H

#include "Seat.h"
#include "Area.h"
#include <QString>
#include <QList>
#include <optional>

struct AreaStats {
    int totalSeats = 0;
    int availableSeats = 0;
    int occupiedSeats = 0;
    int reservedSeats = 0;
    int maintenanceSeats = 0;
};

class SeatService {
public:
    static SeatService& instance();

    // 区域管理
    bool createArea(Area& area, QString& errorMsg);
    bool updateArea(const Area& area, QString& errorMsg);
    bool deleteArea(int id, QString& errorMsg);
    QList<Area> getAllAreas();
    QList<Area> getEnabledAreas();
    std::optional<Area> getAreaById(int id);

    // 座位管理
    bool createSeat(Seat& seat, QString& errorMsg);
    bool updateSeat(const Seat& seat, QString& errorMsg);
    bool deleteSeat(int id, QString& errorMsg);
    bool updateSeatStatus(int id, SeatStatus status, QString& errorMsg);
    QList<Seat> getAllSeats();
    QList<Seat> getSeatsByArea(int areaId);
    QList<Seat> getAvailableSeats(int areaId = -1);
    std::optional<Seat> getSeatById(int id);

    // 统计
    AreaStats getAreaStats(int areaId);
    int getTotalSeatCount();
    int getAvailableSeatCount();

    // 禁用拷贝
    SeatService(const SeatService&) = delete;
    SeatService& operator=(const SeatService&) = delete;

private:
    SeatService() = default;
};

#endif // SEATSERVICE_H
