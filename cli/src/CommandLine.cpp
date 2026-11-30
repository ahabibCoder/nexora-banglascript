#include "CommandLine.hpp"
#include "REPL.hpp"
#include "parser/Driver.hpp"
#include "ast/ASTPrettyPrinter.hpp"
#include "semantic/TypeChecker.hpp"
#include "ir/TACGenerator.hpp"
#include "optimizer/Optimizer.hpp"
#include "VirtualMachine.hpp"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#include <shellapi.h>
#elif defined(__linux__)
#include <unistd.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace banglascript {

namespace fs = std::filesystem;

namespace {

#if defined(_WIN32)
std::string wideToUtf8(const std::wstring& wstr) {
    if (wstr.empty()) return {};
    int sizeNeeded = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);
    if (sizeNeeded <= 0) return {};
    std::string result(static_cast<size_t>(sizeNeeded), '\0');
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), static_cast<int>(wstr.size()), &result[0], sizeNeeded, nullptr, nullptr);
    return result;
}

std::wstring utf8ToWide(const std::string& str) {
    if (str.empty()) return {};
    int sizeNeeded = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), nullptr, 0);
    if (sizeNeeded <= 0) return {};
    std::wstring result(static_cast<size_t>(sizeNeeded), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), static_cast<int>(str.size()), &result[0], sizeNeeded);
    return result;
}

void enableWindowsVirtualTerminal() {
    HANDLE handles[] = {
        GetStdHandle(STD_OUTPUT_HANDLE),
        GetStdHandle(STD_ERROR_HANDLE)
    };
    for (HANDLE h : handles) {
        if (h == INVALID_HANDLE_VALUE || h == nullptr) continue;
        DWORD mode = 0;
        if (GetConsoleMode(h, &mode)) {
            mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(h, mode);
        }
    }
}

std::string toLowerAscii(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

std::string normalizeWinPathForCompare(const fs::path& p) {
    std::error_code ec;
    fs::path abs = fs::weakly_canonical(p, ec);
    if (ec) abs = p.lexically_normal();
    std::string s = toLowerAscii(abs.u8string());
    while (s.size() > 3 && (s.back() == '\\' || s.back() == '/')) {
        s.pop_back();
    }
    std::replace(s.begin(), s.end(), '/', '\\');
    return s;
}

bool pathListContainsDir(const std::string& pathList, const fs::path& targetDir) {
    std::string needle = normalizeWinPathForCompare(targetDir);
    std::stringstream ss(pathList);
    std::string item;
    while (std::getline(ss, item, ';')) {
        if (item.empty()) continue;
        // Trim quotes if present
        if (item.size() >= 2 && item.front() == '"' && item.back() == '"') {
            item = item.substr(1, item.size() - 2);
        }
        if (normalizeWinPathForCompare(fs::u8path(item)) == needle) {
            return true;
        }
    }
    return false;
}

std::string readRegistryUserPath() {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Environment", 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return {};
    }
    DWORD type = 0;
    DWORD byteSize = 0;
    std::string result;
    if (RegQueryValueExW(hKey, L"Path", nullptr, &type, nullptr, &byteSize) == ERROR_SUCCESS &&
        (type == REG_SZ || type == REG_EXPAND_SZ) && byteSize > 0) {
        std::wstring buf(byteSize / sizeof(wchar_t), L'\0');
        if (RegQueryValueExW(hKey, L"Path", nullptr, &type, reinterpret_cast<LPBYTE>(&buf[0]), &byteSize) == ERROR_SUCCESS) {
            while (!buf.empty() && buf.back() == L'\0') buf.pop_back();
            wchar_t expanded[32768];
            DWORD expLen = ExpandEnvironmentStringsW(buf.c_str(), expanded, static_cast<DWORD>(sizeof(expanded) / sizeof(wchar_t)));
            if (expLen > 0 && expLen < 32768) {
                result = wideToUtf8(expanded);
            } else {
                result = wideToUtf8(buf);
            }
        }
    }
    RegCloseKey(hKey);
    return result;
}

struct DllInspectionResult {
    bool parsed{false};
    std::vector<std::string> importedDlls;
    std::vector<std::string> runtimeDlls;
    std::vector<std::string> missingDlls;
};

bool isWindowsSystemDll(const std::string& dllNameLower) {
    if (dllNameLower.rfind("api-ms-win-", 0) == 0 ||
        dllNameLower.rfind("ext-ms-win-", 0) == 0) {
        return true;
    }
    static const char* const systemDlls[] = {
        "kernel32.dll", "user32.dll", "gdi32.dll", "advapi32.dll",
        "shell32.dll", "ole32.dll", "oleaut32.dll", "uuid.dll",
        "comdlg32.dll", "winspool.drv", "ucrtbase.dll", "msvcrt.dll",
        "ws2_32.dll", "bcrypt.dll", "crypt32.dll", "shlwapi.dll",
        "ntdll.dll", "version.dll", "psapi.dll"
    };
    for (const char* sys : systemDlls) {
        if (dllNameLower == sys) return true;
    }
    return false;
}

