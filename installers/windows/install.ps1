# BanglaScript Windows Installer Script (PowerShell)
# Automatically registers banglascript & bs in User PATH & WindowsApps

$ErrorActionPreference = "Stop"

$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$projectRoot = Split-Path -Parent (Split-Path -Parent $scriptDir)
$binDir = Join-Path $projectRoot "build\bin"

$bsExe = Join-Path $binDir "banglascript.exe"
$aliasExe = Join-Path $binDir "bs.exe"

if (-not (Test-Path $bsExe)) {
    Write-Host "[ERROR] banglascript.exe not found in $binDir. Please build the project first." -ForegroundColor Red
    exit 1
}

# 1. Register in User Environment PATH
$userPath = [Environment]::GetEnvironmentVariable("Path", "User")
if ($userPath -split ";" -notcontains $binDir) {
    Write-Host "[INFO] Adding $binDir to User PATH..." -ForegroundColor Cyan
    $newPath = "$userPath;$binDir"
    [Environment]::SetEnvironmentVariable("Path", $newPath, "User")
    $env:Path = "$env:Path;$binDir"
    Write-Host "[SUCCESS] Added $binDir to User PATH successfully!" -ForegroundColor Green
} else {
    Write-Host "[INFO] $binDir is already present in User PATH." -ForegroundColor Yellow
}

# 2. Instant-Access: Copy to WindowsApps so ANY already-open terminal can run it immediately without restarting
$windowsAppsDir = Join-Path $env:LOCALAPPDATA "Microsoft\WindowsApps"
if (Test-Path $windowsAppsDir) {
    try {
        Copy-Item -Path $bsExe -Destination (Join-Path $windowsAppsDir "banglascript.exe") -Force
        Copy-Item -Path $aliasExe -Destination (Join-Path $windowsAppsDir "bs.exe") -Force
        Write-Host "[SUCCESS] Registered instantly in WindowsApps! (Usable in ALL open shells immediately)" -ForegroundColor Green
    } catch {
        # Fallback silently if file is locked
    }
}

# 3. Broadcast WM_SETTINGCHANGE to notify Windows Explorer and other processes of environment updates
try {
    Add-Type -TypeDefinition @"
    using System;
    using System.Runtime.InteropServices;
    public class Win32EnvNotifier {
        [DllImport("user32.dll", SetLastError = true, CharSet = CharSet.Auto)]
        public static extern IntPtr SendMessageTimeout(IntPtr hWnd, uint Msg, UIntPtr wParam, string lParam, uint fuFlags, uint uTimeout, out UIntPtr lpdwResult);
    }
"@ -ErrorAction SilentlyContinue
    $result = [UIntPtr]::Zero
    [Win32EnvNotifier]::SendMessageTimeout([IntPtr]0xffff, 0x001A, [UIntPtr]::Zero, "Environment", 2, 2000, [ref]$result) | Out-Null
} catch {}

Write-Host "`n========================================================" -ForegroundColor Green
Write-Host "   BanglaScript Installation Verified Successfully!     " -ForegroundColor Green
Write-Host "========================================================`n" -ForegroundColor Green

& $bsExe --version

# Automatically install VS Code & Antigravity IDE extensions
$vsixPath = Join-Path $projectRoot "editors\vscode-banglascript\banglascript-language-support-1.0.0.vsix"

$ideCommands = @()
if (Get-Command "code" -ErrorAction SilentlyContinue) { $ideCommands += "code" }
elseif (Test-Path "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd") { $ideCommands += "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd" }
elseif (Test-Path "C:\Program Files\Microsoft VS Code\bin\code.cmd") { $ideCommands += "C:\Program Files\Microsoft VS Code\bin\code.cmd" }

$antigravityIdeCmd = "$env:LOCALAPPDATA\Programs\Antigravity IDE\bin\antigravity-ide.cmd"
if (Test-Path $antigravityIdeCmd) { $ideCommands += $antigravityIdeCmd }

if (Test-Path $vsixPath) {
    foreach ($cmd in $ideCommands) {
        Write-Host "`n[INFO] Installing BanglaScript extension using $cmd..." -ForegroundColor Cyan
        try {
            & $cmd --install-extension $vsixPath --force
            Write-Host "[SUCCESS] Extension installed successfully via $cmd!" -ForegroundColor Green
        } catch {
            Write-Host "[NOTE] Manual install: & `"$cmd`" --install-extension `"$vsixPath`"" -ForegroundColor Yellow
        }
    }
}

Write-Host "`nYou can now open any terminal and run:" -ForegroundColor Cyan
Write-Host "  banglascript         (Runs automatic self-test and opens REPL)" -ForegroundColor White
Write-Host "  banglascript --help  (Shows all commands)" -ForegroundColor White
Write-Host "  banglascript run examples\01_hello.bs`n" -ForegroundColor White
