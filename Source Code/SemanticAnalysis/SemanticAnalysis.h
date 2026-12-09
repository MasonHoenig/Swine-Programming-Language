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
        std::vector<std::string> fMessage;
        std::stack<std::unordered_map<std::string, std::string>> Scope;//in map, std::string is variable name, second std::string is the variable type
        std::unordered_map<std::string, std::string> fScope; //A scope of all the functions in the program
        std::vector<std::string> nScope; //A scope of all the nodes in the program
        bool inFunct;
        bool inLp;
        bool inNd;
        bool inOpSetSt;
        std::string lastDecTinF;

    public:

        /* Error Messages */
        void VDExError() {
            analysis = false;
            fMessage.push_back("varDec: The Declared type is not in the same as the actual type (ExpVarCheck == false)!");
        }
        
        void VDScError() {
            analysis = false;
            fMessage.push_back("varDec: The declared variable name is already in the scope (addVarTS == false)!");
        }

        void ISExError() {
            analysis = false;
            fMessage.push_back("ifSt: The actual type is not a boolean (ExpVarCheck == false)!");
        }

        void WLExError() {
            analysis = false;
            fMessage.push_back("WlSt: The actual type is not a boolean (ExpVarCheck == false)!");
        }

        void ADsExError() {
            analysis = false;
            fMessage.push_back("arDec, size Expression: The actual type is not a number (ExpVarCheck == false)!");
        }

        void ADeExError() {
            analysis = false;
            fMessage.push_back("arDec, vector Expression: The actual type is not a number (ExpVarCheck == false)!");
        }

        void ADScError() {
            analysis = false;
            fMessage.push_back("arDec: The declared variable name is already in the scope (addVarTS == false)!");
        }

        void FDnScError() {
            analysis = false;
            fMessage.push_back("funDec, name: The declared variable name is already in the scope (allScopeCheck == false)!");
        }

        void FDpScError() {
            analysis = false;
            fMessage.push_back("funDec, parameter names: The declared Function name is already in the scope (allScopeCheck == false)!");
        }

        void FLBnError() {
            analysis = false;
            fMessage.push_back("fL: The types do not match in the Binary Expression (bExpCheck == false)!");
        }

        void AScError() {
            analysis = false;
            fMessage.push_back("AS: The declared variable name is already in the scope (scopeCheck== false)!");
        }

        void AExError() {
            analysis = false;
            fMessage.push_back("AS: The declared type is not the actual type (ExpVarCheck == false)!");
        }

        void ESExError() {
            analysis = false;
            fMessage.push_back("ES: The Expression Check failed, variables not the same (ExpCheck == false)!");
        }

        void PSExError() {
            analysis = false;
            fMessage.push_back("PS: The Expression Check failed, variables probably not the same (ExpCheck == false)!");
        }

        void RetSExError() {
            analysis = false;
            fMessage.push_back("RtS: The Expression Check failed, variables not the same (ExpVarCheck == false)!");
        }

        void RetSOsError() {
            analysis = false;
            fMessage.push_back("RtS: ReturnStatement called in the inccorect scope (sA.IsFunction() == false)!");
        }

        void RdScError() {
            analysis = false;
            fMessage.push_back("RdS: The declared variable name is already in the scope (allScopeCheck == false)!");
        }

        void RdError() {
            analysis = false;
            fMessage.push_back("RdS: The Expression isn't a Identifier Expression (iE = null)!");
        }

        void CSOsError() {
            analysis = false;
            fMessage.push_back("CS: ContinueStatement called in the inccorect scope (sA.IsLoop() == false)!");
        }

        void BSOsError() {
            analysis = false;
            fMessage.push_back("BS: BreakStatement called in the inccorect scope (sA.IsLoop() == false)!");
        }

        void GTScError() {
            analysis = false;
            fMessage.push_back("GTS: The declared name is already in the scope (allScopeCheck == false)!");
        }

        void GTOsError() {
            analysis = false;
            fMessage.push_back("GTS: GoToStatement called in the inccorect scope (Can only be called within OptionStatement)!");
        }

        void OSExError() {
            analysis = false;
            fMessage.push_back("OS: The Expression Check failed, variables not the same (ExpVarCheck == false)!");
        }

        void OSOsError() {
            analysis = false;
            fMessage.push_back("OS: OptionStatement called in the inccorect scope (sA.IsOpSetSt() == false)!");
        }

        void OsSOsError() {
            analysis = false;
            fMessage.push_back("OSS: OptionSetStatement called in the inccorect scope (sA.IsNode() == false)!");
        }

        void NScError() {
            analysis = false;
            fMessage.push_back("N: The declared Node name is already in the scope (allScopeCheck == false)!");
        }


        /* Other SemAnalysis functions */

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

        std::vector<std::string> getErrorMessages(){
            return fMessage;
        }

        SemAnalysis(Program* node){
            analysis = true;
            fMessage = {};
            inFunct = false;
            inLp = false;
            inNd = false;
            inOpSetSt = false;
        }
};

bool runSemTests(Program *node, SemAnalysis& sA);

bool variableDec(VariableDeclaration* node, SemAnalysis& sA);
bool ifState(IfStatement* node, SemAnalysis& sA);
bool whileLp(WhileLoop* node, SemAnalysis& sA);
bool ArrayDec(ArrayDeclaration* node, SemAnalysis& sA);
bool FunctionDec(FunctionDeclaration* node, SemAnalysis& sA);
bool forL(ForLoop* node, SemAnalysis& sA);
bool AssignState(AssignmentStatement* node, SemAnalysis& sA);
bool ExpressState(ExpressionStatement* node, SemAnalysis& sA);
bool ReturnState(ReturnStatement* node, SemAnalysis& sA);
bool printState(PrintStatement* node, SemAnalysis& sA);
bool ReadState(ReadStatement* node, SemAnalysis& sA);
bool optionState(OptionStatement* node, SemAnalysis& sA);
bool optionSetState(OptionSetStatement* node, SemAnalysis& sA);
bool nodeDec(NodeDeclaration* node, SemAnalysis& sA);
