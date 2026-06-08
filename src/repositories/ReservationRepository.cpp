#include "ReservationRepository.h"
#include "DatabaseManager.h"
#include "Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QVariant>
#include <QDate>

ReservationRepository& ReservationRepository::instance() {
    static ReservationRepository instance;
    return instance;
}

std::optional<Reservation> ReservationRepository::findById(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE r.id = :id
    )");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return mapRow(query);
    }
    return std::nullopt;
}

QList<Reservation> ReservationRepository::findAll() {
    QList<Reservation> reservations;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    if (query.exec(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        ORDER BY r.created_at DESC
    )")) {
        while (query.next()) {
            reservations.append(mapRow(query));
        }
    }
    return reservations;
}

QList<Reservation> ReservationRepository::findByUserId(int userId) {
    QList<Reservation> reservations;
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE r.user_id = :user_id
        ORDER BY r.created_at DESC
    )");
    query.bindValue(":user_id", userId);

    if (query.exec()) {
        while (query.next()) {
            reservations.append(mapRow(query));
        }
    }
    return reservations;
}

QList<Reservation> ReservationRepository::findBySeatId(int seatId) {
    QList<Reservation> reservations;
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE r.seat_id = :seat_id
        ORDER BY r.start_time DESC
    )");
    query.bindValue(":seat_id", seatId);

    if (query.exec()) {
        while (query.next()) {
            reservations.append(mapRow(query));
        }
    }
    return reservations;
}

QList<Reservation> ReservationRepository::findToday() {
    QList<Reservation> reservations;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    QString today = QDate::currentDate().toString("yyyy-MM-dd");
    query.prepare(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE date(r.start_time) = :today
        ORDER BY r.start_time
    )");
    query.bindValue(":today", today);

    if (query.exec()) {
        while (query.next()) {
            reservations.append(mapRow(query));
        }
    }
    return reservations;
}

QList<Reservation> ReservationRepository::findPending() {
    QList<Reservation> reservations;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    if (query.exec(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE r.status = 0
        ORDER BY r.start_time
    )")) {
        while (query.next()) {
            reservations.append(mapRow(query));
        }
    }
    return reservations;
}

QList<Reservation> ReservationRepository::findActive(int userId) {
    QList<Reservation> reservations;
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        SELECT r.*, u.real_name as user_name, s.seat_number, a.name as area_name
        FROM reservations r
        LEFT JOIN users u ON r.user_id = u.id
        LEFT JOIN seats s ON r.seat_id = s.id
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE r.user_id = :user_id AND r.status IN (0, 1)
        ORDER BY r.start_time
    )");
    query.bindValue(":user_id", userId);

    if (query.exec()) {
        while (query.next()) {
            reservations.append(mapRow(query));
        }
    }
    return reservations;
}

bool ReservationRepository::create(Reservation& reservation) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        INSERT INTO reservations (user_id, seat_id, start_time, end_time, status)
        VALUES (:user_id, :seat_id, :start_time, :end_time, :status)
    )");
    query.bindValue(":user_id", reservation.getUserId());
    query.bindValue(":seat_id", reservation.getSeatId());
    query.bindValue(":start_time", reservation.getStartTime().toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":end_time", reservation.getEndTime().toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":status", static_cast<int>(reservation.getStatus()));

    if (query.exec()) {
        reservation.setId(query.lastInsertId().toInt());
        Logger::info("ReservationRepository", QString("创建预约成功: ID=%1").arg(reservation.getId()));
        return true;
    }
    Logger::error("ReservationRepository", "创建预约失败: " + query.lastError().text());
    return false;
}

bool ReservationRepository::update(const Reservation& reservation) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        UPDATE reservations SET
            user_id = :user_id,
            seat_id = :seat_id,
            start_time = :start_time,
            end_time = :end_time,
            status = :status,
            check_in_time = :check_in_time
        WHERE id = :id
    )");
    query.bindValue(":id", reservation.getId());
    query.bindValue(":user_id", reservation.getUserId());
    query.bindValue(":seat_id", reservation.getSeatId());
    query.bindValue(":start_time", reservation.getStartTime().toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":end_time", reservation.getEndTime().toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":status", static_cast<int>(reservation.getStatus()));
    query.bindValue(":check_in_time", reservation.getCheckInTime().isValid() 
        ? reservation.getCheckInTime().toString("yyyy-MM-dd HH:mm:ss") : QVariant());

    if (query.exec()) {
        Logger::info("ReservationRepository", QString("更新预约成功: ID=%1").arg(reservation.getId()));
        return true;
    }
    Logger::error("ReservationRepository", "更新预约失败: " + query.lastError().text());
    return false;
}

