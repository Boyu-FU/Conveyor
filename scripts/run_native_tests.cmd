@echo off
setlocal

rem 在没有 PlatformIO 的机器上，用 Visual Studio Build Tools 编译并运行 Bootstrap 主机测试。
set "ROOT=%~dp0.."
set "BUILD=%ROOT%\build"
if not exist "%BUILD%" mkdir "%BUILD%"

set "VCVARS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" goto :no_vcvars
call "%VCVARS%"
if errorlevel 1 exit /b 1

cl /nologo /std:c++17 /EHsc /utf-8 /I"%ROOT%" /I"%ROOT%\include" /I"%ROOT%\test_support" /Fo:"%BUILD%\\" "%ROOT%\tools\native_tests.cpp" "%ROOT%\src\TrafficFSM.cpp" "%ROOT%\src\NetworkFsm.cpp" "%ROOT%\src\nfc_parse.cpp" "%ROOT%\src\core\config_validation.cpp" "%ROOT%\src\core\http_protocol.cpp" /Fe:"%BUILD%\bootstrap_tests.exe"
if errorlevel 1 exit /b %errorlevel%

"%BUILD%\bootstrap_tests.exe"
exit /b %errorlevel%

:no_vcvars
echo 未找到 vcvars64.bat，请安装 Visual Studio Build Tools 或改用 PlatformIO native。
exit /b 1
