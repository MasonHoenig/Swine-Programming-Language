// An example test suite file
#include "../Run_Tests.h"
#include "../../Source Code/Lexer/Lexer.cpp"
// Return the number of tests passed and failed. All error reporting should be handled by adding the error message to the provided vector.
testReturn lexerTests(){
    testReturn passFail; //If you come up with a better name, feel free to change it.
    passFail.passed = 0;
    passFail.failed = 0;

    std::vector<Token> test1 = RunLexerProgram("Lexer/textProgram.txt");
    for (int i = 0; i < test1.size(); i++) {
        if (test1[i].type == TokenType::UNKNOWN) {
            passFail.failed++;
            passFail.errorMessages.push_back("Lexer Test 1: Unknown token found: " + test1[i].value);
            break;
        }
        if (i == test1.size() - 1) {
            passFail.passed++;
        }
    }

    std::vector<Token> test2 = RunLexerProgram("Lexer/textProgram2.txt");
    for (int i = 0; i < test2.size(); i++) {
        if (test2[i].type == TokenType::UNKNOWN) {
            passFail.failed++;
            passFail.errorMessages.push_back("Lexer Test 2: Unknown token found: " + test2[i].value);
            break;
        }
        if (i == test2.size() - 1) {
            passFail.passed++;
        }
    }

    std::vector<Token> test3 = RunLexerProgram("Lexer/textProgram3.txt");
    for (int i = 0; i < test3.size(); i++) {
        if (test3[i].type == TokenType::UNKNOWN) {
            passFail.failed++;
            passFail.errorMessages.push_back("Lexer Test 3: Unknown token found: " + test3[i].value);
            break;
        }
        if (i == test3.size() - 1) {
            passFail.passed++;
        }
    }

    std::vector<Token> test4 = RunLexerProgram("Lexer/textProgram4.txt");
    for (int i = 0; i < test4.size(); i++) {
        if (test4[i].type == TokenType::UNKNOWN) {
            passFail.failed++;
            passFail.errorMessages.push_back("Lexer Test 4: Unknown token found: " + test4[i].value);
            break;
        }
        if (i == test4.size() - 1) {
            passFail.passed++;
        }
    }

    //Running this test will terminate the program because it is supposed to fail. So, I commented it out for now. Uncomment it if you want to test it.
    /*std::vector<Token> test5 = RunLexerProgram("Lexer/textProgram5.txt");
    for (int i = 0; i < test5.size(); i++) {
        if (test5[i].type == TokenType::UNKNOWN) {
            passFail.passed++;
            break;
        }
        if (i == test5.size() - 1) {
            passFail.failed++;
            passFail.errorMessages.push_back("This code isn't supposed to work!");
        }
    }*/

    //Running this test will terminate the program because it is supposed to fail. So, I commented it out for now. Uncomment it if you want to test it.
    /*std::vector<Token> test6 = RunLexerProgram("Lexer/textProgram6.txt");
    for (int i = 0; i < test6.size(); i++) {
        if (test6[i].type == TokenType::UNKNOWN) {
            passFail.passed++;
            break;
        }
        if (i == test6.size() - 1) {
            passFail.failed++;
            passFail.errorMessages.push_back("This code isn't supposed to work!");
        }
    }*/

    passFail.errorMessages.push_back(""); //Add an empty string to the error vector.
    return passFail;
}