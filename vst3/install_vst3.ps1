# SPDX-License-Identifier: GPL-3.0-only
# Installs the native JUCE 8 S1Vave.vst3 (single self-contained bundle) into Common Files\VST3
# and removes stale vibe-host s1vave.vst3 / s1vave.clap copies to avoid duplicates.
$ErrorActionPreference = 'Continue'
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

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
    [Security.Principal.WindowsBuiltInRole]::Administrator)

$userVst3 = Join-Path $env:LOCALAPPDATA 'Programs\Common\VST3'
$sysVst3  = 'C:\Program Files\Common Files\VST3'
$sysClap  = 'C:\Program Files\Common Files\CLAP'
$userClap = Join-Path $env:LOCALAPPDATA 'Programs\Common\CLAP'

if ($isAdmin) { $dst = $sysVst3; $other = $userVst3; $label = 'System' }
else          { $dst = $userVst3; $other = $sysVst3; $label = 'User (not elevated)' }

New-Item -ItemType Directory -Force -Path $dst | Out-Null
$bundle = Join-Path $dst 'S1Vave.vst3'
if (Test-Path -LiteralPath $bundle) { Remove-Item -LiteralPath $bundle -Recurse -Force }
Copy-Item -LiteralPath $src -Destination $bundle -Recurse -Force
Write-Output "[OK] Installed native JUCE S1Vave.vst3 -> $bundle ($label)"

# Remove old vibe-host s1vave.vst3 / s1vave.clap if accessible
foreach ($old in @(
    (Join-Path $dst 's1vave.vst3'),
    (Join-Path $other 'S1Vave.vst3'),
    (Join-Path $other 's1vave.vst3'),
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
            Write-Warning "[SKIP] Could not remove $old (run as Admin or close DAW)"
        }
    }
}
Write-Output "=== Done ($label) ==="
