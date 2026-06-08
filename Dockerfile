# =============================================================================
# 座位管理系统 Dockerfile
# 多阶段构建，支持 ARM64 (Apple Silicon) 和 AMD64 (Intel/AMD) 架构
# 
# 验证多架构支持:
#   docker pull --platform linux/arm64 ubuntu:22.04
#   docker pull --platform linux/amd64 ubuntu:22.04
#
# 构建命令:
#   单架构构建: docker build -t seat-management .
#   多架构构建: docker buildx build --platform linux/amd64,linux/arm64 -t seat-management .
# =============================================================================

# ==================== 构建阶段 ====================
# 使用 ubuntu:22.04 作为基础镜像（官方支持 arm64/amd64）
FROM ubuntu:22.04 AS builder

# 构建参数
ARG TARGETPLATFORM
ARG BUILDPLATFORM
ARG TARGETOS
ARG TARGETARCH

# 设置环境变量，避免交互式安装
ENV DEBIAN_FRONTEND=noninteractive
ENV TZ=Asia/Shanghai

# 显示构建平台信息
RUN echo "Building on $BUILDPLATFORM for $TARGETPLATFORM (arch: $TARGETARCH)"

# 安装构建所需依赖
RUN apt-get update && apt-get install -y --no-install-recommends \
    # 基础构建工具
    build-essential \
    cmake \
    ninja-build \
    pkg-config \
    # Qt6 开发包
    qt6-base-dev \
    qt6-charts-dev \
    libqt6sql6-sqlite \
    qt6-l10n-tools \
    # X11 和 OpenGL 开发库
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libxkbcommon-dev \
    libxkbcommon-x11-dev \
    libxcb-icccm4-dev \
    libxcb-image0-dev \
    libxcb-keysyms1-dev \
    libxcb-randr0-dev \
    libxcb-render-util0-dev \
    libxcb-shape0-dev \
    libxcb-xfixes0-dev \
    libxcb-xinerama0-dev \
    libxcb-cursor-dev \
    libxcb-util-dev \
    libxcb1-dev \
    libx11-xcb-dev \
    # 清理缓存
    && rm -rf /var/lib/apt/lists/* \
    && apt-get clean

# 设置工作目录
WORKDIR /app

# 复制源代码（使用 .dockerignore 排除不需要的文件）
COPY CMakeLists.txt .
COPY schema.sql .
COPY src/ src/
COPY resources/ resources/

# 创建构建目录并编译
RUN mkdir -p build && cd build && \
    cmake .. \
        -G Ninja \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr/local && \
    ninja && \
    echo "Build completed successfully for $TARGETARCH"

# ==================== 运行阶段 ====================
# 使用精简的运行时镜像
FROM ubuntu:22.04 AS runtime

# 设置环境变量
ENV DEBIAN_FRONTEND=noninteractive
ENV TZ=Asia/Shanghai
ENV LANG=C.UTF-8
ENV LC_ALL=C.UTF-8

# 安装运行时依赖（最小化安装）
RUN apt-get update && apt-get install -y --no-install-recommends \
    # Qt6 运行时库
    libqt6core6 \
    libqt6gui6 \
    libqt6widgets6 \
    libqt6sql6 \
    libqt6sql6-sqlite \
    libqt6charts6 \
    # X11 运行时库
    libgl1 \
    libglu1-mesa \
    libxkbcommon0 \
    libxkbcommon-x11-0 \
    libxcb-icccm4 \
    libxcb-image0 \
    libxcb-keysyms1 \
    libxcb-randr0 \
    libxcb-render-util0 \
    libxcb-shape0 \
    libxcb-xfixes0 \
    libxcb-xinerama0 \
    libxcb-cursor0 \
    libxcb-util1 \
    libxcb1 \
    libx11-xcb1 \
    # 中文字体支持
    fonts-wqy-microhei \
    fonts-wqy-zenhei \
    fonts-noto-cjk \
    # 清理缓存
    && rm -rf /var/lib/apt/lists/* \
    && apt-get clean

# 创建应用目录
WORKDIR /app

# 从构建阶段复制编译产物
COPY --from=builder /app/build/SeatManagementSystem /app/
COPY --from=builder /app/schema.sql /app/

# 创建数据和日志目录
RUN mkdir -p /app/data /app/logs && \
    chmod 755 /app/SeatManagementSystem

# 设置 Qt 平台和显示环境变量
ENV QT_QPA_PLATFORM=xcb
ENV QT_QPA_PLATFORMTHEME=gtk3
ENV DISPLAY=:0

# 健康检查（检查可执行文件是否存在）
HEALTHCHECK --interval=30s --timeout=10s --start-period=5s --retries=3 \
    CMD test -x /app/SeatManagementSystem || exit 1

# 设置入口点
ENTRYPOINT ["/app/SeatManagementSystem"]
