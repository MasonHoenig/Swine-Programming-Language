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
        std::string varDecType;
        std::string varName;
        std::string arrayDecType;

    public:

        void saveVarName(std::string name){
            varName = name;
        }

        void addVarType(std::string decT){
            varDecType = decT;
        }

        void addarrayType(std::string decT){
            arrayDecType = decT;
        }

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

        /*  Binary Expression Errors  */
        void bE1(){
            fMessage.push_back("Left side: Identifier Expression scope check returned false!");
        }

        void bE2() {
            fMessage.push_back("Left side: Binary Expression called again returned 'false'!");
        }

        void bE3(){
            fMessage.push_back("Left Side: Function Call Expression fScopecheck returned false!");
        }

        void bE4(){
            fMessage.push_back("Left Side: Array Access Expression scope check returned false!");
        }

        void bE5(){
            fMessage.push_back("Right side: Identifier Expression scope check returned false!");
        }

        void bE6() {
            fMessage.push_back("Right side: Binary Expression called again returned 'false'!");
        }

        void bE7(){
            fMessage.push_back("Right Side: Function Call Expression fScopecheck returned false!");
        }

        void bE8(){
            fMessage.push_back("Right Side: Array Access Expression scope check returned false!");
        }

        void bE9(){
            fMessage.push_back("lType and rType compared and returned false!");
        }

        void bE10(std::string type, std::string Tt){
            std::string typeinScope = Scope.top()[varName];
            std::string error = "lType and right Token Type compared and returned false! type: " + type + " TokenType: " + Tt + " Var Type in actual scope: " + typeinScope;
            fMessage.push_back(error);
        }   

        void bE11(){
            fMessage.push_back("rType and left Token Type compared and returned false!");
        }

        void bE12(){
            fMessage.push_back("Left Token type compared to Right Token type and returned false!");
        }


        /*  Expression Variable Check Errors */
        void evE1(std::string t, std::string decT){
            std::string error = "Literal Expression: the declared type is different compared to the actual Token Type! Token Type: " + t + " DecT: " + decT;
            fMessage.push_back(error);
        }

        void evE2() {
            fMessage.push_back("Identifier Expression: ran All scope check and returned false!");
        }

        void evE3(){
            fMessage.push_back("Identifier Expression: the declared type did not equal the Name Type in the scope!");
        }

        void evE4(){
            fMessage.push_back("BinaryExpression: bExpCheck returned false!");
        }

        void evE5(){
            fMessage.push_back("UnaryExpression: op is 'not' and the decT is not a 'boolean'!");
        }

        void evE6(){
            fMessage.push_back("UnaryExpression: op isn't 'not' and decT isn't a 'number'!");
        }

        void evE7(){
            fMessage.push_back("UnaryExpression: ExpVarCheck for uE->right returned false!");
        }

        void evE8(){
            fMessage.push_back("FunctionCallExpression: fScope check returned false!");
        }

        void evE9(){
            fMessage.push_back("FunctionCallExpression: the DecT doesn't equal the fScope actual type!");
        }

        void evE10(){
            fMessage.push_back("ArrayAccessExpression: the all scope check for the name returned false!");
        }

        void evE11(){
            fMessage.push_back("ArrayAccessExpression: the DecT doesn't equal the name type in the scope!");
        }

        void evE12(){
            fMessage.push_back("ArrayAccessExpression: the ExpVarCheck of aE->index returned false!");
        }



        /*  Expression Check Errors */
        void eE1(){
            fMessage.push_back("LiteralExpression: the actual Token type isn't a decimal, number, word, or boolean!");
        }

        void eE2() {
            fMessage.push_back("IdentifierExpression: all scope check was ran and returned false!");
        }

        void eE3(){
            fMessage.push_back("BinaryExpression: bExpCheck returned false!");
        }

        void eE4(){
            fMessage.push_back("UnaryExpression: ExpCheck of uE->right returned false!");
        }

        void eE5(){
            fMessage.push_back("FunctionCallExpression: fscope check ran and returned false!");
        }

        void eE6(){
            fMessage.push_back("FunctionCallExpression: type in the scope isn't a decimal, number, word, boolean, or void!");
        }

        void eE7(){
            fMessage.push_back("ArrayAccessExpression: all scope check ran and returned false!");
        }

        void eE8(std::string t){
            std::string error = "ArrayAccessExpression: type in the scope isn't a decimal, number, word, or boolean! type: " + t + " Actual declared array type: " + arrayDecType;
            fMessage.push_back(error);
        }

        void eE9(){
            fMessage.push_back("ArrayAccessExpression: ExpVarCheck for aE->index returned false!");
        }


        /* Other SemAnalysis functions */

        void addScope() {
            std::unordered_map<std::string, std::string> m;
            Scope.push(m);
        }

        void addToScope(std::string name, std::string type){
            Scope.top()[name] = type;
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
            std::unordered_map<std::string, std::string> m;
            Scope.push(m);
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
