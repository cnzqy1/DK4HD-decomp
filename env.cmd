@echo off
rem Unified toolchain (see env.ps1): VS2015 U3 + KB3165756 (19.00.24215.1) + Windows 8.1 SDK + UCRT 10.0.10240.0
rem + DXSDK June 2010. ktsl2 uses the pre-KB 24210 front/back ends via /B1 /Bx /B2 (added by CMakeLists.txt).
set "ARCH=%~1"
if "%ARCH%"=="" set "ARCH=x64"

set "DECOMP_ROOT=%~dp0"
if "%DECOMP_ROOT:~-1%"=="\" set "DECOMP_ROOT=%DECOMP_ROOT:~0,-1%"
set "TOOLS_ROOT=%DECOMP_ROOT%\tools"
set "MSVC_ROOT=%TOOLS_ROOT%\msvc140\VC"
set "SDK81_ROOT=%TOOLS_ROOT%\winsdk_8.1"
set "UCRT_ROOT=%TOOLS_ROOT%\winsdk_10.0.10240.0"
set "UCRT_VER=10.0.10240.0"
set "DXSDK_ROOT=%TOOLS_ROOT%\dxsdk_jun10"

set "DK4HD_DECOMP_ROOT=%DECOMP_ROOT%"
set "DK4HD_ARCH=%ARCH%"
set "VCINSTALLDIR=%MSVC_ROOT%\"
set "WindowsSdkDir=%SDK81_ROOT%\"
set "UniversalCRTSdkDir=%UCRT_ROOT%\"
set "UCRTVersion=%UCRT_VER%"
set "DXSDK_DIR=%DXSDK_ROOT%\"
set "PYTHONUTF8=1"

if not defined DK4HD_BASE_PATH set "DK4HD_BASE_PATH=%PATH%"

if /I "%ARCH%"=="x64" (
    set "PATH=%MSVC_ROOT%\bin\amd64;%SDK81_ROOT%\bin\x64;%DXSDK_ROOT%\Utilities\bin\x64;%TOOLS_ROOT%\cmake\bin;%TOOLS_ROOT%\ninja;%TOOLS_ROOT%\objdiff;%DECOMP_ROOT%\.venv\Scripts;%DK4HD_BASE_PATH%"
    set "LIB=%MSVC_ROOT%\lib\amd64;%MSVC_ROOT%\atlmfc\lib\amd64;%DXSDK_ROOT%\Lib\x64;%UCRT_ROOT%\Lib\%UCRT_VER%\ucrt\x64;%SDK81_ROOT%\Lib\winv6.3\um\x64"
    set "INCLUDE=%MSVC_ROOT%\include;%MSVC_ROOT%\atlmfc\include;%DXSDK_ROOT%\Include;%UCRT_ROOT%\Include\%UCRT_VER%\ucrt;%SDK81_ROOT%\Include\shared;%SDK81_ROOT%\Include\um;%SDK81_ROOT%\Include\winrt"
) else (
    set "PATH=%MSVC_ROOT%\bin\amd64_x86;%MSVC_ROOT%\bin\amd64;%SDK81_ROOT%\bin\x86;%DXSDK_ROOT%\Utilities\bin\x86;%TOOLS_ROOT%\cmake\bin;%TOOLS_ROOT%\ninja;%TOOLS_ROOT%\objdiff;%DECOMP_ROOT%\.venv\Scripts;%DK4HD_BASE_PATH%"
    set "LIB=%MSVC_ROOT%\lib;%MSVC_ROOT%\atlmfc\lib;%DXSDK_ROOT%\Lib\x86;%UCRT_ROOT%\Lib\%UCRT_VER%\ucrt\x86;%SDK81_ROOT%\Lib\winv6.3\um\x86"
    set "INCLUDE=%MSVC_ROOT%\include;%MSVC_ROOT%\atlmfc\include;%UCRT_ROOT%\Include\%UCRT_VER%\ucrt;%SDK81_ROOT%\Include\shared;%SDK81_ROOT%\Include\um;%SDK81_ROOT%\Include\winrt;%DXSDK_ROOT%\Include"
)
echo [DK4HD decomp] Activated VS2015 U3+KB3165756 (cl 19.00.24215.1, %ARCH%) + Windows 8.1 SDK + UCRT %UCRT_VER% + DXSDK June 2010
