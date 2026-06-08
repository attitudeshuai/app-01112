#include "Area.h"

Area::Area(int id, const QString& name, const QString& description,
           int capacity, int status, const QDateTime& createdAt)
    : m_id(id), m_name(name), m_description(description),
      m_capacity(capacity), m_status(status), m_createdAt(createdAt) {}

QString Area::statusToString(int status) {
    switch (status) {
        case 1: return "启用";
        case 0: return "禁用";
        default: return "未知";
    }
}