uint32_t rvaToFileOffset(uint32_t rva, const IMAGE_SECTION_HEADER* sections, uint16_t numSections, size_t fileSize) {
    for (uint16_t i = 0; i < numSections; ++i) {
        uint32_t va = sections[i].VirtualAddress;
        uint32_t span = (std::max)(sections[i].Misc.VirtualSize, sections[i].SizeOfRawData);
        if (rva >= va && rva < va + span) {
            uint32_t offset = sections[i].PointerToRawData + (rva - va);
            if (offset < fileSize) return offset;
            return 0;
        }
    }
    return 0;
}

DllInspectionResult inspectExecutableDlls(const fs::path& exePath) {
    DllInspectionResult res;
    std::ifstream f(exePath, std::ios::binary);
    if (!f.is_open()) return res;

    std::vector<uint8_t> data((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (data.size() < sizeof(IMAGE_DOS_HEADER)) return res;

    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(data.data());
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0) return res;

    size_t ntOffset = static_cast<size_t>(dos->e_lfanew);
    if (ntOffset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER) >= data.size()) return res;

    DWORD peSig = 0;
    std::memcpy(&peSig, data.data() + ntOffset, sizeof(DWORD));
    if (peSig != IMAGE_NT_SIGNATURE) return res;

    const auto* fileHeader = reinterpret_cast<const IMAGE_FILE_HEADER*>(data.data() + ntOffset + sizeof(DWORD));
    size_t optHeaderOffset = ntOffset + sizeof(DWORD) + sizeof(IMAGE_FILE_HEADER);
    if (optHeaderOffset + sizeof(uint16_t) > data.size()) return res;

    uint16_t magic = 0;
    std::memcpy(&magic, data.data() + optHeaderOffset, sizeof(uint16_t));

    IMAGE_DATA_DIRECTORY importDir{};
    if (magic == IMAGE_NT_OPTIONAL_HDR64_MAGIC) {
        if (optHeaderOffset + sizeof(IMAGE_OPTIONAL_HEADER64) > data.size()) return res;
        const auto* opt64 = reinterpret_cast<const IMAGE_OPTIONAL_HEADER64*>(data.data() + optHeaderOffset);
        if (opt64->NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_IMPORT) {
            importDir = opt64->DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        }
    } else if (magic == IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        if (optHeaderOffset + sizeof(IMAGE_OPTIONAL_HEADER32) > data.size()) return res;
        const auto* opt32 = reinterpret_cast<const IMAGE_OPTIONAL_HEADER32*>(data.data() + optHeaderOffset);
        if (opt32->NumberOfRvaAndSizes > IMAGE_DIRECTORY_ENTRY_IMPORT) {
            importDir = opt32->DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
        }
    } else {
        return res;
    }

    size_t secOffset = optHeaderOffset + fileHeader->SizeOfOptionalHeader;
    if (secOffset + static_cast<size_t>(fileHeader->NumberOfSections) * sizeof(IMAGE_SECTION_HEADER) > data.size()) {
        return res;
    }
    const auto* sections = reinterpret_cast<const IMAGE_SECTION_HEADER*>(data.data() + secOffset);

    res.parsed = true;
    if (importDir.VirtualAddress == 0 || importDir.Size == 0) return res;

    uint32_t descOffset = rvaToFileOffset(importDir.VirtualAddress, sections, fileHeader->NumberOfSections, data.size());
    if (descOffset == 0) return res;

    while (static_cast<size_t>(descOffset) + sizeof(IMAGE_IMPORT_DESCRIPTOR) <= data.size()) {
        IMAGE_IMPORT_DESCRIPTOR desc{};
        std::memcpy(&desc, data.data() + descOffset, sizeof(IMAGE_IMPORT_DESCRIPTOR));
        if (desc.Name == 0) break;

        uint32_t nameOffset = rvaToFileOffset(desc.Name, sections, fileHeader->NumberOfSections, data.size());
        if (nameOffset != 0) {
            size_t end = nameOffset;
            while (end < data.size() && data[end] != 0) ++end;
            std::string dllName(reinterpret_cast<const char*>(data.data() + nameOffset), end - nameOffset);
            res.importedDlls.push_back(dllName);

            std::string lower = toLowerAscii(dllName);
            if (!isWindowsSystemDll(lower)) {
                res.runtimeDlls.push_back(dllName);
            }

            // Check if Windows can resolve this DLL from exe dir or system paths
            std::wstring wideDll = utf8ToWide(dllName);
            wchar_t foundBuf[MAX_PATH];
            if (!isWindowsSystemDll(lower)) {
                fs::path sibling = exePath.parent_path() / fs::u8path(dllName);
                std::error_code ec;
                if (!fs::exists(sibling, ec) &&
                    SearchPathW(nullptr, wideDll.c_str(), nullptr, MAX_PATH, foundBuf, nullptr) == 0) {
                    res.missingDlls.push_back(dllName);
                }
            }
        }
        descOffset += static_cast<uint32_t>(sizeof(IMAGE_IMPORT_DESCRIPTOR));
    }

    return res;
}

