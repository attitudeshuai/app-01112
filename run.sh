#!/bin/bash

# 座位管理系统 - 一键启动脚本
# 用法: ./run.sh [选项]
# 选项:
#   --rebuild  强制重新编译
#   --clean    清理构建目录
#   --install  仅安装依赖

set -e

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# 项目路径
PROJECT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="${PROJECT_DIR}/build"
EXECUTABLE="${BUILD_DIR}/SeatManagementSystem"

# 打印带颜色的消息
print_info() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

# 显示帮助
show_help() {
    echo "座位管理系统 - 一键启动脚本"
    echo ""
    echo "用法: ./run.sh [选项]"
    echo ""
    echo "选项:"
    echo "  --rebuild    强制重新编译"
    echo "  --clean      清理构建目录"
    echo "  --install    仅安装依赖（不编译运行）"
    echo "  --help       显示此帮助信息"
    echo ""
    echo "测试账号:"
    echo "  管理员: admin / admin123"
    echo "  普通用户: user / user123"
}

# 检测系统类型
detect_os() {
    if [[ "$OSTYPE" == "darwin"* ]]; then
        OS_TYPE="macos"
        # 检测芯片架构
        if [[ $(uname -m) == "arm64" ]]; then
            ARCH="arm64"
            HOMEBREW_PREFIX="/opt/homebrew"
        else
            ARCH="x86_64"
            HOMEBREW_PREFIX="/usr/local"
        fi
    elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
        OS_TYPE="linux"
        # 检测Linux发行版
        if [ -f /etc/os-release ]; then
            . /etc/os-release
            DISTRO=$ID
        elif [ -f /etc/debian_version ]; then
            DISTRO="debian"
        elif [ -f /etc/redhat-release ]; then
            DISTRO="rhel"
        else
            DISTRO="unknown"
        fi
    else
        OS_TYPE="unknown"
    fi
    print_info "检测到系统: $OS_TYPE $([ -n "$ARCH" ] && echo "($ARCH)")"
}


# 安装Homebrew (macOS)
install_homebrew() {
    if ! command -v brew &> /dev/null; then
        print_info "正在安装 Homebrew..."
        /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
        
        # 配置环境变量
        if [[ "$ARCH" == "arm64" ]]; then
            echo 'eval "$(/opt/homebrew/bin/brew shellenv)"' >> ~/.zprofile
            eval "$(/opt/homebrew/bin/brew shellenv)"
        else
            echo 'eval "$(/usr/local/bin/brew shellenv)"' >> ~/.zprofile
            eval "$(/usr/local/bin/brew shellenv)"
        fi
        print_success "Homebrew 安装完成"
    else
        print_info "Homebrew 已安装: $(brew --version | head -1)"
    fi
}

# 安装Xcode命令行工具 (macOS)
install_xcode_cli() {
    if ! xcode-select -p &> /dev/null; then
        print_info "正在安装 Xcode 命令行工具..."
        xcode-select --install 2>/dev/null || true
        
        # 等待用户完成安装
        print_warning "请在弹出窗口中完成 Xcode 命令行工具安装"
        print_warning "安装完成后按 Enter 继续..."
        read -r
        
        # 验证安装
        if ! xcode-select -p &> /dev/null; then
            print_error "Xcode 命令行工具安装失败，请手动安装后重试"
            exit 1
        fi
    fi
    print_success "Xcode 命令行工具已就绪"
}

# 安装macOS依赖
install_macos_deps() {
    print_info "安装 macOS 依赖..."
    
    # 安装Xcode命令行工具
    install_xcode_cli
    
    # 安装Homebrew
    install_homebrew
    
    # 更新Homebrew
    print_info "更新 Homebrew..."
    brew update || true
    
    # 安装cmake
    if ! command -v cmake &> /dev/null; then
        print_info "安装 cmake..."
        brew install cmake
    else
        print_info "cmake 已安装: $(cmake --version | head -1)"
    fi
    
    # 安装Qt6
    QT_INSTALLED=false
    for qt_pkg in qt@6 qt; do
        if brew list "$qt_pkg" &> /dev/null; then
            QT_INSTALLED=true
            print_info "Qt6 已安装 ($qt_pkg)"
            break
        fi
    done
    
    if [ "$QT_INSTALLED" = false ]; then
        print_info "安装 Qt6..."
        brew install qt@6
    fi
    
    print_success "macOS 依赖安装完成"
}

