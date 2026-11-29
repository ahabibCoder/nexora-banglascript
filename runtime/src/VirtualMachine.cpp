#include "VirtualMachine.hpp"
#include <cctype>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace banglascript {

namespace fs = std::filesystem;

RuntimeValue VirtualMachine::parseLiteral(const std::string& token) {
    if (token.empty()) return RuntimeValue();

    // String literal enclosed in quotes
    if (token.length() >= 2 && token.front() == '"' && token.back() == '"') {
        return RuntimeValue(token.substr(1, token.length() - 2));
    }

    if (token == "true") return RuntimeValue(true);
    if (token == "false") return RuntimeValue(false);

    // Number literal
    bool hasDot = (token.find('.') != std::string::npos);
    bool isNumeric = true;
    size_t start = (token[0] == '-' || token[0] == '+') ? 1 : 0;
    if (start == token.length()) isNumeric = false;

    for (size_t i = start; i < token.length(); ++i) {
        if (!isdigit(static_cast<unsigned char>(token[i])) && token[i] != '.') {
            isNumeric = false;
            break;
        }
    }

    if (isNumeric) {
        try {
            if (hasDot) {
                return RuntimeValue(std::stod(token));
            } else {
                return RuntimeValue(static_cast<int64_t>(std::stoll(token)));
            }
        } catch (...) {
            // fallback
        }
    }

    return RuntimeValue();
}

RuntimeValue VirtualMachine::resolveValue(const std::string& token) {
    if (token.empty()) return RuntimeValue();

    // Check if it's a literal directly
    if ((token.length() >= 2 && token.front() == '"' && token.back() == '"') ||
        token == "true" || token == "false" ||
        isdigit(static_cast<unsigned char>(token[0])) ||
        ((token[0] == '-' || token[0] == '+') && token.length() > 1 && isdigit(static_cast<unsigned char>(token[1])))) {
        return parseLiteral(token);
    }

    // Look in current function call frame first
    if (!callStack_.empty()) {
        auto& locals = callStack_.top().locals;
        auto it = locals.find(token);
        if (it != locals.end()) {
            return it->second;
        }
    }

    // Look in globals
    auto it = globals_.find(token);
    if (it != globals_.end()) {
        return it->second;
    }

    // Default uninitialized
    return RuntimeValue(0);
}

void VirtualMachine::assignValue(const std::string& varName, const RuntimeValue& val) {
    if (varName.empty()) return;

    if (!callStack_.empty()) {
        // If inside function and already in globals (and not in locals), update global, else local
        auto& locals = callStack_.top().locals;
        if (locals.find(varName) != locals.end() || globals_.find(varName) == globals_.end()) {
            locals[varName] = val;
            return;
        }
    }

    globals_[varName] = val;
}

