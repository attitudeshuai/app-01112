-- 座位管理系统数据库初始化脚本
-- SQLite 语法

-- 用户表
CREATE TABLE IF NOT EXISTS users (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(255) NOT NULL,
    real_name VARCHAR(50),
    role INTEGER DEFAULT 0,  -- 0:普通用户 1:管理员
    phone VARCHAR(20),
    status INTEGER DEFAULT 1, -- 0:禁用 1:启用
    created_at DATETIME DEFAULT (datetime('now','localtime'))
);

-- 区域表
CREATE TABLE IF NOT EXISTS areas (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name VARCHAR(100) NOT NULL,
    description TEXT,
    capacity INTEGER DEFAULT 0,
    status INTEGER DEFAULT 1, -- 0:禁用 1:启用
    created_at DATETIME DEFAULT (datetime('now','localtime'))
);

-- 座位表
CREATE TABLE IF NOT EXISTS seats (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    area_id INTEGER NOT NULL,
    seat_number VARCHAR(20) NOT NULL,
    status INTEGER DEFAULT 0, -- 0:空闲 1:占用 2:预约中 3:维护
    description TEXT,
    created_at DATETIME DEFAULT (datetime('now','localtime')),
    FOREIGN KEY (area_id) REFERENCES areas(id) ON DELETE CASCADE
);

-- 预约表
CREATE TABLE IF NOT EXISTS reservations (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    seat_id INTEGER NOT NULL,
    start_time DATETIME NOT NULL,
    end_time DATETIME NOT NULL,
    status INTEGER DEFAULT 0, -- 0:待签到 1:使用中 2:已完成 3:已取消 4:超时
    check_in_time DATETIME,
    created_at DATETIME DEFAULT (datetime('now','localtime')),
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    FOREIGN KEY (seat_id) REFERENCES seats(id) ON DELETE CASCADE
);

-- 操作日志表
CREATE TABLE IF NOT EXISTS operation_logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER,
    username VARCHAR(50),
    action VARCHAR(50) NOT NULL,
    target_type VARCHAR(50),
    target_id INTEGER,
    detail TEXT,
    created_at DATETIME DEFAULT (datetime('now','localtime'))
);

-- 创建索引
CREATE INDEX IF NOT EXISTS idx_seats_area ON seats(area_id);
CREATE INDEX IF NOT EXISTS idx_reservations_user ON reservations(user_id);
CREATE INDEX IF NOT EXISTS idx_reservations_seat ON reservations(seat_id);
CREATE INDEX IF NOT EXISTS idx_reservations_status ON reservations(status);
CREATE INDEX IF NOT EXISTS idx_logs_user ON operation_logs(user_id);

-- 插入默认管理员账号 (密码: admin123)
INSERT OR IGNORE INTO users (id, username, password, real_name, role, status)
VALUES (1, 'admin', 'admin123', '系统管理员', 1, 1);

-- 插入测试普通用户 (密码: user123)
INSERT OR IGNORE INTO users (id, username, password, real_name, role, phone, status)
VALUES (2, 'user', 'user123', '测试用户', 0, '13800138000', 1);

-- 插入默认区域
INSERT OR IGNORE INTO areas (id, name, description, capacity, status)
VALUES 
    (1, 'A区-静音阅读区', '安静的阅读学习区域，禁止交谠', 20, 1),
    (2, 'B区-电脑学习区', '配备电源插座，适合电脑办公', 15, 1),
    (3, 'C区-讨论交流区', '允许小声讨论，适合小组学习', 12, 1);

-- 插入默认座位
INSERT OR IGNORE INTO seats (id, area_id, seat_number, status, description)
VALUES 
    -- A区座位
    (1, 1, 'A-01', 0, '靠窗位置'),
    (2, 1, 'A-02', 0, '靠窗位置'),
    (3, 1, 'A-03', 0, NULL),
    (4, 1, 'A-04', 0, NULL),
    (5, 1, 'A-05', 3, '设备维护中'),
    -- B区座位
    (6, 2, 'B-01', 0, '带电源插座'),
    (7, 2, 'B-02', 0, '带电源插座'),
    (8, 2, 'B-03', 0, '带电源插座'),
    (9, 2, 'B-04', 0, NULL),
    -- C区座位
    (10, 3, 'C-01', 0, '4人桌'),
    (11, 3, 'C-02', 0, '4人桌'),
    (12, 3, 'C-03', 0, '2人桌');