# 安装Linux依赖 (Debian/Ubuntu)
install_debian_deps() {
    print_info "安装 Debian/Ubuntu 依赖..."
    
    # 更新包列表
    print_info "更新包列表..."
    sudo apt-get update
    
    # 安装编译工具
    print_info "安装编译工具..."
    sudo apt-get install -y build-essential cmake
    
    # 安装Qt6
    print_info "安装 Qt6..."
    sudo apt-get install -y \
        qt6-base-dev \
        qt6-charts-dev \
        libqt6sql6-sqlite \
        libqt6widgets6 \
        libqt6gui6 \
        libqt6core6 \
        libgl1-mesa-dev
    
    print_success "Debian/Ubuntu 依赖安装完成"
}

# 安装Linux依赖 (Fedora/RHEL)
install_fedora_deps() {
    print_info "安装 Fedora/RHEL 依赖..."
    
    # 安装编译工具
    print_info "安装编译工具..."
    sudo dnf install -y gcc-c++ cmake make
    
    # 安装Qt6
    print_info "安装 Qt6..."
    sudo dnf install -y \
        qt6-qtbase-devel \
        qt6-qtcharts-devel \
        mesa-libGL-devel
    
    print_success "Fedora/RHEL 依赖安装完成"
}

# 安装Linux依赖 (Arch)
install_arch_deps() {
    print_info "安装 Arch Linux 依赖..."
    
    # 安装编译工具和Qt6
    print_info "安装依赖包..."
    sudo pacman -Syu --noconfirm
    sudo pacman -S --noconfirm --needed \
        base-devel \
        cmake \
        qt6-base \
        qt6-charts
    
    print_success "Arch Linux 依赖安装完成"
}


# 安装所有依赖
install_dependencies() {
    print_info "开始安装依赖..."
    
    detect_os
    
    case $OS_TYPE in
        macos)
            install_macos_deps
            ;;
        linux)
            case $DISTRO in
                ubuntu|debian|linuxmint|pop)
                    install_debian_deps
                    ;;
                fedora|rhel|centos|rocky|almalinux)
                    install_fedora_deps
                    ;;
                arch|manjaro|endeavouros)
                    install_arch_deps
                    ;;
                *)
                    print_warning "未知的Linux发行版: $DISTRO"
                    print_info "尝试使用Debian方式安装..."
                    install_debian_deps
                    ;;
            esac
            ;;
        *)
            print_error "不支持的操作系统: $OSTYPE"
            exit 1
            ;;
    esac
    
    print_success "所有依赖安装完成！"
}

# 配置macOS环境
setup_macos_env() {
    print_info "配置 macOS 编译环境..."
    
    # 设置SDK路径
    if command -v xcrun &> /dev/null; then
        export SDKROOT=$(xcrun --sdk macosx --show-sdk-path 2>/dev/null)
        if [ -n "$SDKROOT" ]; then
            print_info "SDK路径: $SDKROOT"
            
            # 设置C++标准库路径
            export CXXFLAGS="-isysroot $SDKROOT -I$SDKROOT/usr/include/c++/v1 -stdlib=libc++"
            export CFLAGS="-isysroot $SDKROOT"
        fi
    fi
}

# 检查依赖
check_dependencies() {
    print_info "检查依赖..."
    
    detect_os
    
    MISSING_DEPS=false
    
    # 检查cmake
    if ! command -v cmake &> /dev/null; then
        print_warning "未找到 cmake"
        MISSING_DEPS=true
    else
        print_info "cmake: $(cmake --version | head -1)"
    fi
    
    # 检查Qt6
    if [[ "$OS_TYPE" == "macos" ]]; then
        setup_macos_env
        
        # 检查Qt6 - 多路径搜索
        QT_PATHS=(
            "${HOMEBREW_PREFIX}/opt/qt@6"
            "${HOMEBREW_PREFIX}/opt/qt"
            "/opt/homebrew/opt/qt@6"
            "/opt/homebrew/opt/qt"
            "/usr/local/opt/qt@6"
            "/usr/local/opt/qt"
        )
        
        QT_PATH=""
        for path in "${QT_PATHS[@]}"; do
            if [ -d "$path" ]; then
                QT_PATH="$path"
                break
            fi
        done
        
        if [ -z "$QT_PATH" ]; then
            print_warning "未找到 Qt6"
            MISSING_DEPS=true
        else
            export CMAKE_PREFIX_PATH="$QT_PATH"
            print_info "Qt路径: $QT_PATH"
            
            # 检查Qt版本
            if [ -f "$QT_PATH/bin/qmake" ]; then
                QT_VERSION=$("$QT_PATH/bin/qmake" --version 2>/dev/null | grep "Qt version" | awk '{print $4}')
                print_info "Qt版本: $QT_VERSION"
            fi
        fi
    else
        # Linux环境检查
        if ! pkg-config --exists Qt6Core 2>/dev/null; then
            if ! dpkg -l 2>/dev/null | grep -q qt6-base-dev; then
                if ! rpm -q qt6-qtbase-devel &>/dev/null 2>&1; then
                    print_warning "可能缺少Qt6开发包"
                    MISSING_DEPS=true
                fi
            fi
        fi
    fi
    
    # 如果缺少依赖，询问是否自动安装
    if [ "$MISSING_DEPS" = true ]; then
        echo ""
        print_warning "检测到缺少必要依赖"
        read -p "是否自动安装所有依赖？[Y/n] " -n 1 -r
        echo ""
        if [[ $REPLY =~ ^[Yy]$ ]] || [[ -z $REPLY ]]; then
            install_dependencies
            # 重新检查
            check_dependencies
        else
            print_error "请手动安装依赖后重试"
            exit 1
        fi
    else
        print_success "依赖检查通过"
    fi
}

