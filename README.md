# 座位管理系统

一个基于 C++ Qt6 开发的现代化座位管理桌面应用程序，具有美观的界面和完整的功能。

---

## How to Run

### 一键启动（推荐）

#### macOS / Linux

```bash
# 1. 安装依赖 (macOS)
brew install qt@6 cmake

# 2. 一键编译并运行
./run.sh

# 其他选项
./run.sh --rebuild    # 强制重新编译
./run.sh --clean      # 清理构建目录
./run.sh --help       # 查看帮助
```

脚本会自动：
- ✅ 检测并配置 macOS SDK 路径
- ✅ 查找 Qt6 安装位置
- ✅ 处理 C++ 标准库路径问题
- ✅ 多核并行编译

#### Windows

```cmd
:: 1. 安装前置依赖
::    - Visual Studio 2019+ (含 C++ 桌面开发工具)
::    - CMake 3.16+
::    - Qt 6.4+

:: 2. 设置 Qt 路径（如果脚本未自动检测到）
set CMAKE_PREFIX_PATH=C:\Qt\6.6.0\msvc2019_64

:: 3. 一键编译并运行
run.bat

:: 其他选项
run.bat --rebuild    :: 强制重新编译
run.bat --clean      :: 清理构建目录
run.bat --help       :: 查看帮助
```

> **提示**: 建议从 "Developer Command Prompt for VS" 或 "Developer PowerShell for VS" 运行脚本，以确保编译环境正确配置。

### 环境要求

- **操作系统**: macOS (ARM/Intel) / Linux / Windows
- **编译器**: Clang 10+ / GCC 9+ / MSVC 2019+
- **CMake**: 3.16+
- **Qt**: 6.4+

#### macOS 安装依赖

```bash
# 使用 Homebrew 安装 Qt6
brew install qt@6 cmake

# 配置 Qt 环境变量
export PATH="/opt/homebrew/opt/qt@6/bin:$PATH"
export CMAKE_PREFIX_PATH="/opt/homebrew/opt/qt@6"
```

#### Linux (Ubuntu/Debian) 安装依赖

```bash
sudo apt update
sudo apt install -y \
    build-essential cmake ninja-build \
    qt6-base-dev qt6-charts-dev \
    libqt6sql6-sqlite \
    libgl1-mesa-dev
```

#### Windows 安装依赖

1. **安装 Visual Studio 2019+**
   - 下载地址: https://visualstudio.microsoft.com/
   - 安装时选择 "使用 C++ 的桌面开发" 工作负载

2. **安装 CMake**
   - 下载地址: https://cmake.org/download/
   - 安装时勾选 "Add CMake to the system PATH"

3. **安装 Qt 6**
   - 下载地址: https://www.qt.io/download-qt-installer
   - 选择安装 Qt 6.x 的 MSVC 版本 (msvc2019_64 或 msvc2022_64)
   - 安装完成后设置环境变量:
     ```cmd
     set CMAKE_PREFIX_PATH=C:\Qt\6.6.0\msvc2019_64
     ```

#### 编译和运行

**macOS / Linux:**

```bash
# 1. 进入项目目录
cd seat-management-system

# 2. 创建构建目录
mkdir build && cd build

# 3. 配置项目
cmake ..

# 4. 编译
cmake --build . --config Release

# 5. 运行
./SeatManagementSystem
```

**Windows:**

```cmd
:: 1. 打开 Developer Command Prompt for VS
:: 2. 进入项目目录
cd seat-management-system

:: 3. 创建构建目录
mkdir build && cd build

:: 4. 配置项目
cmake -DCMAKE_PREFIX_PATH=C:\Qt\6.6.0\msvc2019_64 ..

:: 5. 编译
cmake --build . --config Release

:: 6. 运行
Release\SeatManagementSystem.exe
```

### 方式二：Docker 运行

> **注意**: 由于是 GUI 应用，Docker 运行需要 X11 显示服务器支持。

#### macOS (支持 Apple Silicon M1/M2/M3 和 Intel)

```bash
# 1. 安装 XQuartz (X11 服务器)
brew install --cask xquartz

# 2. 启动 XQuartz，在"偏好设置 -> 安全性"中勾选"允许从网络客户端连接"

# 3. 重启 XQuartz 或注销重新登录

# 4. 允许本地连接
xhost +localhost

# 5. 设置 DISPLAY 环境变量
export DISPLAY=host.docker.internal:0

# 6. 构建并运行
docker-compose up --build
```

#### Linux

```bash
# 1. 允许 Docker 访问 X11
xhost +local:docker

# 2. 构建并运行
docker-compose up --build
```

#### 验证多架构支持

本项目的 Docker 镜像支持以下平台：
- `linux/amd64` (Intel/AMD x86_64)
- `linux/arm64` (Apple Silicon, AWS Graviton 等)

```bash
# 验证 ARM64 镜像
docker pull --platform linux/arm64 ubuntu:22.04

# 构建特定平台的镜像
docker build --platform linux/arm64 -t seat-management:arm64 .
docker build --platform linux/amd64 -t seat-management:amd64 .

# 使用 buildx 构建多架构镜像
docker buildx create --use
docker buildx build --platform linux/amd64,linux/arm64 -t seat-management:latest .
```

