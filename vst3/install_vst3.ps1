# SPDX-License-Identifier: GPL-3.0-only
# Installs the native JUCE 8 S1Vave.vst3 (single self-contained bundle) into C:\Program Files\Common Files\VST3
# and removes stale duplicates / old vibe-host s1vave copies once the system install succeeds.
$ErrorActionPreference = 'Stop'
$portableSrc = Join-Path $PSScriptRoot 'S1Vave.vst3'
$buildSrc    = Join-Path $PSScriptRoot 'build\S1Vave_artefacts\Release\VST3\S1Vave.vst3'

if (Test-Path -LiteralPath $portableSrc) {
    $src = $portableSrc
} elseif (Test-Path -LiteralPath $buildSrc) {
    $src = $buildSrc
} else {
    Write-Error "S1Vave.vst3 not found at $portableSrc or $buildSrc"
    exit 1
}

$sysVst3  = 'C:\Program Files\Common Files\VST3'
$userVst3 = Join-Path $env:LOCALAPPDATA 'Programs\Common\VST3'
$sysClap  = 'C:\Program Files\Common Files\CLAP'
$userClap = Join-Path $env:LOCALAPPDATA 'Programs\Common\CLAP'
$bundle   = Join-Path $sysVst3 'S1Vave.vst3'

try {
    New-Item -ItemType Directory -Force -Path $sysVst3 | Out-Null
    $staging = Join-Path $sysVst3 '.S1Vave.vst3.tmp'
    if (Test-Path -LiteralPath $staging) { Remove-Item -LiteralPath $staging -Recurse -Force }
    Copy-Item -LiteralPath $src -Destination $staging -Recurse -Force
    if (Test-Path -LiteralPath $bundle) { Remove-Item -LiteralPath $bundle -Recurse -Force }
    Rename-Item -LiteralPath $staging -NewName 'S1Vave.vst3'
    Write-Output "[OK] Installed native JUCE S1Vave.vst3 -> $bundle"
} catch {
    if (Test-Path -LiteralPath (Join-Path $sysVst3 '.S1Vave.vst3.tmp')) {
        Remove-Item -LiteralPath (Join-Path $sysVst3 '.S1Vave.vst3.tmp') -Recurse -Force -ErrorAction SilentlyContinue
    }
    Write-Warning "[DENIED] Could not install to $bundle ($($_.Exception.Message))"
    Write-Output "Run this in an Administrator PowerShell (close your DAW first):"
    Write-Output "  powershell -ExecutionPolicy Bypass -File `"$PSCommandPath`""
    exit 1
}

# Remove stale duplicates / old vibe-host copies only after system install succeeded
foreach ($old in @(
    (Join-Path $sysVst3 's1vave.vst3'),
    (Join-Path $userVst3 'S1Vave.vst3'),
    (Join-Path $userVst3 's1vave.vst3'),
    (Join-Path $sysClap 's1vave.clap'),
    (Join-Path $sysClap 's1vave.editor'),
    (Join-Path $userClap 's1vave.clap'),
    (Join-Path $userClap 's1vave.editor')
)) {
    if ($old -ne $bundle -and (Test-Path -LiteralPath $old)) {
        try {
            Remove-Item -LiteralPath $old -Recurse -Force -ErrorAction Stop
            Write-Output "[OK] Removed old copy: $old"
        } catch {
            Write-Warning "[SKIP] Could not remove $old ($($_.Exception.Message))"
        }
    }
}
Write-Output "=== Done (System: $bundle) ==="
