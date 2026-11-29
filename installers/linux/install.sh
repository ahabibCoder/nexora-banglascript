#!/usr/bin/env bash
# BanglaScript Linux/macOS Installer Script
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$(dirname "$SCRIPT_DIR")")"
BIN_DIR="$PROJECT_ROOT/build/bin"

echo "========================================================"
echo "   Installing BanglaScript to Linux / macOS Environment "
echo "========================================================"

# Auto-build if binaries are not yet compiled
if [ ! -f "$BIN_DIR/banglascript" ]; then
    echo "[INFO] Binaries not found. Building BanglaScript from source..."
    cmake -B "$PROJECT_ROOT/build" -S "$PROJECT_ROOT" -DCMAKE_BUILD_TYPE=Release
    cmake --build "$PROJECT_ROOT/build" -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 2)"
fi

if [ ! -f "$BIN_DIR/banglascript" ]; then
    echo "[ERROR] Build failed. Ensure cmake and a C++17 compiler (g++ or clang++) are installed."
    exit 1
fi

# Install to /usr/local/bin (with sudo if needed) or fallback to ~/.local/bin
if [ -w /usr/local/bin ]; then
    cp "$BIN_DIR/banglascript" /usr/local/bin/banglascript
    cp "$BIN_DIR/bs" /usr/local/bin/bs
    chmod +x /usr/local/bin/banglascript /usr/local/bin/bs
    echo "[SUCCESS] Installed to /usr/local/bin!"
elif command -v sudo >/dev/null 2>&1; then
    echo "[INFO] Installing binaries to /usr/local/bin (sudo required)..."
    sudo cp "$BIN_DIR/banglascript" /usr/local/bin/banglascript
    sudo cp "$BIN_DIR/bs" /usr/local/bin/bs
    sudo chmod +x /usr/local/bin/banglascript /usr/local/bin/bs
    echo "[SUCCESS] Installed to /usr/local/bin!"
else
    mkdir -p "$HOME/.local/bin"
    cp "$BIN_DIR/banglascript" "$HOME/.local/bin/banglascript"
    cp "$BIN_DIR/bs" "$HOME/.local/bin/bs"
    chmod +x "$HOME/.local/bin/banglascript" "$HOME/.local/bin/bs"
    echo "[SUCCESS] Installed to $HOME/.local/bin (ensure ~/.local/bin is in your PATH)"
fi

# Auto-install VS Code extension if code CLI is available
VSIX_PATH="$PROJECT_ROOT/editors/vscode-banglascript/banglascript-language-support-1.0.0.vsix"
if command -v code >/dev/null 2>&1 && [ -f "$VSIX_PATH" ]; then
    echo "[INFO] Detected VS Code. Installing BanglaScript extension..."
    code --install-extension "$VSIX_PATH" --force || true
fi

echo ""
banglascript --version
echo ""
echo "Try running an example:"
echo "  banglascript run examples/01_hello.bs"
echo "  python3 ide/nexora_ide.py"
