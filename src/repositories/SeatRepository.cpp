#include "SeatRepository.h"
#include "DatabaseManager.h"
#include "Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QVariant>

SeatRepository& SeatRepository::instance() {
    static SeatRepository instance;
    return instance;
}

std::optional<Seat> SeatRepository::findById(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        SELECT s.*, a.name as area_name
        FROM seats s
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE s.id = :id
    )");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return mapRow(query);
    }
    return std::nullopt;
}

QList<Seat> SeatRepository::findAll() {
    QList<Seat> seats;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    if (query.exec(R"(
        SELECT s.*, a.name as area_name
        FROM seats s
        LEFT JOIN areas a ON s.area_id = a.id
        ORDER BY s.area_id, s.seat_number
    )")) {
        while (query.next()) {
            seats.append(mapRow(query));
        }
    }
    return seats;
}

QList<Seat> SeatRepository::findByAreaId(int areaId) {
    QList<Seat> seats;
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        SELECT s.*, a.name as area_name
        FROM seats s
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE s.area_id = :area_id
        ORDER BY s.seat_number
    )");
    query.bindValue(":area_id", areaId);

    if (query.exec()) {
        while (query.next()) {
            seats.append(mapRow(query));
        }
    }
    return seats;
}

QList<Seat> SeatRepository::findAvailable(int areaId) {
    QList<Seat> seats;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    QString sql = R"(
        SELECT s.*, a.name as area_name
        FROM seats s
        LEFT JOIN areas a ON s.area_id = a.id
        WHERE s.status = 0
    )";

    if (areaId > 0) {
        sql += " AND s.area_id = :area_id";
    }
    sql += " ORDER BY s.area_id, s.seat_number";

    query.prepare(sql);
    if (areaId > 0) {
        query.bindValue(":area_id", areaId);
    }

    if (query.exec()) {
        while (query.next()) {
            seats.append(mapRow(query));
        }
    }
    return seats;
}

bool SeatRepository::create(Seat& seat) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        INSERT INTO seats (area_id, seat_number, status, description)
        VALUES (:area_id, :seat_number, :status, :description)
    )");
    query.bindValue(":area_id", seat.getAreaId());
    query.bindValue(":seat_number", seat.getSeatNumber());
    query.bindValue(":status", static_cast<int>(seat.getStatus()));
    query.bindValue(":description", seat.getDescription());

    if (query.exec()) {
        seat.setId(query.lastInsertId().toInt());
        Logger::info("SeatRepository", QString("创建座位成功: %1").arg(seat.getSeatNumber()));
        return true;
    }
    Logger::error("SeatRepository", "创建座位失败: " + query.lastError().text());
    return false;
}

bool SeatRepository::update(const Seat& seat) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        UPDATE seats SET
            area_id = :area_id,
            seat_number = :seat_number,
            status = :status,
            description = :description
        WHERE id = :id
    )");
    query.bindValue(":id", seat.getId());
    query.bindValue(":area_id", seat.getAreaId());
    query.bindValue(":seat_number", seat.getSeatNumber());
    query.bindValue(":status", static_cast<int>(seat.getStatus()));
    query.bindValue(":description", seat.getDescription());

    if (query.exec()) {
        Logger::info("SeatRepository", QString("更新座位成功: %1").arg(seat.getSeatNumber()));
        return true;
    }
    Logger::error("SeatRepository", "更新座位失败: " + query.lastError().text());
    return false;
}

bool SeatRepository::updateStatus(int id, SeatStatus status) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("UPDATE seats SET status = :status WHERE id = :id");
    query.bindValue(":id", id);
    query.bindValue(":status", static_cast<int>(status));

    if (query.exec()) {
        Logger::info("SeatRepository", QString("更新座位状态: ID=%1, Status=%2").arg(id).arg(static_cast<int>(status)));
        return true;
    }
    Logger::error("SeatRepository", "更新座位状态失败: " + query.lastError().text());
    return false;
}

bool SeatRepository::remove(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("DELETE FROM seats WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec()) {
        Logger::info("SeatRepository", QString("删除座位成功: ID=%1").arg(id));
        return true;
    }
    Logger::error("SeatRepository", "删除座位失败: " + query.lastError().text());
    return false;
}

int SeatRepository::count() {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    if (query.exec("SELECT COUNT(*) FROM seats") && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int SeatRepository::countByArea(int areaId) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("SELECT COUNT(*) FROM seats WHERE area_id = :area_id");
    query.bindValue(":area_id", areaId);
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

int SeatRepository::countByStatus(SeatStatus status) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("SELECT COUNT(*) FROM seats WHERE status = :status");
    query.bindValue(":status", static_cast<int>(status));
    if (query.exec() && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

Seat SeatRepository::mapRow(const QSqlQuery& query) {
    Seat seat;
    seat.setId(query.value("id").toInt());
    seat.setAreaId(query.value("area_id").toInt());
    seat.setSeatNumber(query.value("seat_number").toString());
    seat.setStatus(static_cast<SeatStatus>(query.value("status").toInt()));
    seat.setDescription(query.value("description").toString());
    seat.setCreatedAt(query.value("created_at").toDateTime());
    
    // 关联字段
    int areaNameIdx = query.record().indexOf("area_name");
    if (areaNameIdx >= 0) {
        seat.setAreaName(query.value(areaNameIdx).toString());
    }
    return seat;
}