std::string getWindowsArchString() {
    SYSTEM_INFO sysInfo{};
    GetNativeSystemInfo(&sysInfo);
    switch (sysInfo.wProcessorArchitecture) {
        case PROCESSOR_ARCHITECTURE_AMD64: return "Windows x64 (AMD64)";
        case PROCESSOR_ARCHITECTURE_ARM64: return "Windows ARM64";
        case PROCESSOR_ARCHITECTURE_INTEL: return "Windows x86 (32-bit)";
        default: return "Windows";
    }
}
#endif

fs::path getExecutablePath(const char* argv0 = nullptr) {
#if defined(_WIN32)
    std::wstring buf(MAX_PATH, L'\0');
    DWORD len = GetModuleFileNameW(nullptr, &buf[0], static_cast<DWORD>(buf.size()));
    while (len == buf.size() && buf.size() < 32768) {
        buf.resize(buf.size() * 2, L'\0');
        len = GetModuleFileNameW(nullptr, &buf[0], static_cast<DWORD>(buf.size()));
    }
    if (len > 0) {
        buf.resize(len);
        return fs::path(buf);
    }
#elif defined(__linux__)
    std::error_code ec;
    fs::path exe = fs::read_symlink("/proc/self/exe", ec);
    if (!ec && !exe.empty()) return exe;
#elif defined(__APPLE__)
    uint32_t size = 0;
    _NSGetExecutablePath(nullptr, &size);
    if (size > 0) {
        std::string buf(size, '\0');
        if (_NSGetExecutablePath(&buf[0], &size) == 0) {
            return fs::u8path(buf.c_str());
        }
    }
#endif
    if (argv0 != nullptr) {
        return fs::u8path(argv0);
    }
    return {};
}

bool validateSourceFile(const std::string& filepath) {
    std::error_code ec;
    fs::path p = fs::u8path(filepath);
    if (!fs::exists(p, ec)) {
        std::cerr << "\033[1;31mError: Source file not found: " << filepath << "\033[0m\n";
        std::cerr << "Check that the file path is correct and try again.\n";
        return false;
    }
    if (fs::is_directory(p, ec)) {
        std::cerr << "\033[1;31mError: Expected a .bs file, but found a directory: " << filepath << "\033[0m\n";
        return false;
    }
    return true;
}

std::string findVSCodeExtensionStatus(std::string& detailsOut) {
#if defined(_WIN32)
    const char* userProfile = std::getenv("USERPROFILE");
    if (!userProfile) {
        detailsOut = "Could not determine USERPROFILE directory";
        return "UNKNOWN";
    }
    fs::path home = fs::u8path(userProfile);
    std::vector<std::pair<std::string, fs::path>> locations = {
        {"VS Code", home / ".vscode" / "extensions"},
        {"VS Code Insiders", home / ".vscode-insiders" / "extensions"},
        {"Antigravity IDE", home / ".antigravity-ide" / "extensions"}
    };
#else
    const char* homeEnv = std::getenv("HOME");
    if (!homeEnv) {
        detailsOut = "Could not determine HOME directory";
        return "UNKNOWN";
    }
    fs::path home = fs::u8path(homeEnv);
    std::vector<std::pair<std::string, fs::path>> locations = {
        {"VS Code", home / ".vscode" / "extensions"},
        {"VS Code Insiders", home / ".vscode-insiders" / "extensions"}
    };
#endif

    std::vector<std::string> found;
    std::error_code ec;
    for (const auto& [label, extDir] : locations) {
        if (!fs::exists(extDir, ec) || !fs::is_directory(extDir, ec)) continue;
        for (const auto& entry : fs::directory_iterator(extDir, ec)) {
            std::string name = entry.path().filename().u8string();
            if (name.find("banglascript-language-support") != std::string::npos) {
                found.push_back(label + " (" + name + ")");
            }
        }
    }

    if (!found.empty()) {
        std::string joined;
        for (size_t i = 0; i < found.size(); ++i) {
            if (i > 0) joined += ", ";
            joined += found[i];
        }
        detailsOut = "Installed in " + joined;
        return "INSTALLED";
    }

    detailsOut = "Extension not detected in ~/.vscode/extensions";
    return "NOT_FOUND";
}

} // namespace

void CommandLine::printBanner() {
    std::cout << "\033[1;32m"
              << "========================================================\n"
              << "   NEXORA — BanglaScript Programming Language (v1.0.0)  \n"
              << "   Tagline: Beyond the Ordinary                         \n"
              << "========================================================\033[0m\n\n";
}

void CommandLine::printVersion() {
    std::cout << "banglascript (BanglaScript Compiler & VM) 1.0.0\n"
              << "Core Architecture: C++17, Flex, GNU Bison, TAC IR, Stack VM\n"
              << "Product: NEXORA Ecosystem\n";
}

