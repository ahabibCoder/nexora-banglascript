<#
.SYNOPSIS
    NEXORA BanglaScript — Windows Uninstaller
.DESCRIPTION
    Cleanly removes BanglaScript files from %LOCALAPPDATA%\Programs\BanglaScript,
    removes its User PATH entry without affecting any other PATH entries,
    and optionally uninstalls the VS Code extension.
#>
[CmdletBinding()]
param(
    [switch]$KeepExtension
)

$ErrorActionPreference = "Stop"

Write-Host "========================================================" -ForegroundColor Cyan
Write-Host "   NEXORA BanglaScript — Windows Uninstaller            " -ForegroundColor Cyan
Write-Host "========================================================`n" -ForegroundColor Cyan

$InstallDir = Join-Path $env:LOCALAPPDATA "Programs\BanglaScript"
$NormalizedTarget = $InstallDir.TrimEnd("\").ToLowerInvariant()

# 1. Remove User PATH entry safely without damaging unrelated entries
Write-Host "[1/3] Cleaning User PATH entry..." -ForegroundColor Cyan
$rawUserPath = [Environment]::GetEnvironmentVariable("Path", "User")
if ($rawUserPath) {
    $originalEntries = @($rawUserPath -split ";" | Where-Object { $_ -ne "" })
    $filteredEntries = @()
    $removedAny = $false

    foreach ($entry in $originalEntries) {
        $norm = $entry.Trim().TrimEnd("\").ToLowerInvariant()
        if ($norm -eq $NormalizedTarget -or $norm.EndsWith("\programs\banglascript")) {
            $removedAny = $true
            continue
        }
        $filteredEntries += $entry
    }

    if ($removedAny) {
        [Environment]::SetEnvironmentVariable("Path", ($filteredEntries -join ";"), "User")
        Write-Host "[OK] Removed BanglaScript from User PATH (all other PATH entries preserved)." -ForegroundColor Green
    } else {
        Write-Host "[INFO] BanglaScript entry was not present in User PATH." -ForegroundColor Gray
    }
} else {
    Write-Host "[INFO] User PATH is empty; nothing to remove." -ForegroundColor Gray
}

# Broadcast environment change
try {
    Add-Type -TypeDefinition @"
    using System;
    using System.Runtime.InteropServices;
    public static class UninstallEnvNotifier {
        [DllImport("user32.dll", SetLastError = true, CharSet = CharSet.Auto)]
        public static extern IntPtr SendMessageTimeout(IntPtr hWnd, uint Msg, UIntPtr wParam, string lParam, uint fuFlags, uint uTimeout, out UIntPtr lpdwResult);
    }
"@ -ErrorAction SilentlyContinue
    $res = [UIntPtr]::Zero
    [UninstallEnvNotifier]::SendMessageTimeout([IntPtr]0xffff, 0x001A, [UIntPtr]::Zero, "Environment", 2, 2000, [ref]$res) | Out-Null
} catch {}

# 2. Remove installed files cleanly
Write-Host "[2/3] Removing installed BanglaScript files..." -ForegroundColor Cyan
if (Test-Path $InstallDir) {
    # If running uninstall.ps1 directly from inside $InstallDir, remove subdirectories & binaries carefully
    Get-ChildItem -Path $InstallDir -Force | ForEach-Object {
        try {
            Remove-Item $_.FullName -Recurse -Force -ErrorAction SilentlyContinue
        } catch {}
    }
    try {
        Remove-Item $InstallDir -Recurse -Force -ErrorAction SilentlyContinue
    } catch {}
    Write-Host "[OK] Removed BanglaScript installation directory ($InstallDir)." -ForegroundColor Green
} else {
    Write-Host "[INFO] Installation directory not found at $InstallDir." -ForegroundColor Gray
}

# Clean up any legacy shadowed binaries in WindowsApps if they exist
$WindowsAppsDir = Join-Path $env:LOCALAPPDATA "Microsoft\WindowsApps"
foreach ($legacyExe in @("banglascript.exe", "bs.exe")) {
    $legacyPath = Join-Path $WindowsAppsDir $legacyExe
    if (Test-Path $legacyPath) {
        try { Remove-Item $legacyPath -Force -ErrorAction SilentlyContinue } catch {}
    }
}

# 3. Uninstall VS Code Extension unless -KeepExtension is passed
Write-Host "[3/3] Checking VS Code extension..." -ForegroundColor Cyan
if (-not $KeepExtension) {
    $ideCommands = @()
    $codeCmd = Get-Command "code" -ErrorAction SilentlyContinue
    if ($codeCmd) { $ideCommands += $codeCmd.Source }
    elseif (Test-Path "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd") { $ideCommands += "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd" }
    elseif (Test-Path "$env:ProgramFiles\Microsoft VS Code\bin\code.cmd") { $ideCommands += "$env:ProgramFiles\Microsoft VS Code\bin\code.cmd" }

    foreach ($cmd in $ideCommands) {
        try {
            & $cmd --uninstall-extension "nexora.banglascript-language-support" 2>$null | Out-Null
            Write-Host "[OK] Uninstalled BanglaScript VS Code extension." -ForegroundColor Green
        } catch {}
    }
}

Write-Host "`n========================================================" -ForegroundColor Green
Write-Host "   BanglaScript Uninstallation Complete.                " -ForegroundColor Green
Write-Host "========================================================" -ForegroundColor Green
Write-Host "Your personal source files and projects were NOT modified." -ForegroundColor White
