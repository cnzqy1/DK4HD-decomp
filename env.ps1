<#
.SYNOPSIS
    Activates the portable DK4HD matching-decompilation toolchain environment in the current PowerShell session.
.DESCRIPTION
    Unified toolchain = the original build machine's setup, reconstructed from evidence in the original binaries:
      - Visual Studio 2015 Update 3 + KB3165756 (cl/link 19.00.24215.1 / 14.00.24215.1, cvtres 24210,
        U3 CRT/STL static libs built with 24123, ATL 14.0.23026, KB3165756 static MFC 14.0.24213)
      - Windows 8.1 SDK (um/shared/winrt headers, um import libs, rc.exe/mt.exe 6.3.9600)
      - Windows 10 Universal CRT 10.0.10240.0 (headers + libucrt)
      - DirectX SDK June 2010
    Exception (evidence: KB3165756 sqrt codegen): ktsl2 compiles with the pre-KB 19.00.24210 front/back ends via
    /B1 /Bx /B2 (CMakeLists.txt adds them automatically).
.PARAMETER Arch
    Target architecture: 'x64' (DK4HD_jp.exe, World0.dll, World1.dll) or 'x86' (DK4HDLauncher.exe).
.EXAMPLE
    . .\env.ps1 -Arch x64
    . .\env.ps1 -Arch x86
#>
param(
    [ValidateSet('x64', 'x86')]
    [string]$Arch = 'x64'
)

$DecompRoot = $PSScriptRoot
$ToolsRoot  = Join-Path $DecompRoot 'tools'
$MsvcRoot   = Join-Path $ToolsRoot 'msvc140\VC'
$Sdk81Root  = Join-Path $ToolsRoot 'winsdk_8.1'
$UcrtRoot   = Join-Path $ToolsRoot 'winsdk_10.0.10240.0'
$UcrtVer    = '10.0.10240.0'
$DxSdkRoot  = Join-Path $ToolsRoot 'dxsdk_jun10'
$CmakeBin   = Join-Path $ToolsRoot 'cmake\bin'
$NinjaBin   = Join-Path $ToolsRoot 'ninja'
$ObjdiffBin = Join-Path $ToolsRoot 'objdiff'
$VenvBin    = Join-Path $DecompRoot '.venv\Scripts'

$env:DK4HD_DECOMP_ROOT  = $DecompRoot
$env:DK4HD_ARCH         = $Arch
$env:VCINSTALLDIR       = "$MsvcRoot\"
$env:WindowsSdkDir      = "$Sdk81Root\"
$env:UniversalCRTSdkDir = "$UcrtRoot\"
$env:UCRTVersion        = $UcrtVer
$env:DXSDK_DIR          = "$DxSdkRoot\"

# Preserve a clean baseline PATH so switching x64 <-> x86 in the same shell never duplicates entries
if (-not $env:DK4HD_BASE_PATH) {
    $env:DK4HD_BASE_PATH = $env:PATH
}

# Include search order:
# - x64 (DK4HD_jp.exe): DXSDK June 2010 precedes the Windows SDK so d3dcompiler.h (v43), xinput.h (1.3),
#   xaudio2.h (2.7) and dinput.h resolve to June 2010 DXSDK.
# - x86 (DK4HDLauncher.exe): Windows SDK precedes DXSDK for headers (MFC/wincodec.h need the SDK's dxgitype.h), but
#   DXSDK precedes the Windows SDK for LIBS: the original launcher's d3d9!Direct3DCreate9 import hint (9) matches
#   only DXSDK June 2010's d3d9.lib.
if ($Arch -eq 'x64') {
    $VcBins = @((Join-Path $MsvcRoot 'bin\amd64'))
    $SdkBin = Join-Path $Sdk81Root 'bin\x64'
    $DxBin  = Join-Path $DxSdkRoot 'Utilities\bin\x64'
    $IncDirs = @(
        (Join-Path $MsvcRoot 'include'),
        (Join-Path $MsvcRoot 'atlmfc\include'),
        (Join-Path $DxSdkRoot 'Include'),
        (Join-Path $UcrtRoot "Include\$UcrtVer\ucrt"),
        (Join-Path $Sdk81Root 'Include\shared'),
        (Join-Path $Sdk81Root 'Include\um'),
        (Join-Path $Sdk81Root 'Include\winrt')
    )
    $LibDirs = @(
        (Join-Path $MsvcRoot 'lib\amd64'),
        (Join-Path $MsvcRoot 'atlmfc\lib\amd64'),
        (Join-Path $DxSdkRoot 'Lib\x64'),
        (Join-Path $UcrtRoot "Lib\$UcrtVer\ucrt\x64"),
        (Join-Path $Sdk81Root 'Lib\winv6.3\um\x64')
    )
} else {
    $VcBins = @(
        (Join-Path $MsvcRoot 'bin\amd64_x86'),
        (Join-Path $MsvcRoot 'bin\amd64')
    )
    $SdkBin = Join-Path $Sdk81Root 'bin\x86'
    $DxBin  = Join-Path $DxSdkRoot 'Utilities\bin\x86'
    $IncDirs = @(
        (Join-Path $MsvcRoot 'include'),
        (Join-Path $MsvcRoot 'atlmfc\include'),
        (Join-Path $UcrtRoot "Include\$UcrtVer\ucrt"),
        (Join-Path $Sdk81Root 'Include\shared'),
        (Join-Path $Sdk81Root 'Include\um'),
        (Join-Path $Sdk81Root 'Include\winrt'),
        (Join-Path $DxSdkRoot 'Include')
    )
    $LibDirs = @(
        (Join-Path $MsvcRoot 'lib'),
        (Join-Path $MsvcRoot 'atlmfc\lib'),
        (Join-Path $DxSdkRoot 'Lib\x86'),
        (Join-Path $UcrtRoot "Lib\$UcrtVer\ucrt\x86"),
        (Join-Path $Sdk81Root 'Lib\winv6.3\um\x86')
    )
}

$PathPrefix = ($VcBins + @($SdkBin, $DxBin, $CmakeBin, $NinjaBin, $ObjdiffBin, $VenvBin)) -join ';'
$env:PATH    = "$PathPrefix;$env:DK4HD_BASE_PATH"
$env:INCLUDE = $IncDirs -join ';'
$env:LIB     = $LibDirs -join ';'
$env:LIBPATH = ($LibDirs[0..1]) -join ';'
$env:PYTHONUTF8 = '1'

Write-Host "[DK4HD decomp] Activated VS2015 U3+KB3165756 (cl 19.00.24215.1, $Arch) + Windows 8.1 SDK + UCRT $UcrtVer + DXSDK June 2010 + CMake/Ninja/objdiff/reccmp" -ForegroundColor Cyan
