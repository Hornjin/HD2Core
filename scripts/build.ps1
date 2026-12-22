<#
.SYNOPSIS
Build the HD2Core DLL from vendored Lua 5.1.5 and src/hd2core.c.

.DESCRIPTION
Windows PowerShell 5.1 compatible. Uses Zig 0.14.1 as the C compiler, resource
compiler, and linker. No network access is needed once Zig is available.
#>
param(
    [string]$Version = '0.1.0',
    [string]$Zig = '',
    [string]$OutDir = ''
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$root = Split-Path -Parent $PSScriptRoot
if ([string]::IsNullOrWhiteSpace($OutDir)) {
    $OutDir = Join-Path $root 'dist'
}
if (-not (Test-Path -LiteralPath $OutDir -PathType Container)) {
    New-Item -ItemType Directory -Path $OutDir | Out-Null
}

if (-not [regex]::IsMatch($Version, '^(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)\.(0|[1-9][0-9]*)$')) {
    throw "Version must be a three-part numeric version such as 0.1.0; got: $Version"
}
$parts = @($Version.Split('.') | ForEach-Object { [int]$_ })
$dotted = '{0}.{1}.{2}.0' -f $parts[0], $parts[1], $parts[2]
$fileVersion = '{0},{1},{2},0' -f $parts[0], $parts[1], $parts[2]

if ([string]::IsNullOrWhiteSpace($Zig)) {
    $Zig = $env:ZIG
}
if ([string]::IsNullOrWhiteSpace($Zig)) {
    $zigCommand = Get-Command zig -ErrorAction SilentlyContinue
    if ($null -ne $zigCommand) {
        $Zig = $zigCommand.Source
    }
}
if ([string]::IsNullOrWhiteSpace($Zig) -or -not (Test-Path -LiteralPath $Zig -PathType Leaf)) {
    throw 'Zig 0.14.1 was not found. Pass -Zig, set ZIG, or add zig to PATH.'
}
$previousErrorAction = $ErrorActionPreference
$ErrorActionPreference = 'Continue'
$reportedZigVersion = (& $Zig version).Trim()
$zigVersionExit = $LASTEXITCODE
$ErrorActionPreference = $previousErrorAction
if ($zigVersionExit -ne 0 -or $reportedZigVersion -ne '0.14.1') {
    throw "This build pins Zig 0.14.1; got: $reportedZigVersion"
}

$luaDir = Join-Path $root 'third_party\lua-5.1.5\src'
if (-not (Test-Path -LiteralPath (Join-Path $luaDir 'lua.h') -PathType Leaf)) {
    throw "Missing vendored Lua sources: $luaDir"
}
$resourceTemplate = Join-Path $root 'src\hd2core.rc.in'
$resourceText = Get-Content -LiteralPath $resourceTemplate -Raw -Encoding utf8
$resourceText = $resourceText.Replace('@FILEVERSION@', $fileVersion)
$resourceText = $resourceText.Replace('@FILEVERSION_DOTTED@', $dotted)

$buildDir = Join-Path $root 'build'
if (-not (Test-Path -LiteralPath $buildDir -PathType Container)) {
    New-Item -ItemType Directory -Path $buildDir | Out-Null
}
$rcPath = Join-Path $buildDir 'hd2core.rc'
$resPath = Join-Path $buildDir 'hd2core.res'
$outDll = Join-Path $OutDir 'hd2core.dll'
[System.IO.File]::WriteAllText($rcPath, $resourceText, [System.Text.Encoding]::ASCII)

$ErrorActionPreference = 'Continue'
& $Zig rc $rcPath $resPath
$rcExit = $LASTEXITCODE
$ErrorActionPreference = $previousErrorAction
if ($rcExit -ne 0 -or -not (Test-Path -LiteralPath $resPath -PathType Leaf)) {
    throw "zig rc failed with exit code $rcExit"
}

$luaSources = @(Get-ChildItem -LiteralPath $luaDir -Filter '*.c' |
    Where-Object { $_.Name -notin @('lua.c', 'luac.c', 'print.c') } |
    Sort-Object Name |
    ForEach-Object { $_.FullName })
if ($luaSources.Count -eq 0) {
    throw "No Lua source files found in $luaDir"
}

$zigArgs = @(
    'cc', '-target', 'x86_64-windows-gnu', '-shared', '-O2', '-s',
    '-D_CRT_SECURE_NO_WARNINGS', "-I$luaDir",
    (Join-Path $root 'src\hd2core.c')
) + $luaSources + @($resPath, '-o', $outDll, '-lkernel32')
# Native compilers may write warnings to stderr. Windows PowerShell 5.1 can
# turn stderr into a terminating error when ErrorActionPreference is Stop, so
# judge the invocation by its real process exit code instead.
$ErrorActionPreference = 'Continue'
& $Zig @zigArgs
$compileExit = $LASTEXITCODE
$ErrorActionPreference = $previousErrorAction
if ($compileExit -ne 0) {
    throw "Zig build failed with exit code $compileExit"
}

$hash = (Get-FileHash -LiteralPath $outDll -Algorithm SHA256).Hash.ToLowerInvariant()
Write-Output "built $outDll"
Write-Output "sha256 $hash"
