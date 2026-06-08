#!/bin/bash

# 座位管理系统 - 一键卸载脚本
# 用法: ./uninstall.sh [选项]
# 选项:
#   --all      卸载所有依赖（包括cmake、Qt6等）
#   --deps     仅卸载依赖，保留项目文件
#   --project  仅清理项目文件，保留依赖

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
    echo "座位管理系统 - 一键卸载脚本"
    echo ""
    echo "用法: ./uninstall.sh [选项]"
    echo ""
    echo "选项:"
    echo "  --all      卸载所有（项目文件 + 依赖）"
    echo "  --deps     仅卸载依赖，保留项目文件"
    echo "  --project  仅清理项目文件，保留依赖（默认）"
    echo "  --help     显示此帮助信息"
    echo ""
    echo "注意: 卸载依赖可能会影响其他使用这些依赖的项目"
}

# 检测系统类型
detect_os() {
    if [[ "$OSTYPE" == "darwin"* ]]; then
        OS_TYPE="macos"
        if [[ $(uname -m) == "arm64" ]]; then
            ARCH="arm64"
            HOMEBREW_PREFIX="/opt/homebrew"
        else
            ARCH="x86_64"
            HOMEBREW_PREFIX="/usr/local"
        fi
    elif [[ "$OSTYPE" == "linux-gnu"* ]]; then
        OS_TYPE="linux"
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
    print_info "检测到系统: $OS_TYPE"
}


# 清理项目文件
clean_project() {
    print_info "清理项目构建文件..."
    
    # 删除构建目录
    if [ -d "$BUILD_DIR" ]; then
        rm -rf "$BUILD_DIR"
        print_info "已删除: $BUILD_DIR"
    fi
    
    # 删除数据库文件
    if ls "$PROJECT_DIR"/*.db 1> /dev/null 2>&1; then
        rm -f "$PROJECT_DIR"/*.db
        print_info "已删除: 数据库文件 (*.db)"
    fi
    
    # 删除日志目录
    if [ -d "$PROJECT_DIR/logs" ]; then
        rm -rf "$PROJECT_DIR/logs"
        print_info "已删除: logs/"
    fi
    
    # 删除CMake缓存文件
    rm -f "$PROJECT_DIR/CMakeCache.txt" 2>/dev/null || true
    rm -rf "$PROJECT_DIR/CMakeFiles" 2>/dev/null || true
    
    print_success "项目文件清理完成"
}

# 卸载macOS依赖
uninstall_macos_deps() {
    print_info "卸载 macOS 依赖..."
    
    if ! command -v brew &> /dev/null; then
        print_warning "Homebrew 未安装，跳过依赖卸载"
        return
    fi
    
    # 卸载Qt6
    print_info "检查 Qt6..."
    for qt_pkg in qt@6 qt; do
        if brew list "$qt_pkg" &> /dev/null; then
            print_info "卸载 $qt_pkg..."
            brew uninstall "$qt_pkg" || true
        fi
    done
    
    # 卸载cmake
    if brew list cmake &> /dev/null; then
        print_info "卸载 cmake..."
        brew uninstall cmake || true
    fi
    
    # 清理Homebrew缓存
    print_info "清理 Homebrew 缓存..."
    brew cleanup || true
    
    print_success "macOS 依赖卸载完成"
}

# 卸载Debian/Ubuntu依赖
uninstall_debian_deps() {
    print_info "卸载 Debian/Ubuntu 依赖..."
    
    # 卸载Qt6相关包
    print_info "卸载 Qt6..."
    sudo apt-get remove -y \
        qt6-base-dev \
        qt6-charts-dev \
        libqt6sql6-sqlite \
        libqt6widgets6 \
        libqt6gui6 \
        libqt6core6 \
        2>/dev/null || true
    
    # 卸载cmake
    print_info "卸载 cmake..."
    sudo apt-get remove -y cmake 2>/dev/null || true
    
    # 清理不需要的包
    print_info "清理不需要的包..."
    sudo apt-get autoremove -y || true
    
    print_success "Debian/Ubuntu 依赖卸载完成"
}

# 卸载Fedora/RHEL依赖
uninstall_fedora_deps() {
    print_info "卸载 Fedora/RHEL 依赖..."
    
    # 卸载Qt6
    print_info "卸载 Qt6..."
    sudo dnf remove -y \
        qt6-qtbase-devel \
        qt6-qtcharts-devel \
        2>/dev/null || true
    
    # 卸载cmake
    print_info "卸载 cmake..."
    sudo dnf remove -y cmake 2>/dev/null || true
    
    # 清理
    print_info "清理不需要的包..."
    sudo dnf autoremove -y || true
    
    print_success "Fedora/RHEL 依赖卸载完成"
}

# 卸载Arch依赖
uninstall_arch_deps() {
    print_info "卸载 Arch Linux 依赖..."
    
    # 卸载Qt6和cmake
    print_info "卸载依赖包..."
    sudo pacman -Rns --noconfirm \
        qt6-base \
        qt6-charts \
        cmake \
        2>/dev/null || true
    
    print_success "Arch Linux 依赖卸载完成"
}


# 卸载所有依赖
uninstall_dependencies() {
    print_info "开始卸载依赖..."
    
    detect_os
    
    echo ""
    print_warning "⚠️  警告: 卸载依赖可能会影响其他使用这些依赖的项目！"
    print_warning "将要卸载: cmake, Qt6 及相关组件"
    echo ""
    read -p "确定要继续吗？[y/N] " -n 1 -r
    echo ""
    
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        print_info "已取消卸载"
        return
    fi
    
    case $OS_TYPE in
        macos)
            uninstall_macos_deps
            ;;
        linux)
            case $DISTRO in
                ubuntu|debian|linuxmint|pop)
                    uninstall_debian_deps
                    ;;
                fedora|rhel|centos|rocky|almalinux)
                    uninstall_fedora_deps
                    ;;
                arch|manjaro|endeavouros)
                    uninstall_arch_deps
                    ;;
                *)
                    print_warning "未知的Linux发行版: $DISTRO"
                    print_info "尝试使用Debian方式卸载..."
                    uninstall_debian_deps
                    ;;
            esac
            ;;
        *)
            print_error "不支持的操作系统: $OSTYPE"
            ;;
    esac
    
    print_success "依赖卸载完成"
}

# 主流程
main() {
    echo ""
    echo "=========================================="
    echo "     🗑️  座位管理系统 - 一键卸载脚本"
    echo "=========================================="
    echo ""
    
    # 解析参数
    UNINSTALL_ALL=false
    UNINSTALL_DEPS=false
    UNINSTALL_PROJECT=false
    
    # 默认只清理项目
    if [ $# -eq 0 ]; then
        UNINSTALL_PROJECT=true
    fi
    
    for arg in "$@"; do
        case $arg in
            --all)
                UNINSTALL_ALL=true
                ;;
            --deps)
                UNINSTALL_DEPS=true
                ;;
            --project)
                UNINSTALL_PROJECT=true
                ;;
            --help|-h)
                show_help
                exit 0
                ;;
            *)
                print_warning "未知参数: $arg"
                show_help
                exit 1
                ;;
        esac
    done
    
    # 执行卸载
    if [ "$UNINSTALL_ALL" = true ]; then
        clean_project
        uninstall_dependencies
    elif [ "$UNINSTALL_DEPS" = true ]; then
        uninstall_dependencies
    elif [ "$UNINSTALL_PROJECT" = true ]; then
        clean_project
    fi
    
    echo ""
    print_success "✅ 卸载完成！"
    echo ""
}

# 执行主流程
main "$@"