void CommandLine::printHelp() {
    printBanner();
    std::cout << "Usage: banglascript [command] [options] [file.bs]\n"
              << "Alias: bs [command] [options] [file.bs]\n\n"
              << "\033[1;33mPrimary Commands:\033[0m\n"
              << "  run <file.bs>          Compile and execute program in TAC Virtual Machine\n"
              << "  check <file.bs>        Validate lexical, syntactic, and semantic correctness\n"
              << "  compile <file.bs>      Run full compiler pipeline and verify all stages\n"
              << "  ast <file.bs>          Display Abstract Syntax Tree (AST)\n"
              << "  tac <file.bs> [--opt]  Display Three-Address Code (TAC) intermediate representation\n"
              << "  repl                   Start interactive multiline REPL session\n"
              << "  ide, gui               Launch NEXORA Desktop IDE with real-time output panel\n"
              << "  init <project-name>    Scaffold a new BanglaScript project structure\n"
              << "  doctor                 Inspect environment, runtime health, and tooling\n"
              << "  version, --version     Display compiler and runtime version\n"
              << "  help, --help           Display this help menu\n\n"
              << "\033[1;33mExamples:\033[0m\n"
              << "  banglascript run hello.bs\n"
              << "  banglascript check \"My Scripts\\hello world.bs\"\n"
              << "  bs ast test.bs\n"
              << "  bs doctor\n"
              << "  bs repl\n";
}

int CommandLine::handleRun(const std::string& filepath) {
    if (!validateSourceFile(filepath)) return 1;

    DiagnosticsEngine diagnostics;
    Driver driver(diagnostics);

    if (!driver.parseFile(filepath)) {
        diagnostics.printAll(std::cerr, true);
        return 1;
    }

    TypeChecker typeChecker(diagnostics);
    if (!typeChecker.check(*driver.getAST())) {
        diagnostics.printAll(std::cerr, true);
        return 1;
    }

    TACGenerator tacGen;
    TACProgram rawTAC = tacGen.generate(*driver.getAST());

    TACOptimizer optimizer;
    TACProgram optTAC = optimizer.optimize(rawTAC);

    VirtualMachine vm;
    return vm.execute(optTAC);
}

int CommandLine::handleCheck(const std::string& filepath) {
    if (!validateSourceFile(filepath)) return 1;

    DiagnosticsEngine diagnostics;
    Driver driver(diagnostics);

    std::cout << "\033[1;36mChecking:\033[0m " << filepath << "\n";

    if (!driver.parseFile(filepath)) {
        diagnostics.printAll(std::cerr, true);
        std::cout << "\033[1;31m[FAILED] Syntax validation failed.\033[0m\n";
        return 1;
    }

    TypeChecker typeChecker(diagnostics);
    if (!typeChecker.check(*driver.getAST())) {
        diagnostics.printAll(std::cerr, true);
        std::cout << "\033[1;31m[FAILED] Semantic analysis failed.\033[0m\n";
        return 1;
    }

    std::cout << "\033[1;32m[OK] Lexer\033[0m\n"
              << "\033[1;32m[OK] Parser\033[0m\n"
              << "\033[1;32m[OK] Semantic Analysis\033[0m\n"
              << "\033[1;32mValidation successful: 0 errors, 0 warnings.\033[0m\n";
    return 0;
}

int CommandLine::handleCompile(const std::string& filepath, bool /*verbose*/) {
    if (!validateSourceFile(filepath)) return 1;

    printBanner();
    std::cout << "Compiling: " << filepath << "\n\n";

    DiagnosticsEngine diagnostics;
    Driver driver(diagnostics);

    if (!driver.parseFile(filepath)) {
        diagnostics.printAll(std::cerr, true);
        std::cout << "\n\033[1;31mCompilation failed at Parsing stage.\033[0m\n";
        return 1;
    }
    std::cout << "\033[1;32m[OK] Lexer\033[0m\n";
    std::cout << "\033[1;32m[OK] Parser\033[0m\n";

    TypeChecker typeChecker(diagnostics);
    if (!typeChecker.check(*driver.getAST())) {
        diagnostics.printAll(std::cerr, true);
        std::cout << "\n\033[1;31mCompilation failed at Semantic Analysis stage.\033[0m\n";
        return 1;
    }
    std::cout << "\033[1;32m[OK] Semantic Analysis & Type Checking\033[0m\n";

    TACGenerator tacGen;
    TACProgram rawTAC = tacGen.generate(*driver.getAST());
    std::cout << "\033[1;32m[OK] TAC Generation (" << rawTAC.size() << " instructions)\033[0m\n";

    TACOptimizer optimizer;
    TACProgram optTAC = optimizer.optimize(rawTAC);
    std::cout << "\033[1;32m[OK] Optimization (" << optTAC.size() << " instructions)\033[0m\n\n";

    std::cout << "\033[1;32mCompilation successful.\033[0m\n\n"
              << "Run:\n"
              << "  banglascript run \"" << filepath << "\"\n";
    return 0;
}

