# ==========================================
# Development Stage
# ==========================================

FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04 AS devcontainer


RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential \
    gcc \
    g++ \
    cmake \
    ninja-build \
    git \
    pkg-config \
    clang \
    clangd \
    clang-format \
    clang-tidy \
    gdb \
    pkg-config \
    libsqlite3-dev \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

VOLUME ["/mnt/search-engine_vol"]

# ==========================================
# Build Stage
# ==========================================
FROM devcontainer AS build

WORKDIR /app

COPY . .

RUN cmake -S . -B build/release \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release

RUN cmake --build build/release