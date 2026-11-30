<#
.SYNOPSIS
    NEXORA BanglaScript — Reproducible Release Build Script (Windows)
.DESCRIPTION
    Detects a consistent MinGW/GCC/LLVM-MinGW UCRT64 (or MSVC fallback) toolchain,
    builds a static Release binary, runs automated tests, verifies DLL dependencies,
    and packages the VS Code extension VSIX.
#>
[CmdletBinding()]
param(
    [switch]$Clean,
    [switch]$SkipVSIX
)

$ErrorActionPreference = "Stop"

$ProjectRoot = $PSScriptRoot
$BuildDir = Join-Path $ProjectRoot "build-release"

Write-Host "========================================================" -ForegroundColor Cyan
Write-Host "   NEXORA BanglaScript — Release Build Pipeline         " -ForegroundColor Cyan
Write-Host "========================================================`n" -ForegroundColor Cyan

# 1. Detect consistent C/C++ toolchain without mixing toolchains
$ToolchainName = ""
$Generator = ""
$CCompiler = ""
$CXXCompiler = ""
$MakeProgram = ""
$ToolchainBinDir = ""

function Test-DirTool($Dir, $ExeName) {
    if (-not $Dir) { return $null }
    $p = Join-Path $Dir $ExeName
    if (Test-Path $p) { return $p }
    return $null
}

# Candidate 1: MSYS2 UCRT64 GCC (preferred when installed)
if (Test-Path "C:\msys64\ucrt64\bin\g++.exe") {
    $dir = "C:\msys64\ucrt64\bin"
    $gcc = Test-DirTool $dir "gcc.exe"
    $gxx = Test-DirTool $dir "g++.exe"
    $ninja = Test-DirTool $dir "ninja.exe"
    $mingwMake = Test-DirTool $dir "mingw32-make.exe"
    if ($gcc -and $gxx -and ($ninja -or $mingwMake)) {
        $ToolchainName = "MSYS2 UCRT64 GCC"
        $ToolchainBinDir = $dir
        $CCompiler = $gcc
        $CXXCompiler = $gxx
        if ($ninja) { $Generator = "Ninja"; $MakeProgram = $ninja }
        else { $Generator = "MinGW Makefiles"; $MakeProgram = $mingwMake }
    }
}

# Candidate 2: Consistent GCC/Clang MinGW in PATH (UCRT64 / WinLibs / LLVM-MinGW)
if (-not $ToolchainName) {
    $gxxCmd = Get-Command "g++.exe" -ErrorAction SilentlyContinue
    if ($gxxCmd) {
        $dir = Split-Path -Parent $gxxCmd.Source
        $verText = (& $gxxCmd.Source --version 2>$null | Out-String)
        $gcc = Test-DirTool $dir "gcc.exe"
        $clang = Test-DirTool $dir "clang.exe"
        $clangxx = Test-DirTool $dir "clang++.exe"
        $ninja = Test-DirTool $dir "ninja.exe"
        if (-not $ninja) {
            $nCmd = Get-Command "ninja.exe" -ErrorAction SilentlyContinue
            if ($nCmd) { $ninja = $nCmd.Source }
        }
        $mingwMake = Test-DirTool $dir "mingw32-make.exe"
        if (-not $mingwMake) {
            $mCmd = Get-Command "mingw32-make.exe" -ErrorAction SilentlyContinue
            if ($mCmd) { $mingwMake = $mCmd.Source }
        }

        if ($verText -match "clang" -and $clang -and $clangxx -and ($ninja -or $mingwMake)) {
            $ToolchainName = "MinGW UCRT Clang"
            $ToolchainBinDir = $dir
            $CCompiler = $clang
            $CXXCompiler = $clangxx
        } elseif ($gcc -and ($ninja -or $mingwMake)) {
            $ToolchainName = "MinGW GCC"
            $ToolchainBinDir = $dir
            $CCompiler = $gcc
            $CXXCompiler = $gxxCmd.Source
        }

        if ($ToolchainName) {
            if ($ninja) { $Generator = "Ninja"; $MakeProgram = $ninja }
            else { $Generator = "MinGW Makefiles"; $MakeProgram = $mingwMake }
        }
    }
}