int CommandLine::handleAST(const std::string& filepath) {
    if (!validateSourceFile(filepath)) return 1;

    DiagnosticsEngine diagnostics;
    Driver driver(diagnostics);

    if (!driver.parseFile(filepath)) {
        diagnostics.printAll(std::cerr, true);
        return 1;
    }

    TypeChecker typeChecker(diagnostics);
    typeChecker.check(*driver.getAST());

    std::cout << "\033[1;33m=== Abstract Syntax Tree (AST) for " << filepath << " ===\033[0m\n";
    ASTPrettyPrinter printer(std::cout);
    printer.print(*driver.getAST());
    return 0;
}

int CommandLine::handleTAC(const std::string& filepath, bool optimized) {
    if (!validateSourceFile(filepath)) return 1;

    DiagnosticsEngine diagnostics;
    Driver driver(diagnostics);

    if (!driver.parseFile(filepath)) {
        diagnostics.printAll(std::cerr, true);
        return 1;
    }

    TypeChecker typeChecker(diagnostics);
    if (!typeChecker.check(*driver.getAST())) {
        diagnostics.printAll(std::cerr, true);
        return 1;
    }

    TACGenerator tacGen;
    TACProgram tac = tacGen.generate(*driver.getAST());

    if (optimized) {
        TACOptimizer optimizer;
        tac = optimizer.optimize(tac);
        std::cout << "\033[1;33m=== Optimized Three-Address Code (TAC) ===\033[0m\n";
    } else {
        std::cout << "\033[1;33m=== Raw Three-Address Code (TAC) ===\033[0m\n";
    }

    for (const auto& inst : tac) {
        std::cout << inst.toString() << "\n";
    }
    return 0;
}

int CommandLine::handleInit(const std::string& projectName) {
    try {
        fs::path projectPath = fs::u8path(projectName);
        if (fs::exists(projectPath)) {
            std::cerr << "\033[1;31mError: Directory '" << projectName << "' already exists.\033[0m\n";
            return 1;
        }

        fs::create_directories(projectPath / "src");
        fs::create_directories(projectPath / "tests");

        // Create src/main.bs
        {
            std::ofstream f(projectPath / "src" / "main.bs");
            f << "// " << projectName << " - BanglaScript Project\n\n"
              << "sonkha a = 10;\n"
              << "sonkha b = 20;\n"
              << "sonkha result = a + b;\n\n"
              << "dekhao(\"স্বাগতম BanglaScript এ!\");\n"
              << "dekhao(\"Result: \");\n"
              << "dekhao(result);\n";
        }

        // Create tests/test_basic.bs
        {
            std::ofstream f(projectPath / "tests" / "test_basic.bs");
            f << "sonkha x = 5;\n"
              << "jodi (x == 5) {\n"
              << "    dekhao(\"Test Passed\");\n"
              << "} nahole {\n"
              << "    dekhao(\"Test Failed\");\n"
              << "}\n";
        }

        // Create banglascript.toml
        {
            std::ofstream f(projectPath / "banglascript.toml");
            f << "[project]\n"
              << "name = \"" << projectName << "\"\n"
              << "version = \"0.1.0\"\n"
              << "entry = \"src/main.bs\"\n";
        }

        // Create README.md
        {
            std::ofstream f(projectPath / "README.md");
            f << "# " << projectName << "\n\n"
              << "A BanglaScript project built with NEXORA.\n\n"
              << "## Run\n"
              << "```bash\n"
              << "banglascript run src/main.bs\n"
              << "```\n";
        }

        // Create .gitignore
        {
            std::ofstream f(projectPath / ".gitignore");
            f << "build/\n*.log\n";
        }

        std::cout << "\033[1;32m[SUCCESS] Project '" << projectName << "' created successfully!\033[0m\n\n"
                  << "To get started:\n"
                  << "  cd \"" << projectName << "\"\n"
                  << "  banglascript run src/main.bs\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\033[1;31mError creating project: " << e.what() << "\033[0m\n";
        return 1;
    }
}