---

## 服务信息

| 服务 | 类型 | 说明 |
|------|------|------|
| 座位管理系统 | 桌面应用 | Qt6 GUI 桌面应用程序 |
| SQLite 数据库 | 本地文件 | 数据存储在 `seat_management.db` |

---

## 测试账号

| 角色 | 用户名 | 密码 | 权限 |
|------|--------|------|------|
| 管理员 | `admin` | `admin123` | 全部功能 |
| 普通用户 | `user` | `user123` | 仪表盘、预约管理 |

---

## 功能特性

### 核心功能

1. **仪表盘**
   - 实时统计座位使用情况
   - 今日预约数据概览
   - 最近预约记录列表

2. **座位管理** (管理员)
   - 座位的增删改查
   - 按区域筛选和搜索
   - 座位状态管理（空闲/占用/预约中/维护）

3. **区域管理** (管理员)
   - 区域的增删改查
   - 区域容量配置
   - 区域启用/禁用

4. **预约管理**
   - 新建座位预约
   - 签到/签退功能
   - 取消预约
   - 预约状态筛选

5. **用户管理** (管理员)
   - 用户的增删改查
   - 角色权限分配
   - 用户状态管理

### UI/UX 特性

- 现代化深色侧边栏导航
- 卡片式统计面板
- 统一的颜色系统和圆角设计
- 响应式布局适配不同屏幕
- 交互式表格和表单
- 状态颜色标识

---

## 技术架构

```
src/
├── main.cpp                    # 程序入口
├── database/                   # 数据库层
│   └── DatabaseManager.h/cpp   # 数据库连接管理
├── models/                     # 数据模型
│   ├── User.h/cpp
│   ├── Area.h/cpp
│   ├── Seat.h/cpp
│   └── Reservation.h/cpp
├── repositories/               # 数据访问层
│   ├── UserRepository.h/cpp
│   ├── AreaRepository.h/cpp
│   ├── SeatRepository.h/cpp
│   └── ReservationRepository.h/cpp
├── services/                   # 业务逻辑层
│   ├── AuthService.h/cpp
│   ├── SeatService.h/cpp
│   └── ReservationService.h/cpp
├── views/                      # 视图层
│   ├── MainWindow.h/cpp
│   ├── LoginDialog.h/cpp
│   ├── DashboardWidget.h/cpp
│   ├── SeatManagementWidget.h/cpp
│   ├── AreaManagementWidget.h/cpp
│   ├── ReservationWidget.h/cpp
│   └── UserManagementWidget.h/cpp
└── utils/                      # 工具类
    ├── Logger.h/cpp
    └── StyleHelper.h/cpp
```

### 技术栈

- **语言**: C++17
- **GUI框架**: Qt 6
- **数据库**: SQLite
- **构建系统**: CMake
- **容器化**: Docker (支持 ARM64/AMD64)

---

## 数据库设计

### ER 图

```
┌─────────┐       ┌─────────┐       ┌──────────────┐
│  users  │       │  areas  │       │ reservations │
├─────────┤       ├─────────┤       ├──────────────┤
│ id (PK) │       │ id (PK) │       │ id (PK)      │
│ username│       │ name    │       │ user_id (FK) │
│ password│       │ desc    │       │ seat_id (FK) │
│ real_name       │ capacity│       │ start_time   │
│ role    │       │ status  │       │ end_time     │
│ phone   │       └────┬────┘       │ status       │
│ status  │            │            │ check_in_time│
└─────────┘            │            └──────────────┘
                       │                    │
                  ┌────┴────┐               │
                  │  seats  │───────────────┘
                  ├─────────┤
                  │ id (PK) │
                  │area_id(FK)
                  │seat_number
                  │ status  │
                  │ desc    │
                  └─────────┘
```

---

## 项目结构

```
seat-management-system/
├── CMakeLists.txt          # CMake 构建配置
├── Dockerfile              # Docker 镜像构建文件 (支持 ARM64/AMD64)
├── docker-compose.yml      # Docker Compose 配置
├── .gitignore              # Git 忽略文件
├── .dockerignore           # Docker 构建忽略文件
├── README.md               # 项目说明文档
├── schema.sql              # 数据库初始化脚本
├── src/                    # 源代码目录
├── resources/              # 资源文件 (QSS 样式等)
└── docs/                   # 文档目录
```

---

## 开发指南

### 代码规范

- 使用 C++17 标准
- 类名使用 PascalCase
- 函数和变量使用 camelCase
- 成员变量使用 `m_` 前缀
- 常量使用 UPPER_SNAKE_CASE

### 提交规范

```
feat: 新功能
fix: 修复bug
docs: 文档更新
style: 代码格式调整
refactor: 代码重构
test: 测试相关
chore: 构建/工具相关
```

---

## 许可证

MIT License

---

## 贡献

欢迎提交 Issue 和 Pull Request！
