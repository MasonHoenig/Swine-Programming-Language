#pragma once
#include <vector>
#include <iostream>
#include <string>
#include <stack>
#include <unordered_map>
#include "../Lexer/Lexer.h" // Get Token Class
#include "../Parser/AST.h"  // Get AST class

class SemAnalysis {
    private:
        bool analysis;
        ASTNode node;
        std::string fMessage;
        std::stack<std::unordered_map<std::string, std::string>> Scope;//in map, std::string is variable name, second std::string is the variable type

    public:

        void isFalse() {
            analysis = false;
            fMessage = "Semantic Analysis Error!";
        }

        bool Analysis(){ return analysis;}

        std::stack<std::unordered_map<std::string, std::string>> Sc() {
            return Scope;
        }

        SemAnalysis(Program* node);
};

bool runSemTests(Program *node);

// Add function declaration so that it can be used in cpp file
bool variableDec(VariableDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool ifState(IfStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool whileLp(WhileLoop* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool ArrayDec(ArrayDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool FunctionDec(FunctionDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool forL(ForLoop* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool AssignState(AssignmentStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool ReturnState(ReturnStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool ContinueState(ContinueStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool printState(PrintStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool ReadState(ReadStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool BreakState(BreakStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool GotoState(GotoStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool optionState(OptionStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool optionSetState(OptionSetStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool nodeDec(NodeDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope);
bool scopeVarCheck(std::string decT, std::string name, std::stack<std::unordered_map<std::string, std::string>> scope);