# 清理构建目录
clean_build() {
    print_info "清理构建目录..."
    rm -rf "$BUILD_DIR"
    rm -f "$PROJECT_DIR"/*.db
    rm -rf "$PROJECT_DIR"/logs
    print_success "清理完成"
}


# 编译项目
build_project() {
    print_info "开始编译项目..."
    
    # 创建构建目录
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR"
    
    # 配置cmake参数
    CMAKE_ARGS=(
        "-DCMAKE_BUILD_TYPE=Release"
    )
    
    if [ -n "$CMAKE_PREFIX_PATH" ]; then
        CMAKE_ARGS+=("-DCMAKE_PREFIX_PATH=$CMAKE_PREFIX_PATH")
    fi
    
    if [ -n "$SDKROOT" ]; then
        CMAKE_ARGS+=("-DCMAKE_OSX_SYSROOT=$SDKROOT")
    fi
    
    # 配置cmake
    print_info "配置 CMake..."
    print_info "CMake参数: ${CMAKE_ARGS[*]}"
    cmake .. "${CMAKE_ARGS[@]}"
    
    # 获取CPU核心数
    if [[ "$OSTYPE" == "darwin"* ]]; then
        CORES=$(sysctl -n hw.ncpu 2>/dev/null || echo 4)
    else
        CORES=$(nproc 2>/dev/null || echo 4)
    fi
    
    # 编译
    print_info "编译中 (使用 $CORES 核心)..."
    cmake --build . --config Release -j"$CORES"
    
    print_success "编译完成"
}

# 运行程序
run_app() {
    if [ ! -f "$EXECUTABLE" ]; then
        print_error "可执行文件不存在，需要先编译"
        return 1
    fi
    
    print_success "启动座位管理系统..."
    echo ""
    echo "=========================================="
    echo "  🪑 座位管理系统"
    echo "=========================================="
    echo "  测试账号:"
    echo "    管理员: admin / admin123"
    echo "    普通用户: user / user123"
    echo "=========================================="
    echo ""
    
    cd "$BUILD_DIR"
    ./SeatManagementSystem
}

# 主流程
main() {
    echo ""
    echo "=========================================="
    echo "     🪑 座位管理系统 - 一键启动脚本"
    echo "=========================================="
    echo ""
    
    # 解析参数
    REBUILD=false
    CLEAN_ONLY=false
    INSTALL_ONLY=false
    
    for arg in "$@"; do
        case $arg in
            --rebuild)
                REBUILD=true
                ;;
            --clean)
                CLEAN_ONLY=true
                ;;
            --install)
                INSTALL_ONLY=true
                ;;
            --help|-h)
                show_help
                exit 0
                ;;
            *)
                print_warning "未知参数: $arg"
                ;;
        esac
    done
    
    # 仅安装依赖
    if [ "$INSTALL_ONLY" = true ]; then
        install_dependencies
        exit 0
    fi
    
    # 检查依赖（会自动询问是否安装）
    check_dependencies
    
    # 仅清理
    if [ "$CLEAN_ONLY" = true ]; then
        clean_build
        exit 0
    fi
    
    # 强制重新编译
    if [ "$REBUILD" = true ]; then
        clean_build
    fi
    
    # 检查是否需要编译
    if [ ! -f "$EXECUTABLE" ]; then
        build_project
    else
        print_info "已存在编译结果，直接运行 (使用 --rebuild 强制重新编译)"
    fi
    
    # 运行程序
    run_app
}

# 执行主流程
main "$@"
