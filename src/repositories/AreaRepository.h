#ifndef AREAREPOSITORY_H
#define AREAREPOSITORY_H

#include "Area.h"
#include <QList>
#include <optional>

class AreaRepository {
public:
    static AreaRepository& instance();

    std::optional<Area> findById(int id);
    QList<Area> findAll();
    QList<Area> findEnabled();
    bool create(Area& area);
    bool update(const Area& area);
    bool remove(int id);
    int count();

    // 禁用拷贝
    AreaRepository(const AreaRepository&) = delete;
    AreaRepository& operator=(const AreaRepository&) = delete;

private:
    AreaRepository() = default;
    Area mapRow(const class QSqlQuery& query);
};

#endif // AREAREPOSITORY_H
