#include <iostream>
#include <string>
#include <cstdlib>
#include "parser/Driver.hpp"
#include "semantic/TypeChecker.hpp"
#include "ir/TACGenerator.hpp"
#include "optimizer/Optimizer.hpp"
#include "VirtualMachine.hpp"

#define BS_TEST_ASSERT(expr) do { \
    if (!(expr)) { \
        std::cerr << "\n\033[1;31m[TEST FAILURE] Assertion failed: " #expr " at " << __FILE__ << ":" << __LINE__ << "\033[0m" << std::endl; \
        std::exit(1); \
    } \
} while(0)

using namespace banglascript;

void test_basic_arithmetic_and_vm() {
    std::cout << "[TEST] Running Basic Arithmetic & VM Execution... " << std::flush;
    std::string code = R"(
        sonkha a = 15;
        sonkha b = 25;
        sonkha c = a + b * 2;
        dekhao(c);
    )";

    DiagnosticsEngine diag;
    Driver driver(diag);
    BS_TEST_ASSERT(driver.parseString(code, "test_arith.bs"));
    BS_TEST_ASSERT(!diag.hasErrors());

    TypeChecker tc(diag);
    BS_TEST_ASSERT(tc.check(*driver.getAST()));
    BS_TEST_ASSERT(!diag.hasErrors());

    TACGenerator tacGen;
    TACProgram tac = tacGen.generate(*driver.getAST());
    BS_TEST_ASSERT(!tac.empty());

    std::ostringstream out;
    VirtualMachine vm(std::cin, out, std::cerr);
    int exitCode = vm.execute(tac);
    BS_TEST_ASSERT(exitCode == 0);
    BS_TEST_ASSERT(out.str() == "65\n");
    std::cout << "PASSED" << std::endl;
}

void test_control_flow_and_loops() {
    std::cout << "[TEST] Running Control Flow & While Loop... " << std::flush;
    std::string code = R"(
        sonkha sum = 0;
        sonkha i = 1;
        jotokhon (i <= 5) {
            sum = sum + i;
            i = i + 1;
        }
        dekhao(sum);
    )";

    DiagnosticsEngine diag;
    Driver driver(diag);
    BS_TEST_ASSERT(driver.parseString(code, "test_loop.bs"));

    TypeChecker tc(diag);
    BS_TEST_ASSERT(tc.check(*driver.getAST()));

    TACGenerator tacGen;
    TACProgram tac = tacGen.generate(*driver.getAST());

    std::ostringstream out;
    VirtualMachine vm(std::cin, out, std::cerr);
    int exitCode = vm.execute(tac);
    BS_TEST_ASSERT(exitCode == 0);
    BS_TEST_ASSERT(out.str() == "15\n"); // 1+2+3+4+5 = 15
    std::cout << "PASSED" << std::endl;
}

void test_functions_and_recursion() {
    std::cout << "[TEST] Running Recursive Factorial Function... " << std::flush;
    std::string code = R"(
        kaj fact(sonkha n) {
            jodi (n <= 1) {
                ferot 1;
            }
            ferot n * fact(n - 1);
        }

        sonkha res = fact(5);
        dekhao(res);
    )";

    DiagnosticsEngine diag;
    Driver driver(diag);
    BS_TEST_ASSERT(driver.parseString(code, "test_recursion.bs"));

    TypeChecker tc(diag);
    BS_TEST_ASSERT(tc.check(*driver.getAST()));

    TACGenerator tacGen;
    TACProgram tac = tacGen.generate(*driver.getAST());

    std::ostringstream out;
    VirtualMachine vm(std::cin, out, std::cerr);
    int exitCode = vm.execute(tac);
    BS_TEST_ASSERT(exitCode == 0);
    BS_TEST_ASSERT(out.str() == "120\n"); // 5! = 120
    std::cout << "PASSED" << std::endl;
}

void test_bengali_unicode_keywords() {
    std::cout << "[TEST] Running Native Bengali Script Keywords... " << std::flush;
    std::string code = R"(
        সংখ্যা ক = ১০;
        সংখ্যা খ = ২০;
        যদি (ক < খ) {
            দেখাও("সফল!");
        }
    )";

    DiagnosticsEngine diag;
    Driver driver(diag);
    BS_TEST_ASSERT(driver.parseString(code, "test_bengali.bs"));

    TypeChecker tc(diag);
    BS_TEST_ASSERT(tc.check(*driver.getAST()));

    TACGenerator tacGen;
    TACProgram tac = tacGen.generate(*driver.getAST());

    std::ostringstream out;
    VirtualMachine vm(std::cin, out, std::cerr);
    int exitCode = vm.execute(tac);
    BS_TEST_ASSERT(exitCode == 0);
    BS_TEST_ASSERT(out.str() == "সফল!\n");
    std::cout << "PASSED" << std::endl;
}

