# 座位管理系统 - 设计文档

## 1. 系统架构

```mermaid
flowchart TD
    subgraph Presentation["表现层 (Views)"]
        MW[MainWindow]
        LD[LoginDialog]
        DW[DashboardWidget]
        SMW[SeatManagementWidget]
        AMW[AreaManagementWidget]
        RW[ReservationWidget]
        UMW[UserManagementWidget]
    end

    subgraph Business["业务层 (Services)"]
        AS[AuthService]
        SS[SeatService]
        RS[ReservationService]
    end

    subgraph Data["数据层 (Repositories)"]
        UR[UserRepository]
        SR[SeatRepository]
        AR[AreaRepository]
        RR[ReservationRepository]
    end

    subgraph Database["数据库层"]
        DM[DatabaseManager]
        SQLite[(SQLite)]
    end

    MW --> LD
    MW --> DW
    MW --> SMW
    MW --> AMW
    MW --> RW
    MW --> UMW

    LD --> AS
    DW --> SS
    DW --> RS
    SMW --> SS
    AMW --> SS
    RW --> RS
    UMW --> AS

    AS --> UR
    SS --> SR
    SS --> AR
    RS --> RR
    RS --> SR

    UR --> DM
    SR --> DM
    AR --> DM
    RR --> DM
    DM --> SQLite
```

## 2. ER 图

```mermaid
erDiagram
    USER {
        int id PK
        string username UK
        string password
        string real_name
        int role "0:普通用户 1:管理员"
        string phone
        datetime created_at
        int status "0:禁用 1:启用"
    }

    AREA {
        int id PK
        string name
        string description
        int capacity
        datetime created_at
        int status "0:禁用 1:启用"
    }

    SEAT {
        int id PK
        int area_id FK
        string seat_number
        int status "0:空闲 1:占用 2:预约中 3:维护"
        string description
        datetime created_at
    }

    RESERVATION {
        int id PK
        int user_id FK
        int seat_id FK
        datetime start_time
        datetime end_time
        int status "0:待签到 1:使用中 2:已完成 3:已取消 4:超时"
        datetime created_at
        datetime check_in_time
    }

    USER ||--o{ RESERVATION : "预约"
    SEAT ||--o{ RESERVATION : "被预约"
    AREA ||--o{ SEAT : "包含"
```

## 3. 接口清单

### AuthService (认证服务)
| 方法 | 说明 |
|------|------|
| `login(username, password)` | 用户登录 |
| `logout()` | 用户登出 |
| `getCurrentUser()` | 获取当前登录用户 |
| `createUser(user)` | 创建用户 |
| `updateUser(user)` | 更新用户 |
| `deleteUser(id)` | 删除用户 |
| `getAllUsers()` | 获取所有用户 |

### SeatService (座位服务)
| 方法 | 说明 |
|------|------|
| `createArea(area)` | 创建区域 |
| `updateArea(area)` | 更新区域 |
| `deleteArea(id)` | 删除区域 |
| `getAllAreas()` | 获取所有区域 |
| `createSeat(seat)` | 创建座位 |
| `updateSeat(seat)` | 更新座位 |
| `deleteSeat(id)` | 删除座位 |
| `getSeatsByArea(areaId)` | 按区域获取座位 |
| `updateSeatStatus(id, status)` | 更新座位状态 |
| `getAvailableSeats(areaId)` | 获取可用座位 |

### ReservationService (预约服务)
| 方法 | 说明 |
|------|------|
| `createReservation(reservation)` | 创建预约 |
| `cancelReservation(id)` | 取消预约 |
| `checkIn(id)` | 签到 |
| `checkOut(id)` | 签退 |
| `getReservationsByUser(userId)` | 按用户获取预约 |
| `getTodayReservations()` | 获取今日预约 |
| `getStatistics()` | 获取统计数据 |

## 4. UI/UX 规范

### 4.1 色彩系统
| 用途 | 色值 | 说明 |
|------|------|------|
| 主色调 | `#2563EB` | 蓝色，用于主要按钮、链接 |
| 成功色 | `#10B981` | 绿色，用于成功状态 |
| 警告色 | `#F59E0B` | 橙色，用于警告状态 |
| 危险色 | `#EF4444` | 红色，用于错误、删除 |
| 背景色 | `#F3F4F6` | 浅灰，页面背景 |
| 卡片背景 | `#FFFFFF` | 白色，卡片背景 |
| 文字主色 | `#1F2937` | 深灰，主要文字 |
| 文字次色 | `#6B7280` | 中灰，次要文字 |

### 4.2 字体规范
- 主字体：Microsoft YaHei, SimHei, sans-serif
- 标题字号：24px / 20px / 16px
- 正文字号：14px
- 辅助字号：12px

### 4.3 间距规范
- 基础单位：8px
- 常用间距：8px / 16px / 24px / 32px
- 卡片内边距：24px
- 按钮内边距：12px 24px

### 4.4 圆角规范
- 小圆角：4px (按钮、输入框)
- 中圆角：8px (卡片)
- 大圆角：12px (弹窗)

### 4.5 阴影规范
- 卡片阴影：`0 2px 8px rgba(0,0,0,0.08)`
- 悬浮阴影：`0 4px 16px rgba(0,0,0,0.12)`

## 5. 功能模块

### 5.1 登录模块
- 用户名密码登录
- 记住登录状态
- 登录失败提示

### 5.2 仪表盘
- 今日预约统计
- 座位使用率图表
- 各区域占用情况
- 最近预约记录

### 5.3 座位管理
- 座位列表（按区域筛选）
- 座位状态可视化
- 座位增删改查
- 批量导入座位

### 5.4 区域管理
- 区域列表
- 区域增删改查
- 区域容量统计

### 5.5 预约管理
- 选择区域和座位
- 选择时间段
- 预约确认
- 签到/签退
- 预约历史

### 5.6 用户管理（管理员）
- 用户列表
- 用户增删改查
- 角色分配
- 用户状态管理
