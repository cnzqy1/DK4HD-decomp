<#
.SYNOPSIS
    Builds one or all DK4HD matching-decompilation targets using the portable MSVC v140 toolchain.
.PARAMETER Target
    'all' (default), 'dk4hd', 'world', 'launcher', 'shaders', or 'clean'.
.EXAMPLE
    .\scripts\build.ps1
    .\scripts\build.ps1 -Target dk4hd
    .\scripts\build.ps1 -Target launcher
#>
param(
    [ValidateSet('all', 'dk4hd', 'world', 'launcher', 'shaders', 'clean')]
    [string]$Target = 'all'
)

$ErrorActionPreference = 'Stop'
$DecompRoot = Split-Path -Parent $PSScriptRoot
Push-Location $DecompRoot

try {
    if ($Target -eq 'clean') {
        # Only build outputs
        $Dirs = @('x64', 'x86')
        foreach ($d in $Dirs) {
            Remove-Item -Recurse -Force -ErrorAction SilentlyContinue (Join-Path $DecompRoot "build\$d")
        }
        Write-Host "Cleaned build/{$($Dirs -join ',')}." -ForegroundColor Yellow
        return
    }

    # Ensure Steamworks import libs exist
    $Steam64 = Join-Path $DecompRoot 'third_party\steamworks\lib\win64\steam_api64.lib'
    $Steam32 = Join-Path $DecompRoot 'third_party\steamworks\lib\win32\steam_api.lib'
    $SteamDefs = @('steam_api64.def', 'steam_api.def') | ForEach-Object { Join-Path $DecompRoot "third_party\steamworks\$_" }
    $SteamStale = (-not (Test-Path $Steam64)) -or (-not (Test-Path $Steam32))
    if (-not $SteamStale) {
        $OldestLib = @((Get-Item $Steam64).LastWriteTimeUtc, (Get-Item $Steam32).LastWriteTimeUtc) | Sort-Object | Select-Object -First 1
        $SteamStale = [bool]($SteamDefs | Where-Object { (Get-Item $_).LastWriteTimeUtc -gt $OldestLib })
    }
    if ($SteamStale) {
        & (Join-Path $PSScriptRoot 'gen_steam_libs.ps1')
    }

    $BuildX64      = $Target -in @('all', 'dk4hd', 'world', 'shaders')
    $BuildLauncher = $Target -in @('all', 'launcher')

    $X64SubDir      = 'build\x64'
    $X64Preset      = 'dk4hd-x64'
    $LauncherSubDir = 'build\x86'
    $LauncherPreset = 'launcher-x86'
    $ExtraCMakeArgs = @()

    function Ensure-CMakePresetConfigured {
        param(
            [string]$BuildSubDir,
            [string]$PresetName,
            [string[]]$ConfigureArgs = @()
        )
        $FullBuildDir = Join-Path $DecompRoot $BuildSubDir
        $NinjaFile    = Join-Path $FullBuildDir 'build.ninja'
        $CacheFile    = Join-Path $FullBuildDir 'CMakeCache.txt'
        $ActiveCl     = (Get-Command cl.exe).Source.Replace('\', '/')

        $NeedsReconfig = -not (Test-Path $NinjaFile)
        # build.ninja does not depend on CMakePresets.json: a preset edit reaches an existing folder only by a new
        # configure, so the presets' hash at the last configure is kept beside the cache.
        $PresetStamp = Join-Path $FullBuildDir 'dk4hd_presets.sha256'
        $PresetHash  = (Get-FileHash -Algorithm SHA256 (Join-Path $DecompRoot 'CMakePresets.json')).Hash
        if (-not $NeedsReconfig -and ((-not (Test-Path $PresetStamp)) -or
                                      ((Get-Content -Raw $PresetStamp).Trim() -ne $PresetHash))) {
            $NeedsReconfig = $true
        }
        if (-not $NeedsReconfig -and (Test-Path $CacheFile)) {
            $CachedLine = Select-String -Path $CacheFile -Pattern '^CMAKE_CXX_COMPILER:[^=]+=(.+)$' | Select-Object -First 1
            if ($CachedLine) {
                $CachedCl = $CachedLine.Matches[0].Groups[1].Value.Trim().Replace('\', '/')
                if ($CachedCl.ToLowerInvariant() -ne $ActiveCl.ToLowerInvariant()) {
                    Write-Host "[DK4HD decomp] Compiler changed ($CachedCl -> $ActiveCl); cleaning $BuildSubDir for fresh configure..." -ForegroundColor Yellow
                    Remove-Item -Recurse -Force $FullBuildDir
                    $NeedsReconfig = $true
                }
            }
            if (-not $NeedsReconfig -and $ConfigureArgs.Count -gt 0) {
                foreach ($arg in $ConfigureArgs) {
                    if ($arg -match '^-D([^=]+)=(.+)$') {
                        $varName = $Matches[1]
                        $wantVal = $Matches[2]
                        $line = Select-String -Path $CacheFile -Pattern "^${varName}:[^=]+=(.+)$" | Select-Object -First 1
                        if (-not $line -or $line.Matches[0].Groups[1].Value.Trim() -ne $wantVal) {
                            $NeedsReconfig = $true
                            break
                        }
                    }
                }
            }
        }
        if ($NeedsReconfig) {
            & cmake --preset $PresetName @ConfigureArgs
            if ($LASTEXITCODE -ne 0) { throw "CMake configure failed for $PresetName" }
            Set-Content -NoNewline -Path $PresetStamp -Value $PresetHash
        }
    }

    if ($BuildX64) {
        . (Join-Path $DecompRoot 'env.ps1') -Arch x64
        Ensure-CMakePresetConfigured -BuildSubDir $X64SubDir -PresetName $X64Preset -ConfigureArgs $ExtraCMakeArgs
        [string[]]$x64Targets = switch ($Target) {
            'dk4hd'   { ,@('DK4HD_jp') }
            'world'   { @('World0', 'World1') }
            'shaders' { ,@('shaders') }
            default   { @('DK4HD_jp', 'World0', 'World1', 'shaders') }
        }
        & cmake --build --preset $X64Preset --target $x64Targets
        if ($LASTEXITCODE -ne 0) { throw "Build failed for $X64Preset ($($x64Targets -join ', '))" }
    }

    if ($BuildLauncher) {
        . (Join-Path $DecompRoot 'env.ps1') -Arch x86
        Ensure-CMakePresetConfigured -BuildSubDir $LauncherSubDir -PresetName $LauncherPreset -ConfigureArgs $ExtraCMakeArgs
        & cmake --build --preset $LauncherPreset --target DK4HDLauncher
        if ($LASTEXITCODE -ne 0) { throw "Build failed for $LauncherPreset" }
    }

    Write-Host "`n[DK4HD decomp] Build succeeded ($Target)." -ForegroundColor Green
} finally {
    Pop-Location
}
