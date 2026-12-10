#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <vector>
#include <string>

#include "Driver.h"
#include <cstdlib>
#include <stdexcept>
#include <string>

int RunCompiler(const std::string& inputPath)
{
    try
    {
        // 1. Run Lexer
        std::vector<Token> tokens = RunLexerProgram(inputPath);

        std::cout << "[SUCCESS] Lexer completed.\n";

        // 2. Run Parser
        Parser parser(tokens);
        ASTNode* ast = parser.Parse();

        if (!ast) {
            throw std::runtime_error("Parser returned empty AST.");
        }
        else {
            std::cout << "[SUCCESS] Parser completed.\n";
        }

        // 3. Run Semantic Analysis
        Program* program = dynamic_cast<Program*>(ast);

        if (!program) {
            throw std::runtime_error("[ERROR] Root node is not a Program.");
        }

        SemAnalysis sA(program);

        if (!runSemTests(program, sA)) {
            for (const std::string& message : sA.getErrorMessages()) {
                std::cerr << message << "\n";
            }
            throw std::runtime_error("[ERROR] Source code has errors");
        }
        else {
            std::cout << "[SUCCESS] Semantic analysis completed.\n";
        }

        // 4. Run Code Generator

        std::string cppPath = GenerateCode(program);

        std::cout << "[SUCCESS] Code generation completed.\n";

        // 5. Final confirmation
        std::cout << "\nCompilation completed successfully!\n";
        std::cout << "C++ output file: " << cppPath << "\n";

        //6. Run CLANG
        #ifdef _WIN32
            const std::string outExe = "output.exe";
            const std::string runCmd = "output.exe";
        #else
            const std::string outExe = "./output.exe";
            const std::string runCmd = "./output.exe";
        #endif

        const char* cxxEnv = std::getenv("CXX");
        std::string cxx = cxxEnv ? cxxEnv : "clang++";

        std::cout << "CLANG Compiling\n";
        int compileResult = std::system(
            (cxx + " -std=c++17 \"" + cppPath + "\" -o " + outExe).c_str());
        if (compileResult != 0) { std::cerr << "CLANG Failed\n"; return 1; }

        std::cout << "CLANG Passed\nRunning...\n\n";
        return std::system(runCmd.c_str());

    }
    catch (const std::exception& e)
    {
        std::cerr << "[ERROR] Compilation failed: " << e.what() << "\n";
        return 1;
    }
}
