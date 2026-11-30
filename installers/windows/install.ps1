<#
.SYNOPSIS
    NEXORA BanglaScript — Windows Installer (User-Scope, Zero Admin Required)
.DESCRIPTION
    Detects Windows architecture, verifies compiler binaries and runtime DLL dependencies,
    installs BanglaScript to %LOCALAPPDATA%\Programs\BanglaScript, adds it to User PATH,
    installs the VS Code extension automatically, and runs verification checks.
#>
[CmdletBinding()]
param(
    [switch]$SkipVSCode,
    [switch]$Quiet
)

$ErrorActionPreference = "Stop"

Write-Host "========================================================" -ForegroundColor Cyan
Write-Host "   NEXORA BanglaScript — Windows Installer (v1.0.0)     " -ForegroundColor Cyan
Write-Host "========================================================`n" -ForegroundColor Cyan

# 1. Detect Windows Architecture
$arch = $env:PROCESSOR_ARCHITECTURE
if ($env:PROCESSOR_ARCHITEW6432) { $arch = $env:PROCESSOR_ARCHITEW6432 }
Write-Host "[1/8] System Architecture: Windows $arch" -ForegroundColor Gray
if ($arch -ne "AMD64" -and $arch -ne "ARM64") {
    Write-Host "[WARN] Detected architecture '$arch'. Binaries target 64-bit Windows (AMD64)." -ForegroundColor Yellow
}

# 2. Locate source binaries (supports both BanglaScript-Setup package and dev repository)
$ScriptDir = $PSScriptRoot
$RepoCandidateRoot = Split-Path -Parent (Split-Path -Parent $ScriptDir)

$CandidateBinDirs = @(
    (Join-Path $ScriptDir "bin"),
    (Join-Path $RepoCandidateRoot "release\BanglaScript-Setup\bin"),
    (Join-Path $RepoCandidateRoot "build-release\bin"),
    (Join-Path $RepoCandidateRoot "build-release\bin\Release"),
    (Join-Path $RepoCandidateRoot "build\bin"),
    (Join-Path $RepoCandidateRoot "build\bin\Release")
)

$SourceBinDir = $null
foreach ($dir in $CandidateBinDirs) {
    if (Test-Path (Join-Path $dir "banglascript.exe")) {
        $SourceBinDir = $dir
        break
    }
}

if (-not $SourceBinDir) {
    Write-Host "[ERROR] banglascript.exe could not be found." -ForegroundColor Red
    Write-Host "If running from source repository, build the release first with: .\build-release.ps1" -ForegroundColor Yellow
    exit 1
}

$SourceBsExe = Join-Path $SourceBinDir "banglascript.exe"
$SourceShortExe = Join-Path $SourceBinDir "bs.exe"
Write-Host "[2/8] Located compiler binaries: $SourceBinDir" -ForegroundColor Green

# 3. Verify Runtime DLL Dependencies via PE Import Inspection
Write-Host "[3/8] Verifying runtime DLL dependencies..." -ForegroundColor Cyan
Add-Type -TypeDefinition @"
using System;
using System.Collections.Generic;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;

public static class InstallerWinUtils {
    [DllImport("user32.dll", SetLastError = true, CharSet = CharSet.Auto)]
    public static extern IntPtr SendMessageTimeout(IntPtr hWnd, uint Msg, UIntPtr wParam, string lParam, uint fuFlags, uint uTimeout, out UIntPtr lpdwResult);

