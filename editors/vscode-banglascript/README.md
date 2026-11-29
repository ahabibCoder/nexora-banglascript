# BanglaScript Language Support for Visual Studio Code & IDEs

Official Visual Studio Code extension for the **BanglaScript** programming language and the **NEXORA** ecosystem.

- **GitHub Repository:** [https://github.com/ahabibCoder/nexora-banglascript](https://github.com/ahabibCoder/nexora-banglascript)
- **Tagline:** *Beyond the Ordinary*
- **File Extension:** `.bs`

---

## 🌟 Features

- **Syntax Highlighting & Icon Theme:** Custom yellow `bs` file icon and comprehensive TextMate grammar for all types, statements, operators, and both Latin and native Bengali Unicode scripts.
- **Live Error Diagnostics:** Displays red squiggly underlines for syntax and semantic errors directly in the editor as you save.
- **One-Click Run (F5):** Dedicated "Run" button in the editor title bar to execute `.bs` programs in the integrated terminal.
- **AST & TAC Visualizers:** Inspect generated Abstract Syntax Trees and Three-Address Code in split webview panes.
- **Built-in Snippets:** Code scaffolding templates for loops, functions, and arrays.

---

## 🗺️ BanglaScript Language & Keyword Mapping

BanglaScript lets you write programs using standard English transliteration or native Bengali script:

| Category | Transliteration | Bengali Script | Description / Equivalent |
| :--- | :--- | :--- | :--- |
| **Data Types** | `sonkha` | `সংখ্যা` | 64-bit signed integer |
| | `dosomik` | `দশমিক` | 64-bit double precision float |
| | `bakya` | `বাক্য` | UTF-8 string |
| | `sotti` | `সত্যি` | Boolean (`true` / `false`) |
| | `shunno` | `শূন্য` | Void return type |
| **Inference** | `dhoro` | `ধরো` | Automatic type inference variable |
| **Conditionals** | `jodi` | `যদি` | `if` conditional branch |
| | `nahole` | `নাহলে` | `else` / `else if` branch |
| **Loops** | `jotokhon` / `jotokkhon` | `যতক্ষণ` | `while` loop |
| | `ghuriye` | `ঘুরিয়ে` | `for` loop with step |
| | `bondho` / `thamo` | `বন্ধ` / `থামো` | `break` loop termination |
| | `chaliyejao` / `chharo` | `চালিয়েযাও` / `ছাড়ো` | `continue` next iteration |
| **Functions** | `kaj` | `কাজ` | Function declaration |
| | `ferot` / `ferao` | `ফেরত` / `ফেরাও` | `return` statement |
| **I/O** | `dekhao` / `dekho` | `দেখাও` / `দেখো` | Output statement (multi-arg support) |
| | `nao` | `নাও` | Standard input statement |
| **Booleans** | `true` / `sotti` | `সত্য` / `সত্যি` | Boolean true literal |
| | `false` / `mittha` | `মিথ্যা` | Boolean false literal |
| **Logical** | `ebong` / `&&` | `এবং` | Logical AND |
| | `othoba` / `\|\|` | `অথবা` | Logical OR |
| | `na` / `!` | `না` | Logical NOT |

### 1D & 2D Array Syntax
```javascript
// 1D Array with initializer:
sonkha scores[5] = {90, 85, 78, 92, 88};

// 2D Array / Matrix:
sonkha graph[6][6];
graph[0][1] = 10;
dekhao(graph[0][1]);
```

### 45+ Built-in Functions
- **Math:** `borgomul(x)`, `ghat(b, e)`, `niche(x)`, `upore(x)`, `kache(x)`, `niratek(x)`, `choto(a, b)`, `boro(a, b)`, `lotto()`, `sin_kon(x)`, `cos_kon(x)`, `tan_kon(x)`, `log_man(x)`
- **Strings:** `dorghyo(s)`, `kato(s, ...)`, `boroHater(s)`, `chotoHater(s)`, `chhanto(s)`, `angsho(s, start, end)`, `bodlo(s, old, new)`, `ache_text(s, sub)`
- **Files & System:** `poro(p)`, `lekho(p, d)`, `ache_ki(p)`, `file_akar(p)`, `somoy()`, `os_naam()`, `cpu_sonkha()`

---

## ⚡ Commands

- `BanglaScript: Run Current File`
- `BanglaScript: Check Syntax & Types`
- `BanglaScript: Compile Current File`
- `BanglaScript: Show Abstract Syntax Tree (AST)`
- `BanglaScript: Show Three-Address Code (TAC)`

---

## 📦 Installation Guide

### Option 1: Drag & Drop (Easiest)
1. Download or locate `banglascript-language-support-1.0.0.vsix`.
2. Open VS Code or Antigravity IDE and press `Ctrl+Shift+X` (`Cmd+Shift+X` on macOS) to open Extensions.
3. Simply **drag and drop** the `.vsix` file into the Extensions sidebar. Installation completes immediately!

### Option 2: Command Line (Fastest)
```bash
code --install-extension banglascript-language-support-1.0.0.vsix
```

### Option 3: Install from VSIX Menu
1. In VS Code, open Extensions (`Ctrl+Shift+X`).
2. Click the `...` menu (top right of Extensions view) and select **Install from VSIX...**
3. Select `banglascript-language-support-1.0.0.vsix` and click Install.

---

## 🔗 Repository & Issues

- Source Code: [https://github.com/ahabibCoder/nexora-banglascript](https://github.com/ahabibCoder/nexora-banglascript)
- Bug Tracker: [https://github.com/ahabibCoder/nexora-banglascript/issues](https://github.com/ahabibCoder/nexora-banglascript/issues)
- License: MIT
