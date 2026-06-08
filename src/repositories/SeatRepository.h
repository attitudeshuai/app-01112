#ifndef SEATREPOSITORY_H
#define SEATREPOSITORY_H

#include "Seat.h"
#include <QList>
#include <optional>

class SeatRepository {
public:
    static SeatRepository& instance();

    std::optional<Seat> findById(int id);
    QList<Seat> findAll();
    QList<Seat> findByAreaId(int areaId);
    QList<Seat> findAvailable(int areaId = -1);
    bool create(Seat& seat);
    bool update(const Seat& seat);
    bool updateStatus(int id, SeatStatus status);
    bool remove(int id);
    int count();
    int countByArea(int areaId);
    int countByStatus(SeatStatus status);

    // 禁用拷贝
    SeatRepository(const SeatRepository&) = delete;
    SeatRepository& operator=(const SeatRepository&) = delete;

private:
    SeatRepository() = default;
    Seat mapRow(const class QSqlQuery& query);
};

#endif // SEATREPOSITORY_H
