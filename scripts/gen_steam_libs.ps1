$ErrorActionPreference = 'Stop'
$DecompRoot = Split-Path -Parent $PSScriptRoot
$LibExe     = Join-Path $DecompRoot 'tools\msvc140\VC\bin\amd64\lib.exe'
$SteamRoot  = Join-Path $DecompRoot 'third_party\steamworks'

$Out64 = Join-Path $SteamRoot 'lib\win64'
$Out32 = Join-Path $SteamRoot 'lib\win32'
New-Item -ItemType Directory -Force -Path $Out64, $Out32 | Out-Null

# Ensure link/lib DLLs are on PATH
$VcBin64 = Join-Path $DecompRoot 'tools\msvc140\VC\bin\amd64'
$env:PATH = "$VcBin64;$env:PATH"

& $LibExe /nologo /machine:X64 "/def:$SteamRoot\steam_api64.def" "/out:$Out64\steam_api64.lib"
if ($LASTEXITCODE -ne 0) { throw "Failed to generate steam_api64.lib" }

& $LibExe /nologo /machine:X86 "/def:$SteamRoot\steam_api.def" "/out:$Out32\steam_api.lib"
if ($LASTEXITCODE -ne 0) { throw "Failed to generate steam_api.lib" }

Write-Host "Generated:"
Write-Host "  $Out64\steam_api64.lib"
Write-Host "  $Out32\steam_api.lib"