bool ReservationRepository::updateStatus(int id, ReservationStatus status) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("UPDATE reservations SET status = :status WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":status", static_cast<int>(status));

    if (query.exec()) {
        Logger::info("ReservationRepository", QString("更新预约状态: ID=%1, Status=%2").arg(id).arg(static_cast<int>(status)));
        return true;
    }
    Logger::error("ReservationRepository", "更新预约状态失败: " + query.lastError().text());
    return false;
}

bool ReservationRepository::checkIn(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        UPDATE reservations SET 
            status = 1, 
            check_in_time = :check_in_time 
        WHERE id = :id
    )");
    query.bindValue(":id", id);
    query.bindValue(":check_in_time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));

    if (query.exec()) {
        Logger::info("ReservationRepository", QString("签到成功: ID=%1").arg(id));
        return true;
    }
    Logger::error("ReservationRepository", "签到失败: " + query.lastError().text());
    return false;
}

bool ReservationRepository::remove(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("DELETE FROM reservations WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec()) {
        Logger::info("ReservationRepository", QString("删除预约成功: ID=%1").arg(id));
        return true;
    }
    Logger::error("ReservationRepository", "删除预约失败: " + query.lastError().text());
    return false;
}

ReservationStats ReservationRepository::getStatistics() {
    ReservationStats stats;
    QSqlQuery query = DatabaseManager::instance().createQuery();
    QString today = QDate::currentDate().toString("yyyy-MM-dd");

    // 今日总预约数
    query.prepare("SELECT COUNT(*) FROM reservations WHERE date(start_time) = :today");
    query.bindValue(":today", today);
    if (query.exec() && query.next()) {
        stats.totalToday = query.value(0).toInt();
    }

    // 各状态统计
    query.prepare("SELECT status, COUNT(*) FROM reservations WHERE date(start_time) = :today GROUP BY status");
    query.bindValue(":today", today);
    if (query.exec()) {
        while (query.next()) {
            int status = query.value(0).toInt();
            int count = query.value(1).toInt();
            switch (status) {
                case 0: stats.pendingCount = count; break;
                case 1: stats.inUseCount = count; break;
                case 2: stats.completedCount = count; break;
                case 3: stats.cancelledCount = count; break;
            }
        }
    }

    return stats;
}

bool ReservationRepository::hasConflict(int seatId, const QDateTime& startTime, 
                                        const QDateTime& endTime, int excludeId) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    QString sql = R"(
        SELECT COUNT(*) FROM reservations 
        WHERE seat_id = :seat_id 
        AND status IN (0, 1)
        AND ((start_time < :end_time AND end_time > :start_time))
    )";
    if (excludeId > 0) {
        sql += " AND id != :exclude_id";
    }

    query.prepare(sql);
    query.bindValue(":seat_id", seatId);
    query.bindValue(":start_time", startTime.toString("yyyy-MM-dd HH:mm:ss"));
    query.bindValue(":end_time", endTime.toString("yyyy-MM-dd HH:mm:ss"));
    if (excludeId > 0) {
        query.bindValue(":exclude_id", excludeId);
    }

    if (query.exec() && query.next()) {
        return query.value(0).toInt() > 0;
    }
    return false;
}

Reservation ReservationRepository::mapRow(const QSqlQuery& query) {
    Reservation reservation;
    reservation.setId(query.value("id").toInt());
    reservation.setUserId(query.value("user_id").toInt());
    reservation.setSeatId(query.value("seat_id").toInt());
    reservation.setStartTime(query.value("start_time").toDateTime());
    reservation.setEndTime(query.value("end_time").toDateTime());
    reservation.setStatus(static_cast<ReservationStatus>(query.value("status").toInt()));
    reservation.setCheckInTime(query.value("check_in_time").toDateTime());
    reservation.setCreatedAt(query.value("created_at").toDateTime());

    // 关联字段
    QSqlRecord record = query.record();
    if (record.indexOf("user_name") >= 0) {
        reservation.setUserName(query.value("user_name").toString());
    }
    if (record.indexOf("seat_number") >= 0) {
        reservation.setSeatNumber(query.value("seat_number").toString());
    }
    if (record.indexOf("area_name") >= 0) {
        reservation.setAreaName(query.value("area_name").toString());
    }
    return reservation;
}
