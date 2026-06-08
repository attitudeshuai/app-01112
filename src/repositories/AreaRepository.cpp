#include "AreaRepository.h"
#include "DatabaseManager.h"
#include "Logger.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

AreaRepository& AreaRepository::instance() {
    static AreaRepository instance;
    return instance;
}

std::optional<Area> AreaRepository::findById(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("SELECT * FROM areas WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        return mapRow(query);
    }
    return std::nullopt;
}

QList<Area> AreaRepository::findAll() {
    QList<Area> areas;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    if (query.exec("SELECT * FROM areas ORDER BY id")) {
        while (query.next()) {
            areas.append(mapRow(query));
        }
    }
    return areas;
}

QList<Area> AreaRepository::findEnabled() {
    QList<Area> areas;
    QSqlQuery query = DatabaseManager::instance().createQuery();

    if (query.exec("SELECT * FROM areas WHERE status = 1 ORDER BY id")) {
        while (query.next()) {
            areas.append(mapRow(query));
        }
    }
    return areas;
}

bool AreaRepository::create(Area& area) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        INSERT INTO areas (name, description, capacity, status)
        VALUES (:name, :description, :capacity, :status)
    )");
    query.bindValue(":name", area.getName());
    query.bindValue(":description", area.getDescription());
    query.bindValue(":capacity", area.getCapacity());
    query.bindValue(":status", area.getStatus());

    if (query.exec()) {
        area.setId(query.lastInsertId().toInt());
        Logger::info("AreaRepository", QString("创建区域成功: %1").arg(area.getName()));
        return true;
    }
    Logger::error("AreaRepository", "创建区域失败: " + query.lastError().text());
    return false;
}

bool AreaRepository::update(const Area& area) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare(R"(
        UPDATE areas SET
            name = :name,
            description = :description,
            capacity = :capacity,
            status = :status
        WHERE id = :id
    )");
    query.bindValue(":id", area.getId());
    query.bindValue(":name", area.getName());
    query.bindValue(":description", area.getDescription());
    query.bindValue(":capacity", area.getCapacity());
    query.bindValue(":status", area.getStatus());

    if (query.exec()) {
        Logger::info("AreaRepository", QString("更新区域成功: %1").arg(area.getName()));
        return true;
    }
    Logger::error("AreaRepository", "更新区域失败: " + query.lastError().text());
    return false;
}

bool AreaRepository::remove(int id) {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    query.prepare("DELETE FROM areas WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec()) {
        Logger::info("AreaRepository", QString("删除区域成功: ID=%1").arg(id));
        return true;
    }
    Logger::error("AreaRepository", "删除区域失败: " + query.lastError().text());
    return false;
}

int AreaRepository::count() {
    QSqlQuery query = DatabaseManager::instance().createQuery();
    if (query.exec("SELECT COUNT(*) FROM areas") && query.next()) {
        return query.value(0).toInt();
    }
    return 0;
}

Area AreaRepository::mapRow(const QSqlQuery& query) {
    Area area;
    area.setId(query.value("id").toInt());
    area.setName(query.value("name").toString());
    area.setDescription(query.value("description").toString());
    area.setCapacity(query.value("capacity").toInt());
    area.setStatus(query.value("status").toInt());
    area.setCreatedAt(query.value("created_at").toDateTime());
    return area;
}
