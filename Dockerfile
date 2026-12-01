FROM gcc:14-bookworm

WORKDIR /workspace

# 主机端 Bootstrap 纯逻辑测试使用容器内 g++，不依赖本机 PlatformIO/MSVC。
CMD ["sh", "scripts/run_native_tests.sh"]
