@echo off
setlocal

rem Bootstrap 指定的交通灯 FSM 主机驱动：从 stdin 一行读一个事件。
set "ROOT=%~dp0.."
set "BUILD=%ROOT%\build"
if not exist "%BUILD%" mkdir "%BUILD%"

set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" goto :no_vcvars
call "%VCVARS%"
if errorlevel 1 exit /b 1

cl /nologo /std:c++17 /EHsc /utf-8 /I"%ROOT%\include" /Fo:"%BUILD%\\" "%ROOT%\native_main.cpp" "%ROOT%\src\TrafficFSM.cpp" /Fe:"%BUILD%\traffic_fsm.exe"
if errorlevel 1 exit /b %errorlevel%

set "INPUT=%BUILD%\traffic_input.txt"
> "%INPUT%" echo TIMER_TICK
>> "%INPUT%" echo TIMER_TICK
>> "%INPUT%" echo FAULT
>> "%INPUT%" echo RESET
type "%INPUT%" | "%BUILD%\traffic_fsm.exe"
exit /b %errorlevel%

:no_vcvars
echo 未找到 vcvars64.bat，请安装 Visual Studio Build Tools 或改用 PlatformIO native。
exit /b 1
