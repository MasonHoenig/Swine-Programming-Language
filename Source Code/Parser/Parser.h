#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include "AST.h"

class ParseError : public std::runtime_error {
public:
    ParseError(const std::string& msg) : std::runtime_error(msg) {}
};

class Parser{

private:
    std::vector<Token> tokens;
    size_t currentIndex; // Store exact position

    std::vector<std::string> diagnostics;

    Token peek(); // Return the token we are looking at, does not consume
    Token peekNext(); // Returns the NEXT token
    Token advance(); // Consume the current token and move index forward

    bool isAtEnd(); // Check if we are out of tokens

    bool match(TokenType expectedType); // Check if current token matches expected type, consumes, if not throws error

    void error(const std::string& message);
    void synchronize();

    Program* parseProgram(); 

    //Statements Parsing
    Statement* parseStatement();
    VariableDeclaration* parseVariableDeclaration();
    IfStatement* parseIfStatement();
    WhileLoop* parseWhileLoop();
    ArrayDeclaration* parseArrayDeclaration();
    FunctionDeclaration* parseFunctionDeclaration();
    ForLoop* parseForLoop();
    AssignmentStatement* parseAssignment();
    PrintStatement* parsePrintStatement();
    ReadStatement* parseReadStatement(); // Ex: read() or read(x)
    BreakStatement* parseBreakStatement();
    ReturnStatement* parseReturnStatement();
    OptionStatement* parseOptionStatement();
    GotoStatement* parseGotoStatement();
    ContinueStatement* parseContinueStatement();

    //Swine Specific Parsing
    NodeDeclaration* parseNodeDeclaration(); // Ex: Node Castle { ... }
    OptionSetStatement* parseOptionSet(); // Ex: OptionSet { Option(...) -> Goto ...}

    //Expressions Parsing
    Expression* parseExpression();
    Expression* parseComparison();
    Expression* parseArithmetic();
    Expression* parseLogical();

    Expression* parseUnary(); 

    Expression* parsePrimary(); // For Literals

public:

    // Constructor takes token stream from the Lexer
    Parser(const std::vector<Token>& inputTokens);

    // The main entry point that starts the recursive descent 
    ASTNode* Parse();

    // Dumps AST into string for tests 
    std::string PrintTree(ASTNode* root);

    std::vector<std::string> getDiagnostics() const { return diagnostics; }

};