    public static List<string> GetImportedDlls(string path) {
        var dlls = new List<string>();
        byte[] data = File.ReadAllBytes(path);
        if (data.Length < 64 || BitConverter.ToUInt16(data, 0) != 0x5A4D) return dlls;
        int peOffset = BitConverter.ToInt32(data, 60);
        if (peOffset <= 0 || peOffset + 24 >= data.Length) return dlls;
        if (BitConverter.ToUInt32(data, peOffset) != 0x00004550) return dlls;

        ushort numSections = BitConverter.ToUInt16(data, peOffset + 6);
        ushort optHeaderSize = BitConverter.ToUInt16(data, peOffset + 20);
        int optOffset = peOffset + 24;
        ushort magic = BitConverter.ToUInt16(data, optOffset);
        int dataDirOffset = (magic == 0x20b) ? optOffset + 112 : optOffset + 96;
        uint importRva = BitConverter.ToUInt32(data, dataDirOffset + 8);
        if (importRva == 0) return dlls;

        int secOffset = optOffset + optHeaderSize;
        Func<uint, int> rvaToOffset = (uint rva) => {
            for (int i = 0; i < numSections; i++) {
                int s = secOffset + i * 40;
                uint va = BitConverter.ToUInt32(data, s + 12);
                uint vs = BitConverter.ToUInt32(data, s + 8);
                uint rawSize = BitConverter.ToUInt32(data, s + 16);
                uint rawPtr = BitConverter.ToUInt32(data, s + 20);
                uint span = Math.Max(vs, rawSize);
                if (rva >= va && rva < va + span) return (int)(rawPtr + (rva - va));
            }
            return -1;
        };

        int descOffset = rvaToOffset(importRva);
        if (descOffset < 0) return dlls;
        while (descOffset + 20 <= data.Length) {
            uint nameRva = BitConverter.ToUInt32(data, descOffset + 12);
            if (nameRva == 0) break;
            int nameOff = rvaToOffset(nameRva);
            if (nameOff >= 0 && nameOff < data.Length) {
                int end = nameOff;
                while (end < data.Length && data[end] != 0) end++;
                dlls.Add(Encoding.ASCII.GetString(data, nameOff, end - nameOff));
            }
            descOffset += 20;
        }
        return dlls;
    }
}
"@ -ErrorAction SilentlyContinue

$systemDlls = @(
    "kernel32.dll", "user32.dll", "gdi32.dll", "advapi32.dll", "shell32.dll",
    "ole32.dll", "oleaut32.dll", "uuid.dll", "comdlg32.dll", "winspool.drv",
    "ucrtbase.dll", "msvcrt.dll", "ws2_32.dll", "bcrypt.dll", "crypt32.dll",
    "shlwapi.dll", "ntdll.dll", "version.dll", "psapi.dll"
)

$imported = [InstallerWinUtils]::GetImportedDlls($SourceBsExe)
$missingDlls = @()
foreach ($dll in $imported) {
    $lower = $dll.ToLowerInvariant()
    if ($lower.StartsWith("api-ms-win-") -or $lower.StartsWith("ext-ms-win-") -or ($systemDlls -contains $lower)) {
        continue
    }
    if (-not (Test-Path (Join-Path $SourceBinDir $dll))) {
        $missingDlls += $dll
    }
}

if ($missingDlls.Count -gt 0) {
    Write-Host "[ERROR] Missing required runtime DLL(s) next to banglascript.exe: $($missingDlls -join ', ')" -ForegroundColor Red
    Write-Host "Rebuild with static linking or bundle these DLLs into $SourceBinDir." -ForegroundColor Yellow
    exit 1
}
Write-Host "[OK] All runtime dependencies verified." -ForegroundColor Green

# 4. Install to Stable User Directory: %LOCALAPPDATA%\Programs\BanglaScript
$InstallDir = Join-Path $env:LOCALAPPDATA "Programs\BanglaScript"
Write-Host "[4/8] Installing BanglaScript into: $InstallDir" -ForegroundColor Cyan
New-Item -ItemType Directory -Path $InstallDir -Force | Out-Null

Copy-Item $SourceBsExe (Join-Path $InstallDir "banglascript.exe") -Force
if (Test-Path $SourceShortExe) {
    Copy-Item $SourceShortExe (Join-Path $InstallDir "bs.exe") -Force
} else {
    Copy-Item $SourceBsExe (Join-Path $InstallDir "bs.exe") -Force
}

# Copy any bundled DLLs if present
Get-ChildItem -Path $SourceBinDir -Filter "*.dll" -ErrorAction SilentlyContinue | ForEach-Object {
    Copy-Item $_.FullName (Join-Path $InstallDir $_.Name) -Force
}

# Copy examples, IDE, and uninstaller scripts so installation is self-contained
$CandidateExamples = @(
    (Join-Path $ScriptDir "examples"),
    (Join-Path $RepoCandidateRoot "examples")
) | Where-Object { Test-Path $_ } | Select-Object -First 1

if ($CandidateExamples) {
    $DestExamples = Join-Path $InstallDir "examples"
    New-Item -ItemType Directory -Path $DestExamples -Force | Out-Null
    Copy-Item (Join-Path $CandidateExamples "*") $DestExamples -Recurse -Force
    if (-not (Test-Path (Join-Path $DestExamples "hello.bs")) -and (Test-Path (Join-Path $DestExamples "01_hello.bs"))) {
        Copy-Item (Join-Path $DestExamples "01_hello.bs") (Join-Path $DestExamples "hello.bs") -Force
    }
}

