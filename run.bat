@echo off
chcp 65001 >nul 2>&1
setlocal enabledelayedexpansion

:: 座位管理系统 - Windows 一键启动脚本
:: 用法: run.bat [选项]
:: 选项:
::   --rebuild  强制重新编译
::   --clean    清理构建目录
::   --help     显示帮助

:: 颜色代码
set "GREEN=[32m"
set "YELLOW=[33m"
set "RED=[31m"
set "BLUE=[34m"
set "NC=[0m"

:: 项目路径
set "PROJECT_DIR=%~dp0"
set "BUILD_DIR=%PROJECT_DIR%build"
set "EXECUTABLE=%BUILD_DIR%\Release\SeatManagementSystem.exe"
set "EXECUTABLE_DEBUG=%BUILD_DIR%\Debug\SeatManagementSystem.exe"

:: 默认参数
set "REBUILD=false"
set "CLEAN_ONLY=false"
set "SHOW_HELP=false"

:: 解析参数
:parse_args
if "%~1"=="" goto :after_parse
if /i "%~1"=="--rebuild" set "REBUILD=true"
if /i "%~1"=="--clean" set "CLEAN_ONLY=true"
if /i "%~1"=="--help" set "SHOW_HELP=true"
if /i "%~1"=="-h" set "SHOW_HELP=true"
shift
goto :parse_args
:after_parse

:: 显示帮助
if "%SHOW_HELP%"=="true" (
    call :show_help
    exit /b 0
)

:: 主流程
call :main
exit /b %errorlevel%

:show_help
echo.
echo 座位管理系统 - Windows 一键启动脚本
echo.
echo 用法: run.bat [选项]
echo.
echo 选项:
echo   --rebuild    强制重新编译
echo   --clean      清理构建目录
echo   --help       显示此帮助信息
echo.
echo 测试账号:
echo   管理员: admin / admin123
echo   普通用户: user / user123
echo.
echo 前置要求:
echo   1. 安装 Visual Studio 2019+ (含 C++ 开发工具)
echo   2. 安装 CMake 3.16+
echo   3. 安装 Qt 6.4+
echo   4. 设置环境变量 CMAKE_PREFIX_PATH 指向 Qt 安装目录
echo      例如: set CMAKE_PREFIX_PATH=C:\Qt\6.6.0\msvc2019_64
echo.
goto :eof

:print_info
echo %BLUE%[INFO]%NC% %~1
goto :eof

:print_success
echo %GREEN%[SUCCESS]%NC% %~1
goto :eof

:print_warning
echo %YELLOW%[WARNING]%NC% %~1
goto :eof

:print_error
echo %RED%[ERROR]%NC% %~1
goto :eof

:check_dependencies
call :print_info "检查依赖..."

:: 检查 cmake
where cmake >nul 2>&1
if %errorlevel% neq 0 (
    call :print_error "未找到 cmake，请安装 CMake 3.16+"
    call :print_info "下载地址: https://cmake.org/download/"
    exit /b 1
)
for /f "tokens=3" %%v in ('cmake --version ^| findstr /i "version"') do (
    call :print_info "cmake: %%v"
)

:: 检查 Visual Studio / MSVC
where cl >nul 2>&1
if %errorlevel% neq 0 (
    :: 尝试找到 Visual Studio
    call :find_vs
    if !errorlevel! neq 0 (
        call :print_error "未找到 Visual Studio C++ 编译器"
        call :print_info "请安装 Visual Studio 2019+ 并选择 C++ 开发工具"
        call :print_info "或者从开始菜单运行 'Developer Command Prompt for VS'"
        exit /b 1
    )
)
call :print_info "MSVC 编译器已就绪"

:: 检查 Qt
if not defined CMAKE_PREFIX_PATH (
    call :find_qt
)

if not defined CMAKE_PREFIX_PATH (
    call :print_error "未找到 Qt6 安装路径"
    call :print_info "请设置环境变量 CMAKE_PREFIX_PATH"
    call :print_info "例如: set CMAKE_PREFIX_PATH=C:\Qt\6.6.0\msvc2019_64"
    exit /b 1
)
call :print_info "Qt路径: %CMAKE_PREFIX_PATH%"

call :print_success "依赖检查通过"
goto :eof

