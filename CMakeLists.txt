cmake_minimum_required(VERSION 3.16)
project(SeatManagementSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# macOS: 确保使用正确的SDK和标准库
if(APPLE)
    # 设置macOS部署目标
    set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS version")
    
    # 获取SDK路径
    execute_process(
        COMMAND xcrun --sdk macosx --show-sdk-path
        OUTPUT_VARIABLE MACOS_SDK_PATH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    if(MACOS_SDK_PATH)
        set(CMAKE_OSX_SYSROOT ${MACOS_SDK_PATH})
        # 添加C++标准库头文件路径
        include_directories(SYSTEM "${MACOS_SDK_PATH}/usr/include/c++/v1")
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -isysroot ${MACOS_SDK_PATH} -stdlib=libc++ -I${MACOS_SDK_PATH}/usr/include/c++/v1")
    endif()
endif()

# 查找Qt6包
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Sql Charts)

# 源文件
set(SOURCES
    src/main.cpp
    src/database/DatabaseManager.cpp
    src/models/User.cpp
    src/models/Area.cpp
    src/models/Seat.cpp
    src/models/Reservation.cpp
    src/repositories/UserRepository.cpp
    src/repositories/AreaRepository.cpp
    src/repositories/SeatRepository.cpp
    src/repositories/ReservationRepository.cpp
    src/services/AuthService.cpp
    src/services/SeatService.cpp
    src/services/ReservationService.cpp
    src/views/MainWindow.cpp
    src/views/LoginDialog.cpp
    src/views/DashboardWidget.cpp
    src/views/SeatManagementWidget.cpp
    src/views/AreaManagementWidget.cpp
    src/views/ReservationWidget.cpp
    src/views/UserManagementWidget.cpp
    src/utils/Logger.cpp
    src/utils/StyleHelper.cpp
    src/utils/PasswordHelper.cpp
)

# 头文件
set(HEADERS
    src/database/DatabaseManager.h
    src/models/User.h
    src/models/Area.h
    src/models/Seat.h
    src/models/Reservation.h
    src/repositories/UserRepository.h
    src/repositories/AreaRepository.h
    src/repositories/SeatRepository.h
    src/repositories/ReservationRepository.h
    src/services/AuthService.h
    src/services/SeatService.h
    src/services/ReservationService.h
    src/views/MainWindow.h
    src/views/LoginDialog.h
    src/views/DashboardWidget.h
    src/views/SeatManagementWidget.h
    src/views/AreaManagementWidget.h
    src/views/ReservationWidget.h
    src/views/UserManagementWidget.h
    src/utils/Logger.h
    src/utils/StyleHelper.h
    src/utils/PasswordHelper.h
)

# 资源文件
set(RESOURCES
    resources/resources.qrc
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS} ${RESOURCES})

# 链接Qt库
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Charts
)

# 包含目录
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/database
    ${CMAKE_SOURCE_DIR}/src/models
    ${CMAKE_SOURCE_DIR}/src/repositories
    ${CMAKE_SOURCE_DIR}/src/services
    ${CMAKE_SOURCE_DIR}/src/views
    ${CMAKE_SOURCE_DIR}/src/utils
)

# 复制schema.sql到构建目录
configure_file(${CMAKE_SOURCE_DIR}/schema.sql ${CMAKE_BINARY_DIR}/schema.sql COPYONLY)

# 安装规则
install(TARGETS ${PROJECT_NAME} DESTINATION bin)
install(FILES schema.sql DESTINATION bin)
