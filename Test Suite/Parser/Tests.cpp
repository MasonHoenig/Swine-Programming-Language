// Parser test file
#include "../Run_Tests.h"
#include "../../Source Code/Parser/Parser.h"
#include <iostream>

testReturn parserTests(){
    int passed = 0;
    int failed = 0;
    std::vector<std::string> errors = {};
    SourceLocation loc = {1, 1, 0};

    std::vector<Token> mockTokens = {
        // Variable Declaration: variable number x = 5;
        Token(TokenType::Keyword, "variable", loc),
        Token(TokenType::VarType, "number", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Integer, "5", loc),
        Token(TokenType::Semicolon, ";", loc),

        // Constant Variable Declaration: constant variable decimal pi = 3.14;
        Token(TokenType::Keyword, "constant", loc),
        Token(TokenType::Keyword, "variable", loc),
        Token(TokenType::VarType, "decimal", loc),
        Token(TokenType::VarName, "pi", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Decimal, "3.14", loc),
        Token(TokenType::Semicolon, ";", loc),

        // Array Declaration: variable array number nums[3] = [1, 2, 3];
        Token(TokenType::Keyword, "variable", loc),
        Token(TokenType::Keyword, "array", loc),
        Token(TokenType::VarType, "number", loc),
        Token(TokenType::VarName, "nums", loc),
        Token(TokenType::Parentheses, "[", loc),
        Token(TokenType::Integer, "3", loc),
        Token(TokenType::Parentheses, "]", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Parentheses, "[", loc),
        Token(TokenType::Integer, "1", loc),
        Token(TokenType::Comma, ",", loc),
        Token(TokenType::Integer, "2", loc),
        Token(TokenType::Comma, ",", loc),
        Token(TokenType::Integer, "3", loc),
        Token(TokenType::Parentheses, "]", loc),
        Token(TokenType::Semicolon, ";", loc),

        // Assignment + Unary + Array Access + Math: x = -nums[0] + 10;
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Math, "-", loc),
        Token(TokenType::VarName, "nums", loc),
        Token(TokenType::Parentheses, "[", loc),
        Token(TokenType::Integer, "0", loc),
        Token(TokenType::Parentheses, "]", loc),
        Token(TokenType::Math, "+", loc),
        Token(TokenType::Integer, "10", loc),
        Token(TokenType::Semicolon, ";", loc),

        // Print Statement: print("Hello");
        Token(TokenType::Keyword, "print", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Word, "Hello", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),

        // Read Statement: read(x);
        Token(TokenType::Keyword, "read", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),

        // If / Else If / Else + English Logic (not, and, or):
        // if (not false and x == 10) { print(x); } else if (x > 5 or x < 0) { x = 0; } else { x = 1; }
        Token(TokenType::Keyword, "if", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Keyword, "not", loc),
        Token(TokenType::BoolValue, "false", loc),
        Token(TokenType::Keyword, "and", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Comparison, "==", loc),
        Token(TokenType::Integer, "10", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::Keyword, "print", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),
        Token(TokenType::Keyword, "else", loc),
        Token(TokenType::Keyword, "if", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Comparison, ">", loc),
        Token(TokenType::Integer, "5", loc),
        Token(TokenType::Keyword, "or", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Comparison, "<", loc),
        Token(TokenType::Integer, "0", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Integer, "0", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),
        Token(TokenType::Keyword, "else", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Integer, "1", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),

        // While Loop + Continue + Break:
        // while (x < 10) { x = x + 1; continue; break; }
        Token(TokenType::Keyword, "while", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Comparison, "<", loc),
        Token(TokenType::Integer, "10", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Math, "+", loc),
        Token(TokenType::Integer, "1", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Keyword, "continue", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Keyword, "break", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),

        // For Loop: for (variable number i = 0, i < 5, i = i + 1) { print(i); }
        Token(TokenType::Keyword, "for", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Keyword, "variable", loc),
        Token(TokenType::VarType, "number", loc),
        Token(TokenType::VarName, "i", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::Integer, "0", loc),
        Token(TokenType::Comma, ",", loc),
        Token(TokenType::VarName, "i", loc),
        Token(TokenType::Comparison, "<", loc),
        Token(TokenType::Integer, "5", loc),
        Token(TokenType::Comma, ",", loc),
        Token(TokenType::VarName, "i", loc),
        Token(TokenType::Assign, "=", loc),
        Token(TokenType::VarName, "i", loc),
        Token(TokenType::Math, "+", loc),
        Token(TokenType::Integer, "1", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::Keyword, "print", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "i", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),

        // Function Declaration + Return:
        // function number add(variable number a, variable number b) { return a + b; }
        Token(TokenType::Keyword, "function", loc),
        Token(TokenType::VarType, "number", loc),
        Token(TokenType::VarName, "add", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Keyword, "variable", loc),
        Token(TokenType::VarType, "number", loc),
        Token(TokenType::VarName, "a", loc),
        Token(TokenType::Comma, ",", loc),
        Token(TokenType::Keyword, "variable", loc),
        Token(TokenType::VarType, "number", loc),
        Token(TokenType::VarName, "b", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::Keyword, "return", loc),
        Token(TokenType::VarName, "a", loc),
        Token(TokenType::Math, "+", loc),
        Token(TokenType::VarName, "b", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),

        // [Function Call (ExpressionStatement): add(x, 2);
        Token(TokenType::VarName, "add", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Comma, ",", loc),
        Token(TokenType::Integer, "2", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),

        // Swine Node + OptionSet + Option + Goto + Nested If:
        // Node Castle { print("Enter?"); OptionSet { Option("Go in") -> Goto Dungeon; if (x == 1) { Option("Stay"); } } }
        Token(TokenType::Keyword, "Node", loc),
        Token(TokenType::VarName, "Castle", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::Keyword, "print", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Word, "Enter?", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Keyword, "OptionSet", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::Keyword, "Option", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Word, "Go in", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Math, "-", loc),
        Token(TokenType::Comparison, ">", loc),
        Token(TokenType::Keyword, "Goto", loc),
        Token(TokenType::VarName, "Dungeon", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Keyword, "if", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::VarName, "x", loc),
        Token(TokenType::Comparison, "==", loc),
        Token(TokenType::Integer, "1", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Parentheses, "{", loc),
        Token(TokenType::Keyword, "Option", loc),
        Token(TokenType::Parentheses, "(", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Word, "Stay", loc),
        Token(TokenType::Quote, "\"", loc),
        Token(TokenType::Parentheses, ")", loc),
        Token(TokenType::Semicolon, ";", loc),
        Token(TokenType::Parentheses, "}", loc),
        Token(TokenType::Parentheses, "}", loc),
        Token(TokenType::Parentheses, "}", loc),

        Token(TokenType::EndFileMarker, "EOF", loc)
    };

    //Parse the program

    Parser myParser(mockTokens);
    ASTNode* root = myParser.Parse();
    Program* prog = dynamic_cast<Program*>(root);

    // Helper function to check each top level AST node

    auto checkNode = [&](size_t index, const std::string& testName, const std::string& expectedOutput){
        if (!prog || index >= prog->declarations.size()){
            failed += 1;
            errors.push_back("Parser Test (" + testName + ") failed: node missing from AST");
            return;
        }

        std::string actualOutput = myParser.PrintTree(prog->declarations[index]);

        if (actualOutput == expectedOutput){
            passed += 1;
        }else{
            failed += 1;
            errors.push_back("Parser Test (" + testName + ") output does not match");
        }
    };

    //syntax erros
    if (myParser.getDiagnostics().empty()){
        passed += 1;
    } else {
        failed += 1;
        errors.push_back("Parser Test failed: Unexpected syntax error");
    }

    checkNode(0, "Variable Declaration", R"(└── VariableDeclaration
    ├── Type: number
    ├── Identifier: x
    └── Initializer: LiteralExpression
        └── Value: 5)");

    checkNode(1, "Constant Variable Declaration", R"(└── VariableDeclaration
    ├── Modifier: constant
    ├── Type: decimal
    ├── Identifier: pi
    └── Initializer: LiteralExpression
        └── Value: 3.14)");
    
    checkNode(2, "Array Declaration", R"(└── ArrayDeclaration
    ├── Type: number
    ├── Identifier: nums
    ├── Size: LiteralExpression
        └── Value: 3
    └── Elements: 
        LiteralExpression
        └── Value: 1
        LiteralExpression
        └── Value: 2
        LiteralExpression
        └── Value: 3
)");

    checkNode(3, "Assignment + Unary + Array Access", R"(└── AssignmentStatement
    ├── Identifier: x
    └── Value: 
        BinaryExpression
        ├── Left: UnaryExpression
        ├── Operator: -
        └── Right: ArrayAccessExpression
        ├── ArrayName: nums
        └── Index: LiteralExpression
        └── Value: 0        ├── Operator: +
        └── Right: LiteralExpression
        └── Value: 10)");

    checkNode(4, "Print Statement", R"(└── PrintStatement
    └── Value: LiteralExpression
        └── Value: Hello
)");

    checkNode(5, "Read Statement", R"(ReadStatement
    └── Variable: IdentifierExpression (x)
)");

    checkNode(6, "If / Else If / Else + Logic", R"(└── IfStatement
    ├── Condition: 
        BinaryExpression
        ├── Left: UnaryExpression
        ├── Operator: not
        └── Right: LiteralExpression
        └── Value: false        ├── Operator: and
        └── Right: BinaryExpression
        ├── Left: IdentifierExpression (x)
        ├── Operator: ==
        └── Right: LiteralExpression
        └── Value: 10
    ├── ThenBranch: 
        └── PrintStatement
    └── Value: IdentifierExpression (x)

    └── ElseBranch: 
        └── IfStatement
    ├── Condition: 
        BinaryExpression
        ├── Left: BinaryExpression
        ├── Left: IdentifierExpression (x)
        ├── Operator: >
        └── Right: LiteralExpression
        └── Value: 5        ├── Operator: or
        └── Right: BinaryExpression
        ├── Left: IdentifierExpression (x)
        ├── Operator: <
        └── Right: LiteralExpression
        └── Value: 0
    ├── ThenBranch: 
        └── AssignmentStatement
    ├── Identifier: x
    └── Value: 
        LiteralExpression
        └── Value: 0    └── ElseBranch: 
        └── AssignmentStatement
    ├── Identifier: x
    └── Value: 
        LiteralExpression
        └── Value: 1)");

    checkNode(7, "While Loop + Continue + Break", R"(└── WhileLoop
    ├── Condition: 
    │   BinaryExpression
        ├── Left: IdentifierExpression (x)
        ├── Operator: <
        └── Right: LiteralExpression
        └── Value: 10    └── Body: 
        └── AssignmentStatement
    ├── Identifier: x
    └── Value: 
        BinaryExpression
        ├── Left: IdentifierExpression (x)
        ├── Operator: +
        └── Right: LiteralExpression
        └── Value: 1        └── ContinueStatement
        └── BreakStatement
)");

    checkNode(8, "For Loop", R"(└── ForLoop
    ├── Init: 
        └── VariableDeclaration
    ├── Type: number
    ├── Identifier: i
    └── Initializer: LiteralExpression
        └── Value: 0    ├── Condition: 
        BinaryExpression
        ├── Left: IdentifierExpression (i)
        ├── Operator: <
        └── Right: LiteralExpression
        └── Value: 5
    ├── Update: 
        └── AssignmentStatement
    ├── Identifier: i
    └── Value: 
        BinaryExpression
        ├── Left: IdentifierExpression (i)
        ├── Operator: +
        └── Right: LiteralExpression
        └── Value: 1    └── Body: 
        └── PrintStatement
    └── Value: IdentifierExpression (i)

)");

    checkNode(9, "Function Declaration + Return", R"(└── FunctionDeclaration (add)
    ├── ReturnType: number
    ├── Parameters: 
    │   number a
    │   number b
    └── Body: 
        └── ReturnStatement
    └── Value: 
        BinaryExpression
        ├── Left: IdentifierExpression (a)
        ├── Operator: +
        └── Right: IdentifierExpression (b)
)");

    checkNode(10, "Function Call Statement", R"(└── ExpressionStatement
    └── Expression: 
        FunctionCallExpression (add)
        └── Arguments: 
            IdentifierExpression (x)

            LiteralExpression
        └── Value: 2
)");

    checkNode(11, "Swine Node + OptionSet + Goto", R"(└── NodeDeclaration (Castle)
    └── Body: 
        └── PrintStatement
    └── Value: LiteralExpression
        └── Value: Enter?
        └── OptionSetStatement
    └── Options: 
        └── OptionStatement
    ├── Text: LiteralExpression
        └── Value: Go in
    └── Transition: 
        └── GotoStatement (Dungeon)
        └── IfStatement
    ├── Condition: 
        BinaryExpression
        ├── Left: IdentifierExpression (x)
        ├── Operator: ==
        └── Right: LiteralExpression
        └── Value: 1
    ├── ThenBranch: 
        └── OptionStatement
    ├── Text: LiteralExpression
        └── Value: Stay
)");

    testReturn passFail;
    passFail.passed = passed;
    passFail.failed = failed;
    passFail.errorMessages = errors;
    return passFail;
}