$CandidateIde = @(
    (Join-Path $ScriptDir "ide\nexora_ide.py"),
    (Join-Path $RepoCandidateRoot "ide\nexora_ide.py")
) | Where-Object { Test-Path $_ } | Select-Object -First 1

if ($CandidateIde) {
    $DestIdeDir = Join-Path $InstallDir "ide"
    New-Item -ItemType Directory -Path $DestIdeDir -Force | Out-Null
    Copy-Item $CandidateIde (Join-Path $DestIdeDir "nexora_ide.py") -Force
}

Copy-Item (Join-Path $ScriptDir "uninstall.ps1") (Join-Path $InstallDir "uninstall.ps1") -Force
if (Test-Path (Join-Path $ScriptDir "uninstall.bat")) {
    Copy-Item (Join-Path $ScriptDir "uninstall.bat") (Join-Path $InstallDir "uninstall.bat") -Force
}

# Clean up any legacy shadowed binaries in WindowsApps if previously placed there
$WindowsAppsDir = Join-Path $env:LOCALAPPDATA "Microsoft\WindowsApps"
foreach ($legacyExe in @("banglascript.exe", "bs.exe")) {
    $legacyPath = Join-Path $WindowsAppsDir $legacyExe
    if (Test-Path $legacyPath) {
        try { Remove-Item $legacyPath -Force -ErrorAction SilentlyContinue } catch {}
    }
}

