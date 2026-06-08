#ifndef RESERVATIONREPOSITORY_H
#define RESERVATIONREPOSITORY_H

#include "Reservation.h"
#include <QList>
#include <optional>

struct ReservationStats {
    int totalToday = 0;
    int pendingCount = 0;
    int inUseCount = 0;
    int completedCount = 0;
    int cancelledCount = 0;
};

class ReservationRepository {
public:
    static ReservationRepository& instance();

    std::optional<Reservation> findById(int id);
    QList<Reservation> findAll();
    QList<Reservation> findByUserId(int userId);
    QList<Reservation> findBySeatId(int seatId);
    QList<Reservation> findToday();
    QList<Reservation> findPending();
    QList<Reservation> findActive(int userId);
    bool create(Reservation& reservation);
    bool update(const Reservation& reservation);
    bool updateStatus(int id, ReservationStatus status);
    bool checkIn(int id);
    bool remove(int id);
    ReservationStats getStatistics();
    bool hasConflict(int seatId, const QDateTime& startTime, const QDateTime& endTime, int excludeId = -1);

    // 禁用拷贝
    ReservationRepository(const ReservationRepository&) = delete;
    ReservationRepository& operator=(const ReservationRepository&) = delete;

private:
    ReservationRepository() = default;
    Reservation mapRow(const class QSqlQuery& query);
};

#endif // RESERVATIONREPOSITORY_H
