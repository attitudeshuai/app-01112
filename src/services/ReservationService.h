#ifndef RESERVATIONSERVICE_H
#define RESERVATIONSERVICE_H

#include "Reservation.h"
#include "ReservationRepository.h"
#include <QString>
#include <QList>
#include <QDateTime>
#include <optional>

class ReservationService {
public:
    static ReservationService& instance();

    bool createReservation(Reservation& reservation, QString& errorMsg);
    bool cancelReservation(int id, QString& errorMsg);
    bool checkIn(int id, QString& errorMsg);
    bool checkOut(int id, QString& errorMsg);

    QList<Reservation> getAllReservations();
    QList<Reservation> getReservationsByUser(int userId);
    QList<Reservation> getActiveReservations(int userId);
    QList<Reservation> getTodayReservations();
    std::optional<Reservation> getReservationById(int id);

    ReservationStats getStatistics();

    // 禁用拷贝
    ReservationService(const ReservationService&) = delete;
    ReservationService& operator=(const ReservationService&) = delete;

private:
    ReservationService() = default;
};

#endif // RESERVATIONSERVICE_H
