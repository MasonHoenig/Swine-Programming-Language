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
        std::unordered_map<std::string, std::string> fScope; //A scope of all the functions in the program
        std::vector<std::string> nScope; //A scope of all the nodes in the program
        bool inFunct;
        bool inLp;
        bool inNd;
        bool inOpSetSt;
        std::string lastDecTinF;

    public:

        void isFalse() {
            analysis = false;
            fMessage = "Semantic Analysis Error!";
        }

        void addScope() {
            std::unordered_map<std::string, std::string> m;
            Scope.push(m);
        }

        void addToScope(std::string name, std::string type){
            std::unordered_map<std::string, std::string> m = Scope.top();
            m[name] = type;
        }

        void addTofScope(std::string name, std::string type){
            fScope[name] = type;
            lastDecTinF = type;
        }

        void addTonScope(std::string name){
            nScope.push_back(name);
        }

        void inFunction() {
            inFunct = true;
            addScope();
        }
        void outFunction() {
            inFunct = false;
            Scope.pop();
        }

        void inLoop() {
            inLp = true;
            addScope();
        }
        void outLoop() {
            inLp = false;
            Scope.pop();
        }

        void inNode() {
            inNd = true;
            addScope();
        }
        void outNode() {
            inNd = false;
            Scope.pop();
        }

        void inOptionSet() {
            inOpSetSt = true;
            addScope();
        }
        void outOptionSet() {
            inOpSetSt = false;
            Scope.pop();
        }

        bool Analysis(){ return analysis;}
        bool IsFunction(){ return inFunct;}
        bool IsLoop(){ return inLp;}
        bool IsNode(){ return inNd;}
        bool IsOpSetSt(){ return inOpSetSt;}
        std::string LastTypeinFunction(){ return lastDecTinF;}

        ASTNode getNode(){
            return node;
        }

        std::stack<std::unordered_map<std::string, std::string>> getScope() {
            return Scope;
        }

        std::unordered_map<std::string, std::string> getfScope(){
            return fScope;
        }

        std::vector<std::string> getnScope(){
            return nScope;
        }

        SemAnalysis(Program* node){
            inFunct = false;
            inLp = false;
            inNd = false;
            inOpSetSt = false;
        };
};

bool runSemTests(Program *node);

bool variableDec(VariableDeclaration* node, SemAnalysis sA);
bool ifState(IfStatement* node, SemAnalysis sA);
bool whileLp(WhileLoop* node, SemAnalysis sA);
bool ArrayDec(ArrayDeclaration* node, SemAnalysis sA);
bool FunctionDec(FunctionDeclaration* node, SemAnalysis sA);
bool forL(ForLoop* node, SemAnalysis sA);
bool AssignState(AssignmentStatement* node, SemAnalysis sA);
bool ExpressState(ExpressionStatement* node, SemAnalysis sA);
bool ReturnState(ReturnStatement* node, SemAnalysis sA);
bool printState(PrintStatement* node, SemAnalysis sA);
bool ReadState(ReadStatement* node, SemAnalysis sA);
bool optionState(OptionStatement* node, SemAnalysis sA);
bool optionSetState(OptionSetStatement* node, SemAnalysis sA);
bool nodeDec(NodeDeclaration* node, SemAnalysis sA);
