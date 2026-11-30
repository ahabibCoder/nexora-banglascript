<#
.SYNOPSIS
    NEXORA BanglaScript — Release Packager (Windows)
.DESCRIPTION
    Packages release/BanglaScript-Setup/, release/BanglaScript-Portable.zip,
    banglascript-language-support-1.0.0.vsix, and SHA256SUMS.txt.
#>
[CmdletBinding()]
param(
    [switch]$SkipBuild
)

$ErrorActionPreference = "Stop"

$ProjectRoot = $PSScriptRoot
$BuildReleaseScript = Join-Path $ProjectRoot "build-release.ps1"
$BuildDir = Join-Path $ProjectRoot "build-release"
$ReleaseDir = Join-Path $ProjectRoot "release"

if (-not $SkipBuild) {
    & $BuildReleaseScript
    if ($LASTEXITCODE -ne 0) { throw "build-release.ps1 failed." }
}

# Locate compiled Release binaries
$BinSrc = Join-Path $BuildDir "bin"
if (-not (Test-Path (Join-Path $BinSrc "banglascript.exe"))) {
    $RelSub = Join-Path $BinSrc "Release"
    if (Test-Path (Join-Path $RelSub "banglascript.exe")) {
        $BinSrc = $RelSub
    } else {
        throw "Release binaries not found in $BuildDir. Run .\build-release.ps1 first."
    }
}

$VsixSrc = Join-Path $ProjectRoot "editors\vscode-banglascript\banglascript-language-support-1.0.0.vsix"
if (-not (Test-Path $VsixSrc)) {
    throw "VS Code VSIX package not found at $VsixSrc."
}

Write-Host "`n========================================================" -ForegroundColor Cyan
Write-Host "   Packaging NEXORA BanglaScript Release Artifacts      " -ForegroundColor Cyan
Write-Host "========================================================`n" -ForegroundColor Cyan

if (Test-Path $ReleaseDir) {
    Remove-Item -Recurse -Force $ReleaseDir
}
New-Item -ItemType Directory -Path $ReleaseDir | Out-Null

# Helper to populate standardized example structure (hello.bs, fibonacci.bs, algorithms/)
function Copy-BanglaScriptExamples($TargetExamplesDir) {
    $algDir = Join-Path $TargetExamplesDir "algorithms"
    New-Item -ItemType Directory -Path $TargetExamplesDir -Force | Out-Null
    New-Item -ItemType Directory -Path $algDir -Force | Out-Null

    $srcExamples = Join-Path $ProjectRoot "examples"
    Copy-Item (Join-Path $srcExamples "01_hello.bs") (Join-Path $TargetExamplesDir "hello.bs") -Force

    # Standalone clean Fibonacci example
    $fibCode = @"
// fibonacci.bs - Recursive Fibonacci Sequence in BanglaScript

kaj fibonacci(sonkha n) {
    jodi (n <= 0) {
        ferot 0;
    }
    jodi (n == 1) {
        ferot 1;
    }
    ferot fibonacci(n - 1) + fibonacci(n - 2);
}

dekhao("Fibonacci Sequence (first 10 terms):");
ghuriye (dhoro i = 0; i < 10; i = i + 1) {
    dekhao("fib(", i, ") =", fibonacci(i));
}
"@
    [System.IO.File]::WriteAllText((Join-Path $TargetExamplesDir "fibonacci.bs"), $fibCode, [System.Text.UTF8Encoding]::new($false))

    # Copy additional algorithm & feature examples into algorithms/
    Get-ChildItem -Path $srcExamples -Filter "*.bs" | ForEach-Object {
        Copy-Item $_.FullName (Join-Path $algDir $_.Name) -Force
    }
}