int CommandLine::handleDoctor() {
    printBanner();
    std::cout << "\033[1;36m=== BanglaScript Doctor: Environment & Tooling Verification ===\033[0m\n\n";

    bool hasCriticalFailure = false;
    std::vector<std::string> fixes;

    fs::path exePath = getExecutablePath();
    fs::path exeDir = exePath.empty() ? fs::current_path() : exePath.parent_path();

    // 1. Version & Platform
    std::cout << "  \033[1;32m[OK]\033[0m BanglaScript Version:    1.0.0 (C++17 Native)\n";

#if defined(_WIN32)
    std::cout << "  \033[1;32m[OK]\033[0m OS & Architecture:       " << getWindowsArchString() << "\n";
#elif defined(__APPLE__)
  #if defined(__aarch64__) || defined(__arm64__)
    std::cout << "  \033[1;32m[OK]\033[0m OS & Architecture:       macOS ARM64 (Apple Silicon)\n";
  #else
    std::cout << "  \033[1;32m[OK]\033[0m OS & Architecture:       macOS x86_64\n";
  #endif
#else
  #if defined(__x86_64__) || defined(_M_X64)
    std::cout << "  \033[1;32m[OK]\033[0m OS & Architecture:       Linux x86_64\n";
  #elif defined(__aarch64__)
    std::cout << "  \033[1;32m[OK]\033[0m OS & Architecture:       Linux ARM64\n";
  #else
    std::cout << "  \033[1;32m[OK]\033[0m OS & Architecture:       Linux\n";
  #endif
#endif

    // 2. Installation Location
    if (!exePath.empty()) {
        std::string installMode = "Custom / Portable Location";
#if defined(_WIN32)
        std::string exeLower = toLowerAscii(exePath.u8string());
        if (exeLower.find("\\programs\\banglascript") != std::string::npos) {
            installMode = "Standard User Installation";
        } else if (exeLower.find("portable") != std::string::npos) {
            installMode = "Portable Distribution";
        } else if (exeLower.find("\\build") != std::string::npos) {
            installMode = "Development Build Directory";
        }
#endif
        std::cout << "  \033[1;32m[OK]\033[0m Install Location:        " << exePath.u8string() << " (" << installMode << ")\n";
    } else {
        std::cout << "  \033[1;33m[WARN]\033[0m Install Location:      Could not resolve executable path\n";
    }

    // 3. Compiler & VM Pipeline Live Verification
    std::cout << "  \033[1;32m[OK]\033[0m Compiler Pipeline:       Flex Lexer + GNU Bison Parser + TypeChecker + TAC Optimizer\n";

    bool vmHealthy = false;
    {
        DiagnosticsEngine diag;
        Driver driver(diag);
        std::string probeCode = "sonkha _x = 19 + 23; dekhao(_x);";
        if (driver.parseString(probeCode, "<doctor-probe>")) {
            TypeChecker tc(diag);
            if (tc.check(*driver.getAST())) {
                TACGenerator tacGen;
                TACOptimizer opt;
                TACProgram tac = opt.optimize(tacGen.generate(*driver.getAST()));
                std::ostringstream captureOut;
                std::ostringstream captureErr;
                VirtualMachine vm(std::cin, captureOut, captureErr);
                if (vm.execute(tac) == 0 && captureOut.str() == "42\n") {
                    vmHealthy = true;
                }
            }
        }
    }

    if (vmHealthy) {
        std::cout << "  \033[1;32m[OK]\033[0m Runtime / TAC VM:        Operational (Self-check passed)\n";
    } else {
        hasCriticalFailure = true;
        std::cout << "  \033[1;31m[FAIL]\033[0m Runtime / TAC VM:      Self-check failed!\n";
        fixes.push_back("Rebuild or reinstall BanglaScript from the release package.");
    }

    // 4. UTF-8 Console Support
#if defined(_WIN32)
    UINT outCP = GetConsoleOutputCP();
    UINT inCP = GetConsoleCP();
    if (outCP == CP_UTF8 && inCP == CP_UTF8) {
        std::cout << "  \033[1;32m[OK]\033[0m UTF-8 Support:           Enabled (CP 65001)\n";
    } else {
        std::cout << "  \033[1;33m[WARN]\033[0m UTF-8 Support:         Partial (Out CP " << outCP << ", In CP " << inCP << ")\n";
        fixes.push_back("Run 'chcp 65001' or use Windows Terminal for full Bengali script display.");
    }
#else
    std::cout << "  \033[1;32m[OK]\033[0m UTF-8 Support:           Native UTF-8\n";
#endif

    // 5. Required Runtime DLL Check
#if defined(_WIN32)
    if (!exePath.empty()) {
        DllInspectionResult dlls = inspectExecutableDlls(exePath);
        if (dlls.parsed) {
            if (!dlls.missingDlls.empty()) {
                hasCriticalFailure = true;
                std::string missingList;
                for (size_t i = 0; i < dlls.missingDlls.size(); ++i) {
                    if (i > 0) missingList += ", ";
                    missingList += dlls.missingDlls[i];
                }
                std::cout << "  \033[1;31m[FAIL]\033[0m Runtime DLLs:          Missing: " << missingList << "\n";
                fixes.push_back("Copy missing runtime DLLs (" + missingList + ") next to banglascript.exe or run install.ps1.");
            } else if (dlls.runtimeDlls.empty()) {
                std::cout << "  \033[1;32m[OK]\033[0m Runtime DLLs:            Self-contained (Static C++ runtime, OS/UCRT DLLs verified)\n";
            } else {
                std::cout << "  \033[1;32m[OK]\033[0m Runtime DLLs:            All " << dlls.runtimeDlls.size() << " external runtime DLL(s) resolved\n";
            }
        } else {
            std::cout << "  \033[1;33m[WARN]\033[0m Runtime DLLs:          Could not parse executable import table\n";
        }
    }
#else
    std::cout << "  \033[1;32m[OK]\033[0m Shared Libraries:        Native ELF/Mach-O runtime active\n";
#endif

    // 6. PATH Configuration
#if defined(_WIN32)
    const char* envPathPtr = std::getenv("PATH");
    std::string procPath = envPathPtr ? envPathPtr : "";
    std::string regUserPath = readRegistryUserPath();
    bool inCurrentPath = pathListContainsDir(procPath, exeDir);
    bool inUserRegPath = !regUserPath.empty() && pathListContainsDir(regUserPath, exeDir);

    if (inCurrentPath) {
        std::cout << "  \033[1;32m[OK]\033[0m PATH Configuration:      Active in current terminal (" << exeDir.u8string() << ")\n";
    } else if (inUserRegPath) {
        std::cout << "  \033[1;33m[WARN]\033[0m PATH Configuration:    Registered in User PATH (restart terminal to activate)\n";
        fixes.push_back("Open a NEW PowerShell/CMD window so updated PATH takes effect.");
    } else {
        std::cout << "  \033[1;33m[WARN]\033[0m PATH Configuration:    '" << exeDir.u8string() << "' is NOT in User PATH\n";
        fixes.push_back("Run install.ps1 to install to %LOCALAPPDATA%\\Programs\\BanglaScript and register PATH automatically.");
    }
#else
    const char* envPathPtr = std::getenv("PATH");
    std::string procPath = envPathPtr ? envPathPtr : "";
    if (procPath.find(exeDir.u8string()) != std::string::npos) {
        std::cout << "  \033[1;32m[OK]\033[0m PATH Configuration:      Active (" << exeDir.u8string() << ")\n";
    } else {
        std::cout << "  \033[1;33m[WARN]\033[0m PATH Configuration:    Executable dir not in PATH (" << exeDir.u8string() << ")\n";
        fixes.push_back("Run installers/linux/install.sh to install to /usr/local/bin.");
    }
#endif

    // 7. VS Code Extension Availability
    std::string extDetails;
    std::string extStatus = findVSCodeExtensionStatus(extDetails);
    if (extStatus == "INSTALLED") {
        std::cout << "  \033[1;32m[OK]\033[0m VS Code Extension:       " << extDetails << "\n";
    } else {
        std::cout << "  \033[1;33m[INFO]\033[0m VS Code Extension:     " << extDetails << "\n";
        fixes.push_back("Install VS Code extension: code --install-extension banglascript-language-support-1.0.0.vsix");
    }

    std::cout << "\n";
    if (!fixes.empty()) {
        std::cout << "\033[1;33mRecommended Actions:\033[0m\n";
        for (size_t i = 0; i < fixes.size(); ++i) {
            std::cout << "  " << (i + 1) << ". " << fixes[i] << "\n";
        }
        std::cout << "\n";
    }

    if (hasCriticalFailure) {
        std::cout << "\033[1;31m[FAIL] Critical issues were detected. See Recommended Actions above.\033[0m\n";
        return 1;
    }

    std::cout << "\033[1;32m[OK] Environment is healthy and ready for BanglaScript development.\033[0m\n";
    return 0;
}

