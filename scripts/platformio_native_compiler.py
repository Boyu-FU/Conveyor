import os

Import("env")  # noqa: F821

# PlatformIO native 默认调用 gcc/g++，但这些名字必须在 PATH 中可找到。
# 这里在构建开始前把 MSYS2 UCRT64 放到 PATH 最前面，保证插件按钮和
# `pio test -e native` 都能找到编译器，无需用户手动改 Windows 环境变量。
compiler_dir = "C:/msys64/ucrt64/bin"
if os.path.isdir(compiler_dir):
    env.PrependENVPath("PATH", compiler_dir)