int VirtualMachine::execute(const TACProgram& program) {
    globals_.clear();
    globalArrays_.clear();
    while (!callStack_.empty()) callStack_.pop();
    paramQueue_.clear();
    paramNames_.clear();
    labelIndices_.clear();
    functionIndices_.clear();

    // Pre-scan labels and function entry points
    for (size_t i = 0; i < program.size(); ++i) {
        const auto& inst = program[i];
        if (inst.op == Opcode::Label) {
            labelIndices_[inst.result] = i;
        } else if (inst.op == Opcode::FuncBegin) {
            functionIndices_[inst.result] = i;
        }
    }

    size_t pc = 0;
    size_t instructionCount = 0;

    try {
        while (pc < program.size()) {
            if (++instructionCount > maxInstructions_) {
                err_ << "\033[1;31mRuntime Error: Maximum instruction limit ("
                     << maxInstructions_ << ") exceeded. Possible infinite loop detected.\033[0m\n";
                return 1;
            }

            const auto& inst = program[pc];

            switch (inst.op) {
                case Opcode::Halt:
                    return 0;

                case Opcode::Label:
                case Opcode::FuncBegin:
                    pc++;
                    break;

                case Opcode::FuncEnd: {
                    // Function ended without explicit return
                    if (!callStack_.empty()) {
                        size_t returnPC = callStack_.top().returnPC;
                        callStack_.pop();
                        pc = returnPC;
                    } else {
                        pc++;
                    }
                    break;
                }

                case Opcode::Assign: {
                    if (inst.arg1.rfind("__param__", 0) == 0) {
                        // Parameter binding from queue
                        std::string paramName = inst.arg1.substr(9);
                        if (!paramQueue_.empty()) {
                            RuntimeValue argVal = paramQueue_.front();
                            paramQueue_.erase(paramQueue_.begin());
                            if (!paramNames_.empty()) {
                                paramNames_.erase(paramNames_.begin());
                            }
                            assignValue(inst.result, argVal);
                        }
                    } else {
                        RuntimeValue val = resolveValue(inst.arg1);
                        assignValue(inst.result, val);
                    }
                    pc++;
                    break;
                }

                case Opcode::Add: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, v1 + v2);
                    pc++;
                    break;
                }

                case Opcode::Sub: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, v1 - v2);
                    pc++;
                    break;
                }

                case Opcode::Mul: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, v1 * v2);
                    pc++;
                    break;
                }

                case Opcode::Div: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, v1 / v2);
                    pc++;
                    break;
                }

                case Opcode::Mod: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, v1 % v2);
                    pc++;
                    break;
                }

                case Opcode::Neg: {
                    RuntimeValue v = resolveValue(inst.arg1);
                    assignValue(inst.result, -v);
                    pc++;
                    break;
                }

                case Opcode::Not: {
                    RuntimeValue v = resolveValue(inst.arg1);
                    assignValue(inst.result, !v);
                    pc++;
                    break;
                }

                case Opcode::Equal: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1 == v2));
                    pc++;
                    break;
                }

                case Opcode::NotEqual: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1 != v2));
                    pc++;
                    break;
                }

                case Opcode::Less: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1 < v2));
                    pc++;
                    break;
                }

                case Opcode::LessEq: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1 <= v2));
                    pc++;
                    break;
                }

                case Opcode::Greater: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1 > v2));
                    pc++;
                    break;
                }

                case Opcode::GreaterEq: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1 >= v2));
                    pc++;
                    break;
                }

                case Opcode::And: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1.asBool() && v2.asBool()));
                    pc++;
                    break;
                }

                case Opcode::Or: {
                    RuntimeValue v1 = resolveValue(inst.arg1);
                    RuntimeValue v2 = resolveValue(inst.arg2);
                    assignValue(inst.result, RuntimeValue(v1.asBool() || v2.asBool()));
                    pc++;
                    break;
                }

                case Opcode::Jump: {
                    auto it = labelIndices_.find(inst.result);
                    if (it == labelIndices_.end()) {
                        err_ << "Runtime Error: Jump to undefined label '" << inst.result << "'\n";
                        return 1;
                    }
                    pc = it->second;
                    break;
                }

                case Opcode::JumpIfTrue: {
                    RuntimeValue cond = resolveValue(inst.arg1);
                    if (cond.asBool()) {
                        auto it = labelIndices_.find(inst.result);
                        if (it == labelIndices_.end()) {
                            err_ << "Runtime Error: Jump to undefined label '" << inst.result << "'\n";
                            return 1;
                        }
                        pc = it->second;
                    } else {
                        pc++;
                    }
                    break;
                }

                case Opcode::JumpIfFalse: {
                    RuntimeValue cond = resolveValue(inst.arg1);
                    if (!cond.asBool()) {
                        auto it = labelIndices_.find(inst.result);
                        if (it == labelIndices_.end()) {
                            err_ << "Runtime Error: Jump to undefined label '" << inst.result << "'\n";
                            return 1;
                        }
                        pc = it->second;
                    } else {
                        pc++;
                    }
                    break;
                }

                case Opcode::Param: {
                    paramQueue_.push_back(resolveValue(inst.arg1));
                    paramNames_.push_back(inst.arg1);
                    pc++;
                    break;
                }

                case Opcode::Call: {
                    int argCount = inst.arg2.empty() ? 0 : std::stoi(inst.arg2);
                    if (tryExecuteBuiltin(inst.arg1, argCount, inst.result)) {
                        pc++;
                        break;
                    }

                    if (callStack_.size() >= maxRecursionDepth_) {
                        err_ << "\033[1;31mRuntime Error: Stack Overflow! Recursion depth ("
                             << maxRecursionDepth_ << ") exceeded in function '" << inst.arg1 << "'.\033[0m\n";
                        return 1;
                    }

                    auto it = functionIndices_.find(inst.arg1);
                    if (it == functionIndices_.end()) {
                        err_ << "Runtime Error: Call to undefined function '" << inst.arg1 << "'\n";
                        return 1;
                    }

                    CallFrame frame;
                    frame.functionName = inst.arg1;
                    frame.returnPC = pc + 1;
                    frame.returnTarget = inst.result;
                    callStack_.push(std::move(frame));

                    pc = it->second + 1; // Step past FuncBegin
                    break;
                }

                case Opcode::Return: {
                    RuntimeValue retVal;
                    if (!inst.arg1.empty()) {
                        retVal = resolveValue(inst.arg1);
                    }

                    if (!callStack_.empty()) {
                        CallFrame frame = std::move(callStack_.top());
                        callStack_.pop();

                        if (!frame.returnTarget.empty()) {
                            assignValue(frame.returnTarget, retVal);
                        }
                        pc = frame.returnPC;
                    } else {
                        // Top level return -> exit
                        return 0;
                    }
                    break;
                }

                case Opcode::Print: {
                    RuntimeValue val = resolveValue(inst.arg1);
                    out_ << val.toString() << "\n";
                    pc++;
                    break;
                }

                case Opcode::Input: {
                    std::string line;
                    if (std::getline(in_, line)) {
                        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
                            line.pop_back();
                        }
                        size_t first = line.find_first_not_of(" \t");
                        if (first != std::string::npos) {
                            line = line.substr(first);
                        } else {
                            line.clear();
                        }

                        RuntimeValue val = parseLiteral(line);
                        if (val.isNull() && !line.empty()) {
                            val = RuntimeValue(line);
                        }
                        assignValue(inst.result, val);
                    }
                    pc++;
                    break;
                }

                case Opcode::ArrayAlloc: {
                    int size = static_cast<int>(resolveValue(inst.arg1).asInt());
                    RuntimeValue defVal = parseLiteral(inst.arg2);
                    if (!callStack_.empty()) {
                        callStack_.top().localArrays[inst.result] = std::vector<RuntimeValue>(size, defVal);
                    } else {
                        globalArrays_[inst.result] = std::vector<RuntimeValue>(size, defVal);
                    }
                    pc++;
                    break;
                }

                case Opcode::ArrayLoad: {
                    std::vector<RuntimeValue>* arr = nullptr;
                    if (!callStack_.empty()) {
                        auto it = callStack_.top().localArrays.find(inst.arg1);
                        if (it != callStack_.top().localArrays.end()) arr = &it->second;
                    }
                    if (!arr) {
                        auto it = globalArrays_.find(inst.arg1);
                        if (it != globalArrays_.end()) arr = &it->second;
                    }
                    if (!arr) {
                        throw std::runtime_error("Runtime Error: Array '" + inst.arg1 + "' not found");
                    }
                    int idx = static_cast<int>(resolveValue(inst.arg2).asInt());
                    if (idx < 0 || idx >= static_cast<int>(arr->size())) {
                        throw std::runtime_error("Runtime Error: Array index " + std::to_string(idx) + " out of bounds for '" + inst.arg1 + "'");
                    }
                    assignValue(inst.result, (*arr)[idx]);
                    pc++;
                    break;
                }

                case Opcode::ArrayStore: {
                    std::vector<RuntimeValue>* arr = nullptr;
                    if (!callStack_.empty()) {
                        auto it = callStack_.top().localArrays.find(inst.result);
                        if (it != callStack_.top().localArrays.end()) arr = &it->second;
                    }
                    if (!arr) {
                        auto it = globalArrays_.find(inst.result);
                        if (it != globalArrays_.end()) arr = &it->second;
                    }
                    if (!arr) {
                        throw std::runtime_error("Runtime Error: Array '" + inst.result + "' not found");
                    }
                    int idx = static_cast<int>(resolveValue(inst.arg1).asInt());
                    if (idx < 0 || idx >= static_cast<int>(arr->size())) {
                        throw std::runtime_error("Runtime Error: Array index " + std::to_string(idx) + " out of bounds for '" + inst.result + "'");
                    }
                    (*arr)[idx] = resolveValue(inst.arg2);
                    pc++;
                    break;
                }
            }
        }
    } catch (const std::exception& e) {
        err_ << "\033[1;31mRuntime Exception: " << e.what() << "\033[0m\n";
        return 1;
    }

    return 0;
}