# Candidate 3: LLVM-MinGW Clang in PATH if g++ was not found
if (-not $ToolchainName) {
    $clangxxCmd = Get-Command "clang++.exe" -ErrorAction SilentlyContinue
    if ($clangxxCmd) {
        $dir = Split-Path -Parent $clangxxCmd.Source
        $clang = Test-DirTool $dir "clang.exe"
        $ninja = (Get-Command "ninja.exe" -ErrorAction SilentlyContinue).Source
        $mingwMake = Test-DirTool $dir "mingw32-make.exe"
        if (-not $mingwMake) { $mingwMake = (Get-Command "mingw32-make.exe" -ErrorAction SilentlyContinue).Source }
        if ($clang -and ($ninja -or $mingwMake)) {
            $ToolchainName = "LLVM-MinGW Clang"
            $ToolchainBinDir = $dir
            $CCompiler = $clang
            $CXXCompiler = $clangxxCmd.Source
            if ($ninja) { $Generator = "Ninja"; $MakeProgram = $ninja }
            else { $Generator = "MinGW Makefiles"; $MakeProgram = $mingwMake }
        }
    }
}

$cmakeCmd = Get-Command "cmake.exe" -ErrorAction SilentlyContinue
if (-not $cmakeCmd) {
    Write-Host "[ERROR] CMake was not found in PATH." -ForegroundColor Red
    exit 1
}

if ($Clean -and (Test-Path $BuildDir)) {
    Write-Host "[INFO] Cleaning previous release build directory..." -ForegroundColor Yellow
    Remove-Item -Recurse -Force $BuildDir
}

Write-Host "[INFO] CMake:     $($cmakeCmd.Source)" -ForegroundColor Gray
if ($ToolchainName) {
    Write-Host "[INFO] Toolchain: $ToolchainName ($Generator)" -ForegroundColor Cyan
    Write-Host "[INFO] C:         $CCompiler" -ForegroundColor Gray
    Write-Host "[INFO] C++:       $CXXCompiler" -ForegroundColor Gray
} else {
    Write-Host "[INFO] Toolchain: Default CMake generator (MSVC fallback)" -ForegroundColor Yellow
}

# Prepend toolchain bin dir so make/windres/strip resolve from the exact same toolchain
$origPath = $env:Path
if ($ToolchainBinDir) {
    $env:Path = "$ToolchainBinDir;$env:Path"
}