:find_vs
:: 尝试常见的 VS 安装位置
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
    for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
        set "VS_PATH=%%i"
    )
    if defined VS_PATH (
        call "%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
        exit /b 0
    )
)
exit /b 1

:find_qt
:: 尝试常见的 Qt 安装位置
set "QT_SEARCH_PATHS=C:\Qt D:\Qt E:\Qt %USERPROFILE%\Qt"

for %%p in (%QT_SEARCH_PATHS%) do (
    if exist "%%p" (
        :: 查找最新的 Qt6 版本
        for /d %%v in ("%%p\6.*") do (
            if exist "%%v\msvc2019_64" (
                set "CMAKE_PREFIX_PATH=%%v\msvc2019_64"
            ) else if exist "%%v\msvc2022_64" (
                set "CMAKE_PREFIX_PATH=%%v\msvc2022_64"
            )
        )
    )
)
goto :eof

:clean_build
call :print_info "清理构建目录..."
if exist "%BUILD_DIR%" (
    rmdir /s /q "%BUILD_DIR%"
)
if exist "%PROJECT_DIR%*.db" (
    del /q "%PROJECT_DIR%*.db"
)
if exist "%PROJECT_DIR%logs" (
    rmdir /s /q "%PROJECT_DIR%logs"
)
call :print_success "清理完成"
goto :eof

:build_project
call :print_info "开始编译项目..."

:: 创建构建目录
if not exist "%BUILD_DIR%" (
    mkdir "%BUILD_DIR%"
)
cd /d "%BUILD_DIR%"

:: 配置 cmake
call :print_info "配置 CMake..."
cmake -DCMAKE_PREFIX_PATH="%CMAKE_PREFIX_PATH%" -DCMAKE_BUILD_TYPE=Release ..
if %errorlevel% neq 0 (
    call :print_error "CMake 配置失败"
    exit /b 1
)

:: 编译
call :print_info "编译中..."
cmake --build . --config Release --parallel
if %errorlevel% neq 0 (
    call :print_error "编译失败"
    exit /b 1
)

call :print_success "编译完成"
cd /d "%PROJECT_DIR%"
goto :eof

:run_app
:: 检查可执行文件
set "EXE_PATH="
if exist "%EXECUTABLE%" (
    set "EXE_PATH=%EXECUTABLE%"
) else if exist "%EXECUTABLE_DEBUG%" (
    set "EXE_PATH=%EXECUTABLE_DEBUG%"
) else if exist "%BUILD_DIR%\SeatManagementSystem.exe" (
    set "EXE_PATH=%BUILD_DIR%\SeatManagementSystem.exe"
)

if not defined EXE_PATH (
    call :print_error "可执行文件不存在，需要先编译"
    exit /b 1
)

call :print_success "启动座位管理系统..."
echo.
echo ==========================================
echo   座位管理系统
echo ==========================================
echo   测试账号:
echo     管理员: admin / admin123
echo     普通用户: user / user123
echo ==========================================
echo.

:: 设置 Qt 插件和 DLL 路径
if defined CMAKE_PREFIX_PATH (
    set "PATH=%CMAKE_PREFIX_PATH%\bin;%PATH%"
    set "QT_PLUGIN_PATH=%CMAKE_PREFIX_PATH%\plugins"
)

cd /d "%BUILD_DIR%"
start "" "%EXE_PATH%"
goto :eof

:main
echo.
echo ==========================================
echo      座位管理系统 - Windows 一键启动
echo ==========================================
echo.

:: 仅清理
if "%CLEAN_ONLY%"=="true" (
    call :clean_build
    exit /b 0
)

:: 检查依赖
call :check_dependencies
if %errorlevel% neq 0 exit /b %errorlevel%

:: 强制重新编译
if "%REBUILD%"=="true" (
    call :clean_build
)

:: 检查是否需要编译
set "NEED_BUILD=false"
if not exist "%EXECUTABLE%" (
    if not exist "%EXECUTABLE_DEBUG%" (
        if not exist "%BUILD_DIR%\SeatManagementSystem.exe" (
            set "NEED_BUILD=true"
        )
    )
)

if "%NEED_BUILD%"=="true" (
    call :build_project
    if %errorlevel% neq 0 exit /b %errorlevel%
) else (
    call :print_info "已存在编译结果，直接运行 (使用 --rebuild 强制重新编译)"
)

:: 运行程序
call :run_app
exit /b 0