bool VirtualMachine::tryExecuteBuiltin(const std::string& name, int argCount, const std::string& resultTarget) {
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }

    auto popArgs = [&](std::vector<RuntimeValue>& args, std::vector<std::string>& argNames) {
        size_t count = static_cast<size_t>(std::max(0, argCount));
        if (paramQueue_.size() >= count) {
            args.assign(paramQueue_.end() - count, paramQueue_.end());
            paramQueue_.erase(paramQueue_.end() - count, paramQueue_.end());
        } else {
            args = paramQueue_;
            paramQueue_.clear();
        }
        if (paramNames_.size() >= count) {
            argNames.assign(paramNames_.end() - count, paramNames_.end());
            paramNames_.erase(paramNames_.end() - count, paramNames_.end());
        } else {
            argNames = paramNames_;
            paramNames_.clear();
        }
    };

    auto findArrayByName = [&](const std::string& arrName) -> std::vector<RuntimeValue>* {
        if (!callStack_.empty()) {
            auto it = callStack_.top().localArrays.find(arrName);
            if (it != callStack_.top().localArrays.end()) return &it->second;
        }
        auto it = globalArrays_.find(arrName);
        if (it != globalArrays_.end()) return &it->second;
        return nullptr;
    };

    auto assignResult = [&](const RuntimeValue& val) {
        if (!resultTarget.empty()) {
            assignValue(resultTarget, val);
        }
    };

    // Check if name is a recognized built-in
    // Math
    if (name == "borgomul" || name == "ghat" || name == "niche" || name == "upore" ||
        name == "kache" || name == "niratek" || name == "choto" || name == "boro" ||
        name == "lotto" || name == "sin_kon" || name == "cos_kon" || name == "tan_kon" ||
        name == "log_man") {
        std::vector<RuntimeValue> args;
        std::vector<std::string> names;
        popArgs(args, names);

        if (name == "borgomul") {
            assignResult(RuntimeValue(std::sqrt(args[0].asDouble())));
        } else if (name == "ghat") {
            assignResult(RuntimeValue(std::pow(args[0].asDouble(), args[1].asDouble())));
        } else if (name == "niche") {
            assignResult(RuntimeValue(static_cast<int64_t>(std::floor(args[0].asDouble()))));
        } else if (name == "upore") {
            assignResult(RuntimeValue(static_cast<int64_t>(std::ceil(args[0].asDouble()))));
        } else if (name == "kache") {
            assignResult(RuntimeValue(static_cast<int64_t>(std::llround(args[0].asDouble()))));
        } else if (name == "niratek") {
            if (args[0].isInt()) assignResult(RuntimeValue(std::abs(args[0].asInt())));
            else assignResult(RuntimeValue(std::fabs(args[0].asDouble())));
        } else if (name == "choto") {
            if (args[0].isInt() && args[1].isInt()) assignResult(RuntimeValue(std::min(args[0].asInt(), args[1].asInt())));
            else assignResult(RuntimeValue(std::min(args[0].asDouble(), args[1].asDouble())));
        } else if (name == "boro") {
            if (args[0].isInt() && args[1].isInt()) assignResult(RuntimeValue(std::max(args[0].asInt(), args[1].asInt())));
            else assignResult(RuntimeValue(std::max(args[0].asDouble(), args[1].asDouble())));
        } else if (name == "lotto") {
            assignResult(RuntimeValue(static_cast<double>(std::rand()) / (static_cast<double>(RAND_MAX) + 1.0)));
        } else if (name == "sin_kon") {
            assignResult(RuntimeValue(std::sin(args[0].asDouble())));
        } else if (name == "cos_kon") {
            assignResult(RuntimeValue(std::cos(args[0].asDouble())));
        } else if (name == "tan_kon") {
            assignResult(RuntimeValue(std::tan(args[0].asDouble())));
        } else if (name == "log_man") {
            assignResult(RuntimeValue(std::log(args[0].asDouble())));
        }
        return true;
    }

    // String & Length
    if (name == "dorghyo" || name == "kato" || name == "boroHater" || name == "chotoHater" ||
        name == "chhanto" || name == "chhanto_shuru" || name == "chhanto_shesh" ||
        name == "khojo" || name == "shesh_khojo" || name == "angsho" || name == "bodlo" ||
        name == "ache_text" || name == "shuru_diye" || name == "shesh_diye" ||
        name == "baro" || name == "okkhor" || name == "okkhor_code" || name == "tulona_text") {
        std::vector<RuntimeValue> args;
        std::vector<std::string> names;
        popArgs(args, names);

        if (name == "dorghyo") {
            if (!names.empty()) {
                if (auto* arr = findArrayByName(names[0])) {
                    assignResult(RuntimeValue(static_cast<int64_t>(arr->size())));
                    return true;
                }
            }
            assignResult(RuntimeValue(static_cast<int64_t>(args[0].asString().length())));
        } else if (name == "kato") {
            if (args.size() == 1) {
                assignResult(RuntimeValue(static_cast<int64_t>(args[0].asString().length())));
            } else {
                std::string s = args[0].asString();
                int64_t start = std::max<int64_t>(0, args[1].asInt());
                int64_t len = (args.size() >= 3) ? std::max<int64_t>(0, args[2].asInt() - start) : static_cast<int64_t>(s.length()) - start;
                if (start >= static_cast<int64_t>(s.length())) assignResult(RuntimeValue(""));
                else assignResult(RuntimeValue(s.substr(static_cast<size_t>(start), static_cast<size_t>(len))));
            }
        } else if (name == "boroHater") {
            std::string s = args[0].asString();
            std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
            assignResult(RuntimeValue(s));
        } else if (name == "chotoHater") {
            std::string s = args[0].asString();
            std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
            assignResult(RuntimeValue(s));
        } else if (name == "chhanto" || name == "chhanto_shuru" || name == "chhanto_shesh") {
            std::string s = args[0].asString();
            if (name == "chhanto" || name == "chhanto_shuru") {
                size_t first = s.find_first_not_of(" \t\r\n");
                s = (first == std::string::npos) ? "" : s.substr(first);
            }
            if (name == "chhanto" || name == "chhanto_shesh") {
                size_t last = s.find_last_not_of(" \t\r\n");
                s = (last == std::string::npos) ? "" : s.substr(0, last + 1);
            }
            assignResult(RuntimeValue(s));
        } else if (name == "khojo") {
            size_t pos = args[0].asString().find(args[1].asString());
            assignResult(RuntimeValue(pos == std::string::npos ? int64_t(-1) : static_cast<int64_t>(pos)));
        } else if (name == "shesh_khojo") {
            size_t pos = args[0].asString().rfind(args[1].asString());
            assignResult(RuntimeValue(pos == std::string::npos ? int64_t(-1) : static_cast<int64_t>(pos)));
        } else if (name == "angsho") {
            std::string s = args[0].asString();
            int64_t start = std::max<int64_t>(0, args[1].asInt());
            int64_t end = (args.size() >= 3) ? std::min<int64_t>(s.length(), args[2].asInt()) : static_cast<int64_t>(s.length());
            if (start >= end || start >= static_cast<int64_t>(s.length())) assignResult(RuntimeValue(""));
            else assignResult(RuntimeValue(s.substr(static_cast<size_t>(start), static_cast<size_t>(end - start))));
        } else if (name == "bodlo") {
            std::string s = args[0].asString();
            std::string oldSub = args[1].asString();
            std::string newSub = args[2].asString();
            if (!oldSub.empty()) {
                size_t pos = 0;
                while ((pos = s.find(oldSub, pos)) != std::string::npos) {
                    s.replace(pos, oldSub.length(), newSub);
                    pos += newSub.length();
                }
            }
            assignResult(RuntimeValue(s));
        } else if (name == "ache_text") {
            assignResult(RuntimeValue(args[0].asString().find(args[1].asString()) != std::string::npos));
        } else if (name == "shuru_diye") {
            const std::string s = args[0].asString();
            const std::string p = args[1].asString();
            assignResult(RuntimeValue(s.size() >= p.size() && s.compare(0, p.size(), p) == 0));
        } else if (name == "shesh_diye") {
            const std::string s = args[0].asString();
            const std::string p = args[1].asString();
            assignResult(RuntimeValue(s.size() >= p.size() && s.compare(s.size() - p.size(), p.size(), p) == 0));
        } else if (name == "baro") {
            std::string s = args[0].asString();
            int64_t count = std::max<int64_t>(0, args[1].asInt());
            std::string out;
            out.reserve(s.size() * static_cast<size_t>(count));
            for (int64_t i = 0; i < count; ++i) out += s;
            assignResult(RuntimeValue(out));
        } else if (name == "okkhor") {
            std::string s = args[0].asString();
            int64_t idx = args[1].asInt();
            if (idx >= 0 && idx < static_cast<int64_t>(s.length())) {
                assignResult(RuntimeValue(std::string(1, s[static_cast<size_t>(idx)])));
            } else {
                assignResult(RuntimeValue(""));
            }
        } else if (name == "okkhor_code") {
            std::string s = args[0].asString();
            int64_t idx = args[1].asInt();
            if (idx >= 0 && idx < static_cast<int64_t>(s.length())) {
                assignResult(RuntimeValue(static_cast<int64_t>(static_cast<unsigned char>(s[static_cast<size_t>(idx)]))));
            } else {
                assignResult(RuntimeValue(int64_t(-1)));
            }
        } else if (name == "tulona_text") {
            int cmp = args[0].asString().compare(args[1].asString());
            assignResult(RuntimeValue(int64_t(cmp < 0 ? -1 : (cmp > 0 ? 1 : 0))));
        }
        return true;
    }

    // Utility & Conversion
    if (name == "lipi" || name == "purno_sonkhya" || name == "doshomik_sonkhya" ||
        name == "dhoron" || name == "bondho_program") {
        std::vector<RuntimeValue> args;
        std::vector<std::string> names;
        popArgs(args, names);

        if (name == "lipi") {
            assignResult(RuntimeValue(args[0].toString()));
        } else if (name == "purno_sonkhya") {
            if (args[0].isString()) {
                try { assignResult(RuntimeValue(static_cast<int64_t>(std::stoll(args[0].asString())))); }
                catch (...) { assignResult(RuntimeValue(int64_t(0))); }
            } else {
                assignResult(RuntimeValue(args[0].asInt()));
            }
        } else if (name == "doshomik_sonkhya") {
            if (args[0].isString()) {
                try { assignResult(RuntimeValue(std::stod(args[0].asString()))); }
                catch (...) { assignResult(RuntimeValue(0.0)); }
            } else {
                assignResult(RuntimeValue(args[0].asDouble()));
            }
        } else if (name == "dhoron") {
            if (args[0].isInt()) assignResult(RuntimeValue("sonkha"));
            else if (args[0].isDouble()) assignResult(RuntimeValue("dosomik"));
            else if (args[0].isString()) assignResult(RuntimeValue("bakya"));
            else if (args[0].isBool()) assignResult(RuntimeValue("sotti"));
            else assignResult(RuntimeValue("shunno"));
        } else if (name == "bondho_program") {
            int code = args.empty() ? 0 : static_cast<int>(args[0].asInt());
            std::exit(code);
        }
        return true;
    }

    // File I/O (Cross-platform Windows & Linux)
    if (name == "poro" || name == "lekho" || name == "joro_lekho" || name == "ache_ki" ||
        name == "file_akar" || name == "folder_banao" || name == "muke_felo" ||
        name == "file_rename" || name == "kaj_directory") {
        std::vector<RuntimeValue> args;
        std::vector<std::string> names;
        popArgs(args, names);

        if (name == "poro") {
            std::ifstream f(args[0].asString(), std::ios::binary);
            if (!f.is_open()) {
                assignResult(RuntimeValue(""));
            } else {
                std::ostringstream ss;
                ss << f.rdbuf();
                assignResult(RuntimeValue(ss.str()));
            }
        } else if (name == "lekho" || name == "joro_lekho") {
            auto mode = (name == "joro_lekho") ? (std::ios::binary | std::ios::app) : (std::ios::binary | std::ios::trunc);
            std::ofstream f(args[0].asString(), mode);
            if (!f.is_open()) {
                assignResult(RuntimeValue(false));
            } else {
                f << args[1].asString();
                assignResult(RuntimeValue(f.good()));
            }
        } else if (name == "ache_ki") {
            std::error_code ec;
            assignResult(RuntimeValue(fs::exists(args[0].asString(), ec)));
        } else if (name == "file_akar") {
            std::error_code ec;
            auto sz = fs::file_size(args[0].asString(), ec);
            assignResult(RuntimeValue(ec ? int64_t(-1) : static_cast<int64_t>(sz)));
        } else if (name == "folder_banao") {
            std::error_code ec;
            assignResult(RuntimeValue(fs::create_directories(args[0].asString(), ec)));
        } else if (name == "muke_felo") {
            std::error_code ec;
            assignResult(RuntimeValue(fs::remove_all(args[0].asString(), ec) > 0));
        } else if (name == "file_rename") {
            std::error_code ec;
            fs::rename(args[0].asString(), args[1].asString(), ec);
            assignResult(RuntimeValue(!ec));
        } else if (name == "kaj_directory") {
            std::error_code ec;
            assignResult(RuntimeValue(fs::current_path(ec).string()));
        }
        return true;
    }

    // Time & System (Cross-platform Windows & Linux)
    if (name == "somoy" || name == "tarikh_ekhon" || name == "shomoy_ekhon" ||
        name == "process_ghum" || name == "os_naam" || name == "bibhag" ||
        name == "cpu_sonkha" || name == "poribesh" || name == "chalan") {
        std::vector<RuntimeValue> args;
        std::vector<std::string> names;
        popArgs(args, names);

        if (name == "somoy" || name == "tarikh_ekhon") {
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            assignResult(RuntimeValue(static_cast<int64_t>(ms)));
        } else if (name == "shomoy_ekhon") {
            auto sec = std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::system_clock::now().time_since_epoch()).count();
            assignResult(RuntimeValue(static_cast<int64_t>(sec)));
        } else if (name == "process_ghum") {
            int64_t ms = std::max<int64_t>(0, args[0].asInt());
            std::this_thread::sleep_for(std::chrono::milliseconds(ms));
            assignResult(RuntimeValue());
        } else if (name == "os_naam") {
#if defined(_WIN32)
            assignResult(RuntimeValue("windows"));
#elif defined(__APPLE__)
            assignResult(RuntimeValue("macos"));
#elif defined(__linux__)
            assignResult(RuntimeValue("linux"));
#else
            assignResult(RuntimeValue("unknown"));
#endif
        } else if (name == "bibhag") {
#if defined(__x86_64__) || defined(_M_X64)
            assignResult(RuntimeValue("amd64"));
#elif defined(__aarch64__) || defined(_M_ARM64)
            assignResult(RuntimeValue("arm64"));
#elif defined(__i386__) || defined(_M_IX86)
            assignResult(RuntimeValue("386"));
#else
            assignResult(RuntimeValue("unknown"));
#endif
        } else if (name == "cpu_sonkha") {
            assignResult(RuntimeValue(static_cast<int64_t>(std::thread::hardware_concurrency())));
        } else if (name == "poribesh") {
            const char* val = std::getenv(args[0].asString().c_str());
            assignResult(RuntimeValue(val ? std::string(val) : std::string("")));
        } else if (name == "chalan") {
            int rc = std::system(args[0].asString().c_str());
            assignResult(RuntimeValue(static_cast<int64_t>(rc)));
        }
        return true;
    }

    return false;
}

} // namespace banglascript
