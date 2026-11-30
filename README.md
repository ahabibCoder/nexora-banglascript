# NEXORA — BanglaScript Programming Language

**Tagline:** *Beyond the Ordinary*  
**Language:** BanglaScript (`.bs`)  
**CLI Commands:** `banglascript` (short alias: `bs`)  
**Platforms:** Windows 10/11 (x64) | Linux | macOS

[![Language](https://img.shields.io/badge/language-BanglaScript-blue.svg)]()
[![Compiler](https://img.shields.io/badge/core-C%2B%2B17-orange.svg)]()
[![Lexer](https://img.shields.io/badge/lexer-Flex-yellow.svg)]()
[![Parser](https://img.shields.io/badge/parser-GNU%20Bison-purple.svg)]()
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)]()

---

## 1. What is BanglaScript?

**BanglaScript** is a modern, statically typed, structured programming language crafted for education, clarity, and native computational performance. It lets developers and students write code interchangeably in clean Latin transliteration (`sonkha`, `jodi`, `ghuriye`, `dekhao`) or native Bengali Unicode script (`সংখ্যা`, `যদি`, `ঘুরিয়ে`, `দেখাও`).

You can get started on any Windows PC in **under 5 minutes** using either the **Windows Installer** or the **Portable ZIP**—with **zero C++ compiler, MSYS2, or manual path configuration required**.

---

## 2. Features & Compiler Architecture

Unlike JavaScript wrappers or slow AST tree-walkers, BanglaScript compiles source files natively in C++17 through a full multi-stage compiler pipeline:

```text
Source Code (.bs)
       │
       ▼
[ Lexical Analyzer (Flex) ]       ──> UTF-8 Tokens (Latin & Bengali script + BOM handling)
       │
       ▼
[ Syntax Analyzer (GNU Bison) ]   ──> Abstract Syntax Tree (AST)
       │
       ▼
[ Semantic Analyzer ]             ──> Scoped Symbol Table & Static Type Checking
       │
       ▼
[ TAC Generator ]                 ──> Three-Address Code (TAC) Intermediate Representation
       │
       ▼
[ Optimizer Engine ]              ──> Constant Folding, Propagation & Dead Code Elimination
       │
       ▼
[ Stack-Based Virtual Machine ]   ──> Fast Native Program Execution
```

### Key Language Capabilities
- **Dual-Script Syntax:** Write keywords and identifiers in transliterated English or Bengali Unicode (`সংখ্যা খ = ২৫; দেখাও(খ);`).
- **Type System & Inference:** `sonkha` (64-bit int), `dosomik` (double), `bakya` (UTF-8 string), `sotti` (boolean), `shunno` (void), plus `dhoro` (`ধরো`) automatic type inference.
- **1D & 2D Arrays:** Static arrays with `{...}` initializers and multi-dimensional indexing (`sonkha grid[3][3];`).
- **Control Flow & Functions:** `jodi`/`nahole`, `jotokhon` (`while`), `ghuriye` (`for`), `bondho` (`break`), `chaliyejao` (`continue`), recursive functions (`kaj` / `ferot`).
- **45+ Built-in Standard Library Functions:** Math (`borgomul`, `ghat`, `lotto`, `sin_kon`, ...), String/Array utilities (`dorghyo`, `kato`, `bodlo`, ...), File I/O (`poro`, `lekho`, `ache_ki`, ...), and System/Time (`somoy`, `os_naam`, `cpu_sonkha`).

---

## 3. Installation Instructions (Windows & Linux)

### Option A: Windows Installer (Recommended — No Admin Required)
If you received the **`BanglaScript-Setup`** folder (or built a release):

1. Open the `BanglaScript-Setup` folder and double-click **`install.bat`**  
   *(Or run via PowerShell: `.\install.ps1`)*
2. The installer automatically:
   - Installs `banglascript.exe` & `bs.exe` to `%LOCALAPPDATA%\Programs\BanglaScript`
   - Verifies runtime dependencies (self-contained static Windows binary)
   - Adds BanglaScript to your **User PATH**
   - Installs the **VS Code Extension** (if VS Code is detected)
   - Runs `banglascript doctor` to confirm everything works
3. Open a **NEW PowerShell or Command Prompt** in *any folder* and verify:
   ```powershell
   banglascript doctor
   ```

### Option B: Linux & macOS
```bash
sudo apt-get update && sudo apt-get install -y cmake g++ flex bison
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
chmod +x installers/linux/install.sh
./installers/linux/install.sh
```

---

## 4. Portable Usage (Zero Installation)

For computer labs, USB drives, or classrooms where software installation is restricted:

1. Download and extract **`BanglaScript-Portable.zip`** anywhere (e.g., Desktop or USB drive).
2. Open PowerShell or CMD inside `BanglaScript-Portable\` and run:
   ```powershell
   .\bin\banglascript.exe run .\examples\hello.bs
   .\bin\banglascript.exe run .\examples\fibonacci.bs
   ```
3. Or simply double-click **`run-banglascript.cmd`** (or drag any `.bs` file onto `run-banglascript.cmd`).

---

## 5. Visual Studio Code Setup (Zero Manual Configuration)

The **BanglaScript Language Support** extension (`banglascript-language-support-1.0.0.vsix`) provides syntax highlighting, custom file icons, live diagnostics, snippets, and one-click execution.

### Installing the Extension
- **Automatic:** `install.ps1` / `install.bat` installs it automatically when VS Code is present.
- **Manual (Command Line):**
  ```powershell
  code --install-extension banglascript-language-support-1.0.0.vsix
  ```
- **Manual (Drag & Drop):** Open Extensions in VS Code (`Ctrl+Shift+X`) and drag `banglascript-language-support-1.0.0.vsix` into the sidebar.

### Zero-Config Compiler Discovery
You **do not** need to set `banglascript.executablePath` manually. The extension automatically finds the compiler in this order:
1. Custom user path (only if explicitly set in `banglascript.executablePath`)
2. Portable `bin\banglascript.exe` or workspace `build\bin\banglascript.exe` relative to your `.bs` file
3. Standard user installation (`%LOCALAPPDATA%\Programs\BanglaScript\banglascript.exe`)
4. System `PATH`

### Running Code in VS Code
- Open any `.bs` file and click the **▶ Run** button in the top-right editor bar, press **`Ctrl+Alt+R`** (`Cmd+Alt+R` on macOS), or right-click inside the editor.
- The program executes inside the integrated terminal using the `.bs` file's folder as its working directory (safely supporting spaces and Unicode folder names).
- Additional commands via Command Palette (`Ctrl+Shift+P`) or right-click menu:
  - `BanglaScript: Run Current File`
  - `BanglaScript: Check Syntax & Types`
  - `BanglaScript: Compile Current File`
  - `BanglaScript: Show Abstract Syntax Tree`
  - `BanglaScript: Show Three-Address Code`

---

## 6. CLI Commands Reference

Run from **any directory** once installed:

| Command | Description |
| :--- | :--- |
| `banglascript --version` | Display compiler and VM version |
| `banglascript --help` | Show CLI usage and available commands |
| `banglascript doctor` | Check OS, VM self-test, UTF-8, DLLs, PATH, and VS Code extension |
| `banglascript run <file.bs>` | Compile and execute a BanglaScript program |
| `banglascript check <file.bs>` | Validate syntax and static types without executing |
| `banglascript compile <file.bs>` | Run full compiler pipeline and print stage diagnostics |
| `banglascript ast <file.bs>` | Print formatted Abstract Syntax Tree |
| `banglascript tac <file.bs> [--opt]` | Print raw or optimized Three-Address Code |
| `banglascript repl` | Launch interactive multiline REPL (`bs>` prompt) |
| `banglascript init <name>` | Scaffold a new BanglaScript project directory |
| `banglascript ide` | Launch the Python/Tkinter NEXORA Desktop IDE |

*(Note: `bs` works identically as a short alias for `banglascript`.)*

---

## 7. Example Programs

### `hello.bs`
```javascript
sonkha a = 10;
sonkha b = 20;

sonkha result = a + b;

dekhao("Hello from BanglaScript!");
dekhao(result);
```
Execute:
```powershell
banglascript run hello.bs
```
Output:
```text
Hello from BanglaScript!
30
```

### `fibonacci.bs` (Functions, Loops & Type Inference)
```javascript
kaj fibonacci(sonkha n) {
    jodi (n <= 0) { ferot 0; }
    jodi (n == 1) { ferot 1; }
    ferot fibonacci(n - 1) + fibonacci(n - 2);
}

ghuriye (dhoro i = 0; i < 8; i = i + 1) {
    dekhao("fib(", i, ") =", fibonacci(i));
}
```

### Bengali Unicode Script
```javascript
সংখ্যা ক = ২৫;
সংখ্যা খ = ১৫;
যদি (ক + খ > ৩০) {
    দেখাও("ফলাফল:", ক + খ);
}
```

---

## 8. Troubleshooting

- **`'banglascript' is not recognized` after running `install.bat`:**
  Open a **brand-new** PowerShell or Command Prompt window so Windows loads the updated User `PATH`, then run `banglascript doctor`.
- **Bengali characters show as boxes (`□□□`) in older `cmd.exe`:**
  Use **Windows Terminal** or PowerShell 7+ with a Unicode font supporting Bengali (e.g., *Nirmala UI*, *Cascadia Mono*, or *Vrinda*). BanglaScript sets UTF-8 (`CP 65001`) automatically.
- **VS Code says `BanglaScript compiler not found`:**
  Verify installation with `banglascript doctor` in a terminal. If you use a custom portable path, either open the `BanglaScript-Portable` folder directly or set `"banglascript.executablePath"` in VS Code Settings.
- **Running files inside folders with spaces:**
  Wrap paths in double quotes on CLI: `banglascript run "C:\My Labs\hello world.bs"`. VS Code handles spaces automatically.

---

## 9. Uninstallation

To cleanly remove BanglaScript from Windows **without affecting any user `.bs` files or unrelated PATH entries**:

1. Double-click **`uninstall.bat`** inside `BanglaScript-Setup\` or `%LOCALAPPDATA%\Programs\BanglaScript\`  
   *(Or run in PowerShell: `& "$env:LOCALAPPDATA\Programs\BanglaScript\uninstall.ps1"`)*
2. This removes `%LOCALAPPDATA%\Programs\BanglaScript`, removes its `PATH` entry safely, and optionally removes the VS Code extension (pass `-KeepExtension` to keep it).

---

## 10. Development & Release Build Instructions

For contributors building from source on Windows (MSYS2 UCRT64 GCC or LLVM-MinGW UCRT64 + CMake + Node.js):

### Quick Local Build & Test
```powershell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
.\build\bin\banglascript_tests.exe
```

### Automated Release Build & Packaging
```powershell
# 1. Build static Release binaries, verify DLLs, run tests, compile & package VSIX:
.\build-release.ps1 -Clean

# 2. Create release/BanglaScript-Setup, BanglaScript-Portable.zip, VSIX & SHA256SUMS.txt:
.\package-release.ps1 -SkipBuild
```

Generated artifacts in `release/`:
```text
release/
├── BanglaScript-Setup/
├── BanglaScript-Portable.zip
├── banglascript-language-support-1.0.0.vsix
└── SHA256SUMS.txt
```

> Note: Pre-generated Flex/Bison C++ sources live in `compiler/generated/` so `cmake` builds work even when `flex` and `bison` are not installed.

---

## Documentation
- [Language Specification](docs/LANGUAGE_SPEC.md)
- [CLI Reference Guide](docs/CLI_GUIDE.md)
- [Virtual Machine Architecture](docs/VM_DESIGN.md)
- [University Project Report](docs/UNIVERSITY_PROJECT_REPORT.md)