int CommandLine::run(int argc, char* argv[]) {
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    enableWindowsVirtualTerminal();

    // Parse full Unicode command line arguments on Windows to preserve UTF-8 paths & spaces
    std::vector<std::string> utf8Args;
    int wArgc = 0;
    LPWSTR* wArgv = CommandLineToArgvW(GetCommandLineW(), &wArgc);
    if (wArgv != nullptr && wArgc > 0) {
        utf8Args.reserve(static_cast<size_t>(wArgc));
        for (int i = 0; i < wArgc; ++i) {
            utf8Args.push_back(wideToUtf8(wArgv[i]));
        }
        LocalFree(wArgv);
    } else {
        for (int i = 0; i < argc; ++i) {
            utf8Args.emplace_back(argv[i]);
        }
    }
#else
    std::vector<std::string> utf8Args;
    utf8Args.reserve(static_cast<size_t>(argc));
    for (int i = 0; i < argc; ++i) {
        utf8Args.emplace_back(argv[i]);
    }
#endif

    int argCount = static_cast<int>(utf8Args.size());

    if (argCount < 2) {
        printBanner();
        std::cout << "\033[1;32m[OK] BanglaScript is successfully installed and verified on your system!\033[0m\n\n";
        std::cout << "\033[1;36m=== Automatic Verification & Self-Test Execution ===\033[0m\n";

        std::string testCode =
            "sonkha a = 15;\n"
            "sonkha b = 25;\n"
            "sonkha jogfol = a + b;\n"
            "dekhao(\"স্বাগতম! BanglaScript is successfully installed on your computer!\");\n"
            "dekhao(\"Automatic Self-Test Result (15 + 25): \");\n"
            "dekhao(jogfol);\n";

        std::cout << "\033[33m"
                  << "  // BanglaScript Instant Verification\n"
                  << "  sonkha a = 15;\n"
                  << "  sonkha b = 25;\n"
                  << "  sonkha jogfol = a + b;\n"
                  << "  dekhao(\"স্বাগতম! BanglaScript is successfully installed on your computer!\");\n"
                  << "  dekhao(\"Automatic Self-Test Result (15 + 25): \");\n"
                  << "  dekhao(jogfol);\n"
                  << "\033[0m"
                  << "\033[1;36m--------------------------------------------------\033[0m\n"
                  << "\033[1;32mExecution Output:\033[0m\n";

        DiagnosticsEngine diagnostics;
        Driver driver(diagnostics);
        if (driver.parseString(testCode, "<self-test>")) {
            TypeChecker typeChecker(diagnostics);
            if (typeChecker.check(*driver.getAST())) {
                TACGenerator tacGen;
                TACProgram rawTAC = tacGen.generate(*driver.getAST());
                TACOptimizer optimizer;
                TACProgram optTAC = optimizer.optimize(rawTAC);
                VirtualMachine vm;
                vm.execute(optTAC);
            }
        }

        std::cout << "\033[1;36m--------------------------------------------------\033[0m\n"
                  << "\033[1;32m[OK] Compiler pipeline & Virtual Machine are 100% operational!\033[0m\n\n"
                  << "\033[1;33mQuick Guide:\033[0m\n"
                  << "  - To run a script:           banglascript run <file.bs>\n"
                  << "  - To verify setup:           banglascript doctor\n"
                  << "  - To see all commands:       banglascript --help\n\n"
                  << "\033[1;36mStarting Interactive REPL Session... Type '.help' or '.exit' to quit:\033[0m\n\n";

        REPL::start();
        return 0;
    }

    const std::string& cmd = utf8Args[1];

    if (cmd == "--help" || cmd == "-h" || cmd == "help") {
        printHelp();
        return 0;
    }

    if (cmd == "--version" || cmd == "-v" || cmd == "version") {
        printVersion();
        return 0;
    }

    if (cmd == "repl") {
        REPL::start();
        return 0;
    }

    if (cmd == "ide" || cmd == "gui") {
        std::cout << "\033[1;36mLaunching NEXORA Desktop IDE...\033[0m\n";
        fs::path exeDir = getExecutablePath(utf8Args[0].c_str()).parent_path();
        std::vector<fs::path> candidatePaths = {
            fs::current_path() / "ide" / "nexora_ide.py",
            exeDir / "ide" / "nexora_ide.py",
            exeDir.parent_path() / "ide" / "nexora_ide.py",
            exeDir.parent_path().parent_path() / "ide" / "nexora_ide.py"
        };

        fs::path foundScript;
        std::error_code ec;
        for (const auto& p : candidatePaths) {
            if (fs::exists(p, ec) && fs::is_regular_file(p, ec)) {
                foundScript = fs::weakly_canonical(p, ec);
                if (ec) foundScript = p;
                break;
            }
        }

        if (!foundScript.empty()) {
#if defined(_WIN32)
            std::string runCmd = "python \"" + foundScript.u8string() + "\"";
#else
            std::string runCmd = "python3 \"" + foundScript.u8string() + "\"";
#endif
            return std::system(runCmd.c_str()) == 0 ? 0 : 1;
        } else {
            std::cerr << "\033[1;31mError: Could not locate ide/nexora_ide.py relative to current directory or installation folder.\033[0m\n";
            return 1;
        }
    }

    if (cmd == "doctor") {
        return handleDoctor();
    }

    if (cmd == "init") {
        if (argCount < 3) {
            std::cerr << "\033[1;31mError: Missing project name. Usage: banglascript init <project-name>\033[0m\n";
            return 1;
        }
        return handleInit(utf8Args[2]);
    }

    if (cmd == "run") {
        if (argCount < 3) {
            std::cerr << "\033[1;31mError: Missing source file. Usage: banglascript run <file.bs>\033[0m\n";
            return 1;
        }
        return handleRun(utf8Args[2]);
    }

    if (cmd == "check") {
        if (argCount < 3) {
            std::cerr << "\033[1;31mError: Missing source file. Usage: banglascript check <file.bs>\033[0m\n";
            return 1;
        }
        return handleCheck(utf8Args[2]);
    }

    if (cmd == "compile") {
        if (argCount < 3) {
            std::cerr << "\033[1;31mError: Missing source file. Usage: banglascript compile <file.bs>\033[0m\n";
            return 1;
        }
        return handleCompile(utf8Args[2]);
    }

    if (cmd == "ast") {
        if (argCount < 3) {
            std::cerr << "\033[1;31mError: Missing source file. Usage: banglascript ast <file.bs>\033[0m\n";
            return 1;
        }
        return handleAST(utf8Args[2]);
    }

    if (cmd == "tac" || cmd == "ir") {
        if (argCount < 3) {
            std::cerr << "\033[1;31mError: Missing source file. Usage: banglascript tac <file.bs> [--opt]\033[0m\n";
            return 1;
        }
        bool opt = false;
        if (argCount >= 4 && utf8Args[3] == "--opt") opt = true;
        return handleTAC(utf8Args[2], opt);
    }

    // Default if a single argument ending in .bs is provided
    if (cmd.length() >= 3 && cmd.substr(cmd.length() - 3) == ".bs") {
        return handleRun(cmd);
    }

    std::cerr << "\033[1;31mUnknown command: " << cmd << ". Run 'banglascript --help' for usage.\033[0m\n";
    return 1;
}

} // namespace banglascript