try {
    # 2. Configure CMake Release Build
    Write-Host "`n[STEP 1/5] Configuring Release build..." -ForegroundColor Cyan
    $cmakeArgs = @("-B", $BuildDir, "-S", $ProjectRoot, "-DCMAKE_BUILD_TYPE=Release")
    if ($ToolchainName) {
        $cmakeArgs += @("-G", $Generator, "-DCMAKE_C_COMPILER=$CCompiler", "-DCMAKE_CXX_COMPILER=$CXXCompiler")
        if ($MakeProgram) {
            $cmakeArgs += "-DCMAKE_MAKE_PROGRAM=$MakeProgram"
        }
    }

    & cmake @cmakeArgs
    if ($LASTEXITCODE -ne 0) { throw "CMake configure failed." }

    # 3. Compile Release Targets
    Write-Host "`n[STEP 2/5] Compiling Release targets (banglascript, bs, banglascript_tests)..." -ForegroundColor Cyan
    $jobs = [Environment]::ProcessorCount
    & cmake --build $BuildDir --config Release --parallel $jobs --target banglascript bs banglascript_tests
    if ($LASTEXITCODE -ne 0) { throw "Release build failed." }

    # Locate built binaries (handles single-config and MSVC multi-config generators)
    $BinOutDir = Join-Path $BuildDir "bin"
    if (-not (Test-Path (Join-Path $BinOutDir "banglascript.exe"))) {
        $ReleaseSub = Join-Path $BinOutDir "Release"
        if (Test-Path (Join-Path $ReleaseSub "banglascript.exe")) {
            $BinOutDir = $ReleaseSub
        } else {
            throw "Compiled banglascript.exe was not found in $BinOutDir."
        }
    }

    # Optional symbol stripping for MinGW release binaries
    $stripExe = $null
    if ($ToolchainBinDir) {
        $stripExe = Test-DirTool $ToolchainBinDir "llvm-strip.exe"
        if (-not $stripExe) { $stripExe = Test-DirTool $ToolchainBinDir "strip.exe" }
    }
    if ($stripExe) {
        Write-Host "[INFO] Stripping debug symbols with $(Split-Path -Leaf $stripExe)..." -ForegroundColor Gray
        & $stripExe (Join-Path $BinOutDir "banglascript.exe")
        & $stripExe (Join-Path $BinOutDir "bs.exe")
    }

    # 4. Run Automated Tests
    Write-Host "`n[STEP 3/5] Running automated compiler & VM test suite..." -ForegroundColor Cyan
    & (Join-Path $BinOutDir "banglascript_tests.exe")
    if ($LASTEXITCODE -ne 0) { throw "Automated tests failed!" }

    # 5. Inspect PE DLL dependencies & bundle any external MinGW runtime DLLs
    Write-Host "`n[STEP 4/5] Verifying runtime DLL dependencies..." -ForegroundColor Cyan
    Add-Type -TypeDefinition @"
    using System;
    using System.Collections.Generic;
    using System.IO;
    using System.Text;

    public static class PeImportReader {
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
            uint importRva = BitConverter.ToUInt32(data, dataDirOffset + 8); // IMAGE_DIRECTORY_ENTRY_IMPORT = 1 -> +8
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
                    if (rva >= va && rva < va + span) {
                        return (int)(rawPtr + (rva - va));
                    }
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

    $exeTarget = Join-Path $BinOutDir "banglascript.exe"
    $importedDlls = [PeImportReader]::GetImportedDlls($exeTarget)
    $externalDlls = @()
    foreach ($dll in $importedDlls) {
        $lower = $dll.ToLowerInvariant()
        if ($lower.StartsWith("api-ms-win-") -or $lower.StartsWith("ext-ms-win-") -or ($systemDlls -contains $lower)) {
            continue
        }
        $externalDlls += $dll
        if ($ToolchainBinDir -and (Test-Path (Join-Path $ToolchainBinDir $dll))) {
            Copy-Item (Join-Path $ToolchainBinDir $dll) (Join-Path $BinOutDir $dll) -Force
            Write-Host "[INFO] Bundled runtime DLL: $dll" -ForegroundColor Yellow
        } elseif (-not (Test-Path (Join-Path $BinOutDir $dll))) {
            Write-Host "[WARN] External DLL dependency '$dll' detected; check if required on target PC." -ForegroundColor Yellow
        }
    }

    if ($externalDlls.Count -eq 0) {
        Write-Host "[OK] Binary is statically linked (zero external compiler runtime DLLs needed)." -ForegroundColor Green
    } else {
        Write-Host "[OK] Verified $($externalDlls.Count) external runtime DLL(s)." -ForegroundColor Green
    }

    # 6. Build VS Code Extension VSIX
    if (-not $SkipVSIX) {
        Write-Host "`n[STEP 5/5] Building & packaging VS Code extension VSIX..." -ForegroundColor Cyan
        $extDir = Join-Path $ProjectRoot "editors\vscode-banglascript"
        $npmCmd = Get-Command "npm" -ErrorAction SilentlyContinue
        if (-not $npmCmd) {
            Write-Host "[WARN] npm not found; skipping VSIX rebuild. Existing VSIX will be used if present." -ForegroundColor Yellow
        } else {
            Push-Location $extDir
            try {
                if (-not (Test-Path (Join-Path $extDir "node_modules"))) {
                    & npm install
                    if ($LASTEXITCODE -ne 0) { throw "npm install failed in $extDir" }
                }
                & npm run package
                if ($LASTEXITCODE -ne 0) { throw "VSIX packaging failed" }
            } finally {
                Pop-Location
            }
        }
    }

    Write-Host "`n========================================================" -ForegroundColor Green
    Write-Host "   Release Build Completed Successfully!                " -ForegroundColor Green
    Write-Host "========================================================" -ForegroundColor Green
    Write-Host "Binaries output: $BinOutDir" -ForegroundColor White
} finally {
    $env:Path = $origPath
}