void test_semantic_errors_detection() {
    std::cout << "[TEST] Running Semantic Error Diagnostics... " << std::flush;
    // 1. Undeclared variable
    {
        std::string badCode = "dekhao(undeclaredVar);";
        DiagnosticsEngine diag;
        Driver driver(diag);
        BS_TEST_ASSERT(driver.parseString(badCode));
        TypeChecker tc(diag);
        bool ok = tc.check(*driver.getAST());
        BS_TEST_ASSERT(!ok);
        BS_TEST_ASSERT(diag.hasErrors());
    }

    // 2. Type mismatch: assigning string to int
    {
        std::string badCode = "sonkha x = \"invalid\";";
        DiagnosticsEngine diag;
        Driver driver(diag);
        BS_TEST_ASSERT(driver.parseString(badCode));
        TypeChecker tc(diag);
        bool ok = tc.check(*driver.getAST());
        BS_TEST_ASSERT(!ok);
        BS_TEST_ASSERT(diag.hasErrors());
    }

    // 3. Duplicate variable in same scope
    {
        std::string badCode = "sonkha x = 1; sonkha x = 2;";
        DiagnosticsEngine diag;
        Driver driver(diag);
        BS_TEST_ASSERT(driver.parseString(badCode));
        TypeChecker tc(diag);
        bool ok = tc.check(*driver.getAST());
        BS_TEST_ASSERT(!ok);
        BS_TEST_ASSERT(diag.hasErrors());
    }
    std::cout << "PASSED" << std::endl;
}

void test_optimizer_constant_folding() {
    std::cout << "[TEST] Running TAC Optimizer (Constant Folding)... " << std::flush;
    std::string code = "sonkha x = 10 + 20 * 3;";
    DiagnosticsEngine diag;
    Driver driver(diag);
    BS_TEST_ASSERT(driver.parseString(code));
    TypeChecker tc(diag);
    BS_TEST_ASSERT(tc.check(*driver.getAST()));

    TACGenerator tacGen;
    TACProgram rawTac = tacGen.generate(*driver.getAST());

    TACOptimizer opt;
    TACProgram optTac = opt.optimize(rawTac);

    // Verify optimized TAC folded the constant expression
    bool found70 = false;
    for (const auto& inst : optTac) {
        if (inst.arg1 == "70" || inst.result == "70") {
            found70 = true;
            break;
        }
    }
    BS_TEST_ASSERT(found70);
    std::cout << "PASSED" << std::endl;
}

void test_arrays_and_banglacode_stdlib() {
    std::cout << "[TEST] Running Arrays, ghuriye, dhoro & Built-in Stdlib... " << std::flush;
    std::string code = R"(
        dhoro msg = "  BanglaScript  ";
        dhoro trimmed = chhanto(msg);
        dhoro upper = boroHater(trimmed);
        dhoro sum = 0;

        sonkha arr[4] = {10, 20, 30, 40};
        ghuriye (dhoro i = 0; i < dorghyo(arr); i = i + 1) {
            sum = sum + arr[i];
        }

        dhoro sq = kache(borgomul(144));
        dhoro pw = kache(ghat(2, 5));
        dhoro mn = choto(9, 4);
        dhoro os = os_naam();

        dekho(upper, sum, sq, pw, mn, dorghyo(trimmed), os);
    )";

    DiagnosticsEngine diag;
    Driver driver(diag);
    BS_TEST_ASSERT(driver.parseString(code));

    TypeChecker tc(diag);
    BS_TEST_ASSERT(tc.check(*driver.getAST()));

    TACGenerator tacGen;
    TACProgram tac = tacGen.generate(*driver.getAST());

    std::stringstream ss;
    VirtualMachine vm(std::cin, ss, std::cerr);
    BS_TEST_ASSERT(vm.execute(tac) == 0);

    std::string out = ss.str();
    BS_TEST_ASSERT(out.find("BANGLASCRIPT 100 12 32 4 12") != std::string::npos);
    std::cout << "PASSED" << std::endl;
}

int main() {
    std::cout << "\n============================================\n"
              << "   BanglaScript Automated Test Suite        \n"
              << "============================================\n\n";

    test_basic_arithmetic_and_vm();
    test_control_flow_and_loops();
    test_functions_and_recursion();
    test_bengali_unicode_keywords();
    test_semantic_errors_detection();
    test_optimizer_constant_folding();
    test_arrays_and_banglacode_stdlib();

    std::cout << "\n\033[1;32m>>> ALL 7 TEST SUITES PASSED CLEANLY! <<<\033[0m\n\n";
    return 0;
}