# 5. Update User PATH cleanly (No Administrator privileges required)
Write-Host "[5/8] Registering BanglaScript in User PATH..." -ForegroundColor Cyan
$rawUserPath = [Environment]::GetEnvironmentVariable("Path", "User")
if (-not $rawUserPath) { $rawUserPath = "" }
$entries = @($rawUserPath -split ";" | ForEach-Object { $_.Trim() } | Where-Object { $_ -ne "" })
$normalizedInstall = $InstallDir.TrimEnd("\").ToLowerInvariant()

$filteredEntries = @()
$alreadyInPath = $false
foreach ($entry in $entries) {
    if ($entry.TrimEnd("\").ToLowerInvariant() -eq $normalizedInstall) {
        $alreadyInPath = $true
        continue
    }
    $filteredEntries += $entry
}

# Prepend InstallDir so the official user install takes precedence over older builds
$newEntries = @($InstallDir) + $filteredEntries
$updatedPath = ($newEntries -join ";")
if (-not $alreadyInPath -or ($entries.Count -gt 0 -and $entries[0].TrimEnd("\").ToLowerInvariant() -ne $normalizedInstall)) {
    [Environment]::SetEnvironmentVariable("Path", $updatedPath, "User")
    Write-Host "[OK] Registered $InstallDir in User PATH." -ForegroundColor Green
} else {
    Write-Host "[OK] $InstallDir is already registered in User PATH." -ForegroundColor Green
}

if (($env:Path -split ";" | ForEach-Object { $_.Trim().TrimEnd("\").ToLowerInvariant() }) -notcontains $normalizedInstall) {
    $env:Path = "$InstallDir;$env:Path"
}

# Broadcast WM_SETTINGCHANGE so new Explorer / Terminal processes inherit updated PATH
try {
    $result = [UIntPtr]::Zero
    [InstallerWinUtils]::SendMessageTimeout([IntPtr]0xffff, 0x001A, [UIntPtr]::Zero, "Environment", 2, 2000, [ref]$result) | Out-Null
} catch {}

# 6. Install & Verify VS Code Extension
Write-Host "[6/8] Checking Visual Studio Code extension installation..." -ForegroundColor Cyan
$VsixCandidates = @(
    (Join-Path $ScriptDir "vsix\banglascript-language-support-1.0.0.vsix"),
    (Join-Path $ScriptDir "banglascript-language-support-1.0.0.vsix"),
    (Join-Path $RepoCandidateRoot "editors\vscode-banglascript\banglascript-language-support-1.0.0.vsix")
)
$VsixPath = $VsixCandidates | Where-Object { Test-Path $_ } | Select-Object -First 1

if (-not $SkipVSCode -and $VsixPath) {
    $ideCommands = @()
    $codeCmd = Get-Command "code" -ErrorAction SilentlyContinue
    if ($codeCmd) { $ideCommands += $codeCmd.Source }
    elseif (Test-Path "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd") { $ideCommands += "$env:LOCALAPPDATA\Programs\Microsoft VS Code\bin\code.cmd" }
    elseif (Test-Path "$env:ProgramFiles\Microsoft VS Code\bin\code.cmd") { $ideCommands += "$env:ProgramFiles\Microsoft VS Code\bin\code.cmd" }

    $agCmd = "$env:LOCALAPPDATA\Programs\Antigravity IDE\bin\antigravity-ide.cmd"
    if (Test-Path $agCmd) { $ideCommands += $agCmd }

    if ($ideCommands.Count -eq 0) {
        Write-Host "[INFO] VS Code CLI not detected. You can install the extension manually later from:" -ForegroundColor Yellow
        Write-Host "       $VsixPath" -ForegroundColor Gray
    } else {
        foreach ($cmd in $ideCommands) {
            Write-Host "[INFO] Installing BanglaScript VS Code extension via $cmd..." -ForegroundColor Gray
            try {
                & $cmd --install-extension $VsixPath --force | Out-Null
                Write-Host "[OK] Extension installed successfully via $(Split-Path -Leaf $cmd)." -ForegroundColor Green
            } catch {
                Write-Host "[WARN] Could not auto-install via $cmd. Manual command: `"$cmd`" --install-extension `"$VsixPath`"" -ForegroundColor Yellow
            }
        }
    }

    # Check VS Code User settings.json for stale hardcoded executablePath that no longer exists
    $vscodeSettingsPath = Join-Path $env:APPDATA "Code\User\settings.json"
    if (Test-Path $vscodeSettingsPath) {
        try {
            $rawSettings = Get-Content $vscodeSettingsPath -Raw
            $jsonObj = $rawSettings | ConvertFrom-Json -ErrorAction Stop
            if ($null -ne $jsonObj.'banglascript.executablePath') {
                $configuredExe = [string]$jsonObj.'banglascript.executablePath'
                if ($configuredExe -and $configuredExe -ne "banglascript" -and $configuredExe -ne "bs" -and -not (Test-Path $configuredExe)) {
                    Write-Host "[INFO] Updating stale VS Code banglascript.executablePath setting to auto-discovery..." -ForegroundColor Yellow
                    $jsonObj.PSObject.Properties.Remove('banglascript.executablePath')
                    $jsonObj | ConvertTo-Json -Depth 16 | Set-Content -Path $vscodeSettingsPath -Encoding UTF8
                }
            }
        } catch {
            # Do not modify settings.json if it contains JSONC comments or custom formatting
        }
    }
}

# 7. Verify Installation via Doctor & Test Execution
Write-Host "`n[7/8] Running installation health check ('banglascript doctor')..." -ForegroundColor Cyan
$InstalledExe = Join-Path $InstallDir "banglascript.exe"
& $InstalledExe doctor
if ($LASTEXITCODE -ne 0) {
    Write-Host "[ERROR] Post-install doctor check failed!" -ForegroundColor Red
    exit 1
}

Write-Host "`n[8/8] Verifying execution from outside installation directory..." -ForegroundColor Cyan
$TestSample = Join-Path $InstallDir "examples\hello.bs"
if (Test-Path $TestSample) {
    $tempWorkDir = Join-Path $env:TEMP "banglascript_install_verify"
    New-Item -ItemType Directory -Path $tempWorkDir -Force | Out-Null
    Push-Location $tempWorkDir
    try {
        & $InstalledExe run $TestSample
        if ($LASTEXITCODE -ne 0) { throw "Sample execution failed." }
    } finally {
        Pop-Location
        Remove-Item -Recurse -Force $tempWorkDir -ErrorAction SilentlyContinue
    }
}

Write-Host "`n========================================================" -ForegroundColor Green
Write-Host "   BanglaScript Installed Successfully!                 " -ForegroundColor Green
Write-Host "========================================================" -ForegroundColor Green
Write-Host "Install Folder: $InstallDir" -ForegroundColor White
Write-Host "`nOpen a NEW PowerShell or Command Prompt anywhere and run:" -ForegroundColor Cyan
Write-Host "  banglascript doctor" -ForegroundColor White
Write-Host "  banglascript run hello.bs`n" -ForegroundColor White