function Copy-BinariesAndRuntime($TargetBinDir, [switch]$IncludeDllSubdirNote) {
    New-Item -ItemType Directory -Path $TargetBinDir -Force | Out-Null
    Copy-Item (Join-Path $BinSrc "banglascript.exe") (Join-Path $TargetBinDir "banglascript.exe") -Force
    Copy-Item (Join-Path $BinSrc "bs.exe") (Join-Path $TargetBinDir "bs.exe") -Force

    $dlls = Get-ChildItem -Path $BinSrc -Filter "*.dll" -ErrorAction SilentlyContinue
    if ($IncludeDllSubdirNote) {
        $dllNoteDir = Join-Path $TargetBinDir "required-runtime-dlls"
        New-Item -ItemType Directory -Path $dllNoteDir -Force | Out-Null
        if ($dlls -and $dlls.Count -gt 0) {
            foreach ($dll in $dlls) {
                Copy-Item $dll.FullName (Join-Path $TargetBinDir $dll.Name) -Force
                Copy-Item $dll.FullName (Join-Path $dllNoteDir $dll.Name) -Force
            }
        } else {
            $note = "banglascript.exe and bs.exe are statically linked against the C++ and MinGW runtime.`r`nNo external compiler DLLs are required on Windows 10/11 (x64).`r`n"
            [System.IO.File]::WriteAllText((Join-Path $dllNoteDir "README.txt"), $note, [System.Text.UTF8Encoding]::new($false))
        }
    } elseif ($dlls -and $dlls.Count -gt 0) {
        foreach ($dll in $dlls) {
            Copy-Item $dll.FullName (Join-Path $TargetBinDir $dll.Name) -Force
        }
    }
}

# 1. Create BanglaScript-Setup package
Write-Host "[1/4] Creating BanglaScript-Setup installer package..." -ForegroundColor Cyan
$SetupDir = Join-Path $ReleaseDir "BanglaScript-Setup"
Copy-BinariesAndRuntime (Join-Path $SetupDir "bin")
Copy-BanglaScriptExamples (Join-Path $SetupDir "examples")

$SetupVsixDir = Join-Path $SetupDir "vsix"
New-Item -ItemType Directory -Path $SetupVsixDir -Force | Out-Null
Copy-Item $VsixSrc (Join-Path $SetupVsixDir "banglascript-language-support-1.0.0.vsix") -Force

$SetupIdeDir = Join-Path $SetupDir "ide"
New-Item -ItemType Directory -Path $SetupIdeDir -Force | Out-Null
Copy-Item (Join-Path $ProjectRoot "ide\nexora_ide.py") (Join-Path $SetupIdeDir "nexora_ide.py") -Force

Copy-Item (Join-Path $ProjectRoot "installers\windows\install.ps1") (Join-Path $SetupDir "install.ps1") -Force
Copy-Item (Join-Path $ProjectRoot "installers\windows\install.bat") (Join-Path $SetupDir "install.bat") -Force
Copy-Item (Join-Path $ProjectRoot "installers\windows\uninstall.ps1") (Join-Path $SetupDir "uninstall.ps1") -Force
Copy-Item (Join-Path $ProjectRoot "installers\windows\uninstall.bat") (Join-Path $SetupDir "uninstall.bat") -Force

$setupReadme = @"
====================================================================
  NEXORA BanglaScript v1.0.0 — Windows Setup Package
====================================================================

QUICK INSTALLATION (No Admin Rights Required)
---------------------------------------------
1. Double-click install.bat
   (OR in PowerShell: .\install.ps1)

This installs BanglaScript to:
  %LOCALAPPDATA%\Programs\BanglaScript

And automatically:
  - Adds BanglaScript to your User PATH
  - Installs the VS Code extension (if VS Code is installed)
  - Verifies runtime execution via 'banglascript doctor'

AFTER INSTALLATION
------------------
Open a NEW PowerShell or Command Prompt anywhere on your PC and run:
  banglascript doctor
  banglascript run examples\hello.bs

Or open any .bs file in VS Code and click the Run button!

UNINSTALLATION
--------------
Double-click uninstall.bat or run:
  powershell -ExecutionPolicy Bypass -File .\uninstall.ps1
"@
[System.IO.File]::WriteAllText((Join-Path $SetupDir "README.txt"), $setupReadme, [System.Text.UTF8Encoding]::new($false))

# 2. Create BanglaScript-Portable package & ZIP
Write-Host "[2/4] Creating BanglaScript-Portable distribution & ZIP..." -ForegroundColor Cyan
$PortableStageParent = Join-Path $ReleaseDir "_staging"
$PortableDir = Join-Path $PortableStageParent "BanglaScript-Portable"
Copy-BinariesAndRuntime (Join-Path $PortableDir "bin") -IncludeDllSubdirNote
Copy-BanglaScriptExamples (Join-Path $PortableDir "examples")

