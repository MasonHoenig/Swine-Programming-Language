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

        Program* program = dynamic_cast<Program*>(ast);
        if (!program) {
            throw std::runtime_error("AST root is not a Program.");
        }

        std::cout << "[SUCCESS] Parser completed.\n";

        // 3. Run Semantic Analysis
        SemAnalysis sem(program);
        if (!sem.Analysis()) {
            throw std::runtime_error("Semantic analysis failed.");
        }
        std::cout << "[SUCCESS] Semantic analysis completed.\n";

        // 4. Run Code Generator

        std::string cppPath = GenerateCode(program);

        std::cout << "[SUCCESS] Code generation completed.\n";

        // 5. Final confirmation
        std::cout << "\nCompilation completed successfully!\n";
        std::cout << "C++ output file: " << cppPath << "\n";

        //6.  CLANG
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
