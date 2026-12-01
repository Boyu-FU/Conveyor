#!/usr/bin/env sh
set -eu

# Docker 内的 Bootstrap 主机测试脚本：只编译纯 C++ 外壳 + C 风格核心逻辑。
mkdir -p build

g++ -std=c++17 -Wall -Wextra \
    -I. -Iinclude -Itest_support \
    tools/native_tests.cpp \
    src/TrafficFSM.cpp \
    src/NetworkFsm.cpp \
    src/nfc_parse.cpp \
    src/core/config_validation.cpp \
    src/core/http_protocol.cpp \
    -o build/bootstrap_tests

build/bootstrap_tests