$portableCmd = @"
@echo off
setlocal
set "BS_BIN=%~dp0bin\banglascript.exe"

if "%~1"=="" (
    echo ========================================================
    echo   NEXORA BanglaScript Portable Edition v1.0.0
    echo ========================================================
    echo Running quick demonstration: examples\hello.bs
    echo.
    "%BS_BIN%" run "%~dp0examples\hello.bs"
    echo.
    echo Launching interactive REPL... (Type '.exit' to quit^)
    "%BS_BIN%" repl
    goto :eof
)

if exist "%~1" (
    set "ARG1=%~1"
    if /i "%ARG1:~-3%"==".bs" (
        "%BS_BIN%" run "%~1"
        goto :eof
    )
)

"%BS_BIN%" %*
"@
[System.IO.File]::WriteAllText((Join-Path $PortableDir "run-banglascript.cmd"), $portableCmd, [System.Text.UTF8Encoding]::new($false))

$portableReadme = @"
====================================================================
  NEXORA BanglaScript v1.0.0 — Portable Windows Distribution
====================================================================

NO INSTALLATION OR COMPILER TOOLCHAIN REQUIRED!
Extract this folder anywhere on any Windows 10/11 (x64) PC.

QUICK START (PowerShell or CMD inside BanglaScript-Portable\)
-------------------------------------------------------------
1. Run Hello World:
   .\bin\banglascript.exe run .\examples\hello.bs

2. Run Fibonacci Example:
   .\bin\banglascript.exe run .\examples\fibonacci.bs

3. Run Environment Check:
   .\bin\banglascript.exe doctor

4. Quick Launcher:
   Double-click run-banglascript.cmd (or drag & drop a .bs file onto it)
   Or via CLI: run-banglascript.cmd run examples\hello.bs

5. Using with VS Code (Zero Config):
   Install banglascript-language-support-1.0.0.vsix in VS Code.
   Open any .bs file inside BanglaScript-Portable\ (such as examples\hello.bs)
   and press Run — the extension automatically discovers .\bin\banglascript.exe!
"@
[System.IO.File]::WriteAllText((Join-Path $PortableDir "README.txt"), $portableReadme, [System.Text.UTF8Encoding]::new($false))

$PortableZip = Join-Path $ReleaseDir "BanglaScript-Portable.zip"
Compress-Archive -Path $PortableDir -DestinationPath $PortableZip -CompressionLevel Optimal -Force
Remove-Item -Recurse -Force $PortableStageParent

# 3. Copy standalone VSIX into release/
Write-Host "[3/4] Copying standalone VS Code VSIX into release/..." -ForegroundColor Cyan
$ReleaseVsix = Join-Path $ReleaseDir "banglascript-language-support-1.0.0.vsix"
Copy-Item $VsixSrc $ReleaseVsix -Force

# 4. Generate SHA256SUMS.txt
Write-Host "[4/4] Generating SHA256SUMS.txt..." -ForegroundColor Cyan
$hashTargets = @(
    @{ Rel = "BanglaScript-Portable.zip"; Path = $PortableZip },
    @{ Rel = "banglascript-language-support-1.0.0.vsix"; Path = $ReleaseVsix },
    @{ Rel = "BanglaScript-Setup/bin/banglascript.exe"; Path = (Join-Path $SetupDir "bin\banglascript.exe") },
    @{ Rel = "BanglaScript-Setup/bin/bs.exe"; Path = (Join-Path $SetupDir "bin\bs.exe") }
)

$sumLines = foreach ($item in $hashTargets) {
    $h = (Get-FileHash -Path $item.Path -Algorithm SHA256).Hash.ToLowerInvariant()
    "$h  $($item.Rel)"
}
[System.IO.File]::WriteAllText((Join-Path $ReleaseDir "SHA256SUMS.txt"), ($sumLines -join "`r`n") + "`r`n", [System.Text.UTF8Encoding]::new($false))

Write-Host "`n========================================================" -ForegroundColor Green
Write-Host "   Release Packaging Completed Successfully!            " -ForegroundColor Green
Write-Host "========================================================" -ForegroundColor Green
Get-ChildItem -Path $ReleaseDir | Format-Table Name, Length, LastWriteTime
