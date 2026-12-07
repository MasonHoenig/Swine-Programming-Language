// An example test suite file
#include "../Run_Tests.h"
#include "../../Source Code/Lexer/Lexer.cpp"
// Return the number of tests passed and failed. All error reporting should be handled by adding the error message to the provided vector.
testReturn lexerTests(){
    testReturn passFail; //If you come up with a better name, feel free to change it.
    passFail.passed = 0;
    passFail.failed = 0;

    std::vector<Token> test1 = RunLexerProgram("../../Test Suite/Lexer/textProgram.txt");

    passFail.errorMessages.push_back(""); //Add an empty string to the error vector.
    return passFail;
}