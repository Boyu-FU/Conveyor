#!/usr/bin/env sh
set -eu

# Bootstrap 指定的交通灯 FSM 主机驱动，在 Docker 内运行。
mkdir -p build

g++ -std=c++17 -Wall -Wextra -Iinclude \
    native_main.cpp src/TrafficFSM.cpp \
    -o build/traffic_fsm

printf 'TIMER_TICK\nTIMER_TICK\nFAULT\nRESET\n' | build/traffic_fsm
