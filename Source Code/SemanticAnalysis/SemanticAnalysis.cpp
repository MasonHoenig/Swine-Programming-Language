#include "SemanticAnalysis.h"

/*

    NOTE: 
    A possible problem currently is making sure changes stay
    Putting pointers instead is something that needs to be done
    I'm not sure where to put the pointers, and leaving this
    here just in case because it could be the resaon why it
    might not work, unless if I don't remeber how pointers
    work compared to class and functions

*/


//Test Stuff
bool SemTests(std::vector<Statement*> node, SemAnalysis& sA){
    for(int i = 0; i < node.size();i++)
    {
        Statement* s = node.at(i);
        if(VariableDeclaration* vD = dynamic_cast<VariableDeclaration*>(s))
        {
            if(!variableDec(vD, sA)) {return false;}
        }
        else if(IfStatement* iS = dynamic_cast<IfStatement*>(s))
        {
            sA.inLoop();
            if(!ifState(iS, sA)) {sA.outLoop(); return false;}
            sA.outLoop();
        }
        else if(WhileLoop* wL = dynamic_cast<WhileLoop*>(s))
        {
            sA.inLoop();
            if(!whileLp(wL, sA)) {sA.outLoop(); return false;}
            sA.outLoop();
        }
        else if(ArrayDeclaration* aD = dynamic_cast<ArrayDeclaration*>(s))
        {
            if(!ArrayDec(aD, sA)) {return false;}
        }
        else if(FunctionDeclaration* fD = dynamic_cast<FunctionDeclaration*>(s))
        {
            sA.inFunction();
            if(!FunctionDec(fD, sA)) {sA.outFunction(); return false;}
            sA.outFunction();
        }
        else if(ForLoop* fL = dynamic_cast<ForLoop*>(s))
        {
            if(!forL(fL, sA)) {return false;}
        }
        else if(AssignmentStatement* aS = dynamic_cast<AssignmentStatement*>(s))
        {
            if(!AssignState(aS, sA)) {return false;}
        }
        else if(ExpressionStatement* eS = dynamic_cast<ExpressionStatement*>(s))
        {
            if(!ExpressState(eS, sA)) {return false;}
        }
        else if(ReturnStatement* rS = dynamic_cast<ReturnStatement*>(s))
        {
            if(sA.IsFunction())
            {
                if(!ReturnState(rS, sA)) {return false;}
            }
            else
            {
                sA.RetSOsError();
                return false;
            }
        }
        else if(dynamic_cast<ContinueStatement*>(s))
        {
            //evaluated here
            if(!sA.IsLoop()){
                sA.CSOsError();
                return false;
            }
        }
        else if(PrintStatement* pS = dynamic_cast<PrintStatement*>(s))
        {
            if(!printState(pS, sA)) {return false;}
        }
        else if(ReadStatement* rS = dynamic_cast<ReadStatement*>(s))
        {
            if(!ReadState(rS, sA)) {return false;}
        }
        else if(dynamic_cast<BreakStatement*>(s))
        {
            //evaluated here
            if(!sA.IsLoop()){
                sA.BSOsError();
                return false;
            }
        }
        //Swine Specific
        else if(dynamic_cast<GotoStatement*>(s))
        {
            sA.GTOsError();
            return false;
        }
        else if(OptionStatement* oS = dynamic_cast<OptionStatement*>(s))
        {
            if(sA.IsOpSetSt()){
                if(!optionState(oS, sA)) {return false;}
            }
            else{
                sA.OSOsError();
                return false;
            }
        }
        else if(OptionSetStatement* oSS = dynamic_cast<OptionSetStatement*>(s))
        {
            if(sA.IsNode()){
                sA.inOptionSet();
                if(!optionSetState(oSS, sA)) {sA.outOptionSet(); return false;}
                sA.outOptionSet();
            }
            else{
                sA.OsSOsError();
                return false;
            }
        }
        else if(NodeDeclaration* nD = dynamic_cast<NodeDeclaration*>(s))
        {
            sA.inNode();
            if(!nodeDec(nD, sA)) {sA.outNode(); return false;}
            sA.outNode();
        }
    }
    return true;
}

bool runSemTests(Program* node, SemAnalysis& sA) {
    std::vector<Statement*> nv = node->declarations;

    return SemTests(nv, sA);
}

//final output the ASTNode tree and a symbol table (vectors)
SemAnalysis RunTests(Program* node, SemAnalysis& sA) {
    std::vector<Statement*> nv = node->declarations;

    SemTests(nv, sA);

    return sA;
}



/*

    Function Scope Checks

*/

/* Name Checks */

//looks through the whole scope to see if a name is in the scope
bool scopeCheck(std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    while(!scope.empty()) {
        std::unordered_map<std::string, std::string> sMap = scope.top();
        if(sMap.count(name)){
            return false;
        }
        scope.pop();
    }
    return true;
}

//checking function scope if a function exists
bool fScopeCheck(std::string name, std::unordered_map<std::string, std::string> fScope){
    if(fScope.count(name)){
        return false;
    }
    return true;
}

//checking node scope if a node exists
bool nScopeCheck(std::string name, std::vector<std::string> nScope){
    for(int i = 0; i < nScope.size();i++)
    {
        if(nScope.at(i) == name){
            return false;
        }
    }
    return true;
}

/* Variable Scope Checks */

//gets type of a given name in the scope, assuming name is in the scope
std::string getNameType(std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    while(!scope.empty()) {
        std::unordered_map<std::string, std::string> sMap = scope.top();
        if(sMap.count(name)) {
            return sMap[name];
        }
        scope.pop();
    }
    return "";
}

//checking the Variable of the scope, given a declared type
bool scopeVarCheck(std::string decT, std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string actT = getNameType(name, scope);

    if(actT == decT){
        return true;
    }
    return false;
}

//checking if a decarled function is the same as the decalred type
bool fScopeVarCheck(std::string name, std::string decT, std::unordered_map<std::string, std::string> fScope){
    if(fScope[name] == decT){
        return true;
    }
    return false;
}

//All scopes are checked for a newly declared name
//scope checks return false if the name is already in the scope
bool allScopeCheck(SemAnalysis sA, std::string name) {
    std::stack<std::unordered_map<std::string, std::string>> S = sA.getScope();
    std::unordered_map<std::string, std::string> F = sA.getfScope();
    std::vector<std::string> N = sA.getnScope();

    if(!scopeCheck(name, S)) {return false;}
    if(!fScopeCheck(name, F)) {return false;}
    if(!nScopeCheck(name, N)) {return false;}
    return true;
}

//adding a created varialbe into the current scope
bool addVarTS(std::string decT, std::string name, SemAnalysis& sA) {
    if(!allScopeCheck(sA, name)) {return false;}

    sA.addToScope(name, decT);

    return true;
}

/*

Functions for Statements

*/

//converts a TokenType to a String
std::string TtoString(TokenType t) {
    if(t == TokenType::Integer) {
        return "number";
    }
    else if(t == TokenType::Decimal) {
        return "decimal";
    }
    else if(t == TokenType::Word) {
        return "word";
    }
    else if(t == TokenType::BoolValue) {
        return "boolean";
    }
    return "";
}

//Comparing a string declared type and a Token's actualy type
bool compareTType(std::string dT, TokenType aT) {
    std::string T = TtoString(aT);

    if(dT == T) {
        return true;
    }
    return false;
}

//This runs when their is another BinaryExpression called in a BinaryExpression
//gets the String of the type that is in the Expression, returns "False" if Variables aren't the same
std::string BEString(BinaryExpression* b, SemAnalysis& sA){
    TokenType lTType = TokenType::UNKNOWN;
    std::string lType;
    TokenType rTType = TokenType::UNKNOWN;
    std::string rType;

    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();
    std::unordered_map<std::string, std::string> fScope = sA.getfScope();

    //getting left side type
    if(LiteralExpression* l = dynamic_cast<LiteralExpression*>(b->left)){
        lTType = l->type;
    }
    else if(IdentifierExpression* l = dynamic_cast<IdentifierExpression*>(b->left)){
        if(scopeCheck(l->name, scope)) {return nullptr;}
        lType = getNameType(l->name, scope);
    }
    else if(BinaryExpression* l = dynamic_cast<BinaryExpression*>(b->left)){
        lType = BEString(l, sA);
        if(lType == "false"){
            return "false";
        }
    }
    else if(UnaryExpression* l = dynamic_cast<UnaryExpression*>(b->left)){
        std::string op = l->op;
        if(op == "not") {
            lType = "boolean";
        }
        else {
            lType = "number";
        }
    }
    else if(FunctionCallExpression* l = dynamic_cast<FunctionCallExpression*>(b->left)){
        if(fScopeCheck(l->functionName, fScope)) {return nullptr;}
        lType = fScope[l->functionName];
    }
    else if(ArrayAccessExpression* l = dynamic_cast<ArrayAccessExpression*>(b->left)){
        if(scopeCheck(l->arrayName, scope)) {return nullptr;}
        lType = getNameType(l->arrayName, scope);
    }

    //getting right side type
    if(LiteralExpression* r = dynamic_cast<LiteralExpression*>(b->right)){
        rTType = r-> type;
    }
    else if(IdentifierExpression* r = dynamic_cast<IdentifierExpression*>(b->right)){
        if(scopeCheck(r->name, scope)) {return nullptr;}
        rType = getNameType(r->name, scope);
    }
    else if(BinaryExpression* r = dynamic_cast<BinaryExpression*>(b->right)){
        rType = BEString(r, sA);
        if(rType == "false"){
            return "false";
        }
    }
    else if(UnaryExpression* r = dynamic_cast<UnaryExpression*>(b->left)){
        std::string op = r->op;
        if(op == "not") {
            rType = "boolean";
        }
        else {
            rType = "number";
        }
    }
    else if(FunctionCallExpression* r = dynamic_cast<FunctionCallExpression*>(b->left)){
        if(fScopeCheck(r->functionName, fScope)) {return nullptr;}
        lType = fScope[r->functionName];
    }
    else if(ArrayAccessExpression* r = dynamic_cast<ArrayAccessExpression*>(b->left)){
        if(scopeCheck(r->arrayName, scope)) {return nullptr;}
        lType = getNameType(r->arrayName, scope);
    }

    //comparing types
    if(lTType == TokenType::UNKNOWN) {//assuming UNKNOWN is empty
        if(rTType == TokenType::UNKNOWN){
            if(lType == rType){
                return lType;
            }
        }
        else{
            if(compareTType(lType, rTType)){
                return lType;
            }
            else{
                return "false";
            }
        }
    }
    else {
        if(rTType == TokenType::UNKNOWN){
            if(compareTType(rType, lTType)){
                return lType;
            }
            else{
                
            }
        }
        else{
            if(lTType == rTType){
                return TtoString(lTType);
            }
            else{
                return "false";
            }
        }
    }
    return "false";
}

//Checking to see if the left and right sides are the same variable
bool bExpCheck(BinaryExpression* b, SemAnalysis& sA){
    TokenType lTType = TokenType::UNKNOWN;
    std::string lType;
    TokenType rTType = TokenType::UNKNOWN;
    std::string rType;

    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();
    std::unordered_map<std::string, std::string> fScope = sA.getfScope();

    //getting left side type
    if(LiteralExpression* l = dynamic_cast<LiteralExpression*>(b->left)){
        lTType = l->type;
    }
    else if(IdentifierExpression* l = dynamic_cast<IdentifierExpression*>(b->left)){
        if(scopeCheck(l->name, scope)) {sA.bE1(); return false;}
        lType = getNameType(l->name, scope);
        sA.saveVarName(l->name);
    }
    else if(BinaryExpression* l = dynamic_cast<BinaryExpression*>(b->left)){
        lType = BEString(l, sA);
        if(lType == "false"){
            sA.bE2();
            return false;
        }
    }
    else if(UnaryExpression* l = dynamic_cast<UnaryExpression*>(b->left)){
        std::string op = l->op;
        if(op == "not") {
            lType = "boolean";
        }
        else {
            lType = "number";
        }
    }
    else if(FunctionCallExpression* l = dynamic_cast<FunctionCallExpression*>(b->left)){
        if(fScopeCheck(l->functionName, fScope)) {sA.bE3(); return false;}
        lType = fScope[l->functionName];
    }
    else if(ArrayAccessExpression* l = dynamic_cast<ArrayAccessExpression*>(b->left)){
        if(scopeCheck(l->arrayName, scope)) {sA.bE4(); return false;}
        lType = getNameType(l->arrayName, scope);
    }

    //getting right side type
    if(LiteralExpression* r = dynamic_cast<LiteralExpression*>(b->right)){
        rTType = r-> type;
    }
    else if(IdentifierExpression* r = dynamic_cast<IdentifierExpression*>(b->right)){
        if(scopeCheck(r->name, scope)) {sA.bE5(); return false;}
        rType = getNameType(r->name, scope);
    }
    else if(BinaryExpression* r = dynamic_cast<BinaryExpression*>(b->right)){
        rType = BEString(r, sA);
        if(rType == "false"){
            sA.bE6();
            return false;
        }
    }
    else if(UnaryExpression* r = dynamic_cast<UnaryExpression*>(b->left)){
        std::string op = r->op;
        if(op == "not") {
            rType = "boolean";
        }
        else {
            rType = "number";
        }
    }
    else if(FunctionCallExpression* r = dynamic_cast<FunctionCallExpression*>(b->left)){
        if(fScopeCheck(r->functionName, fScope)) {sA.bE7(); return false;}
        lType = fScope[r->functionName];
    }
    else if(ArrayAccessExpression* r = dynamic_cast<ArrayAccessExpression*>(b->left)){
        if(scopeCheck(r->arrayName, scope)) {sA.bE8(); return false;}
        lType = getNameType(r->arrayName, scope);
    }

    //comparing types
    if(lTType == TokenType::UNKNOWN) {//assuming UNKNOWN is empty
        if(rTType == TokenType::UNKNOWN){
            if(lType == rType){
                return true;
            }
            else {
                sA.bE9();
                return false;
            }
        }
        else{
            if (compareTType(lType, rTType)){
                return true;
            }
            else{
                std::string Ttype = TtoString(rTType);
                sA.bE10(lType, Ttype);
                return false;
            }
        }
    }
    else {
        if(rTType == TokenType::UNKNOWN){
            if (compareTType(rType, lTType)){
                return true;
            }
            else{
                sA.bE11();
                return false;
            }
        }
        else{
            if(lTType == rTType){
                return true;
            }
            else{
                sA.bE12();
                return false;
            }
        }
    }
}


//Looking to see if a declared type is the same in an expression that is given
bool ExpVarCheck(Expression* exp, SemAnalysis& sA, std::string decT) {
    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();
    std::unordered_map<std::string, std::string> fScope = sA.getfScope();

    if(LiteralExpression* lE = dynamic_cast<LiteralExpression*>(exp))
    {
        TokenType actT = lE->type;
        
        if(!compareTType(decT, actT)) {
            std::string t = TtoString(actT);
            sA.evE1(t, decT);
            return false;
        }
    }
    else if(IdentifierExpression* iE = dynamic_cast<IdentifierExpression*>(exp))
    {
        std::string n = iE->name;

        if(allScopeCheck(sA, n)) {sA.evE2(); return false;} 

        if(decT == getNameType(n, scope))
        {
            return true;
        }
        sA.evE3();
        return false;
    }
    else if(BinaryExpression* bE = dynamic_cast<BinaryExpression*>(exp))
    {
        //return bExpCheck(bE, sA);
        if(bExpCheck(bE, sA)){
            return true;
        }
        sA.evE4();
        return false;
    }
    else if(UnaryExpression* uE = dynamic_cast<UnaryExpression*>(exp))
    {
        std::string op = bE->op;

        if(op == "not") {
            if(decT != "boolean") {
                sA.evE5();
                return false;
            }
        }
        else {
            if(decT != "number") {
                sA.evE6();
                return false;
            }
        }

        Expression* e = uE->right;

        //return ExpVarCheck(e, sA, decT);
        if(ExpVarCheck(e, sA, decT)){
            return true;
        }
        sA.evE7();
        return false;
    }
    else if(FunctionCallExpression* fE = dynamic_cast<FunctionCallExpression*>(exp))
    {
        std::string n = fE->functionName;

        if(fScopeCheck(n, fScope)) {sA.evE8(); return false;} 

        if(decT == fScope[n])
        {
            return true;
        }
        sA.evE9();
        return false;
    }
    else if(ArrayAccessExpression* aE = dynamic_cast<ArrayAccessExpression*>(exp))
    {
        std::string n = aE->arrayName;

        if(allScopeCheck(sA, n)) {sA.evE10(); return false;} 

        if(decT != getNameType(n, scope)) {sA.evE11(); return false;}

        //return ExpVarCheck(aE->index, sA, "number");
        if(ExpVarCheck(aE->index, sA, "number")){
            return true;
        }
        sA.evE12();
        return false;
    }
    return true;
}


//Checking the expression that is a Statement / checking print statement
bool ExpCheck(Expression* exp, SemAnalysis& sA) {
    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();
    std::unordered_map<std::string, std::string> fScope = sA.getfScope();

    if(LiteralExpression* lE = dynamic_cast<LiteralExpression*>(exp))
    {
        TokenType actT = lE->type;
        
        if(compareTType("decimal", actT)) {
            return true;
        }
        else if(compareTType("number", actT)) {
            return true;
        }
        else if(compareTType("word", actT)) {
            return true;
        }
        else if(compareTType("boolean", actT)) {
            return true;
        }
        sA.eE1();
        return false;
    }
    else if(IdentifierExpression* iE = dynamic_cast<IdentifierExpression*>(exp))
    {
        std::string n = iE->name;

        if(allScopeCheck(sA, n)) {sA.eE2(); return false;} 

        return true;
    }
    else if(BinaryExpression* bE = dynamic_cast<BinaryExpression*>(exp))
    {
        //return bExpCheck(bE, sA);
        if(bExpCheck(bE, sA)){
            return true;
        }
        sA.eE3();
        return false;
    }
    else if(UnaryExpression* uE = dynamic_cast<UnaryExpression*>(exp))
    {
        Expression* e = uE->right;

        //return ExpCheck(e, sA);
        if(ExpCheck(e, sA)){
            return true;
        }
        sA.eE4();
        return false;
    }
    else if(FunctionCallExpression* fE = dynamic_cast<FunctionCallExpression*>(exp))
    {
        std::string n = fE->functionName;

        if(fScopeCheck(n, fScope)) {sA.eE5(); return false;} 

        if("decimal" == fScope[n]){
            return true;
        }
        else if("number" == fScope[n]){
            return true;
        }
        else if("word" == fScope[n]){
            return true;
        }
        else if("boolean" == fScope[n]){
            return true;
        }
        else if("void" == fScope[n]){
            return true;
        }
        sA.eE6();
        return false;
    }
    else if(ArrayAccessExpression* aE = dynamic_cast<ArrayAccessExpression*>(exp))
    {
        std::string n = aE->arrayName;

        if(allScopeCheck(sA, n)) {sA.eE7(); return false;} 

        std::string type = getNameType(n, scope);

        if("decimal" == type) {}
        else if("number" == type) {}
        else if("word" == type) {}
        else if("boolean" != type) {sA.eE8(type); return false;}

        //return ExpVarCheck(aE->index, sA, "number");
        if(ExpVarCheck(aE->index, sA, "number")){
            return true;
        }
        sA.eE9();
        return false;
    }
    return true;
}


/* 

All Statement types looked at 

*/

bool variableDec(VariableDeclaration* node, SemAnalysis& sA) {
    std::string decT = node->varType;
    std::string name = node->identifier;

    Expression* i = node->initializer;

    if(!ExpVarCheck(i, sA, decT)){
        sA.VDExError();
        return sA.Analysis();
    }

    if(!addVarTS(decT, name, sA)){
        sA.VDScError();
        return sA.Analysis();
    }

    return sA.Analysis();
}

bool ifState(IfStatement* node, SemAnalysis& sA) {
    //compare if statement
    Expression* e = node->condition;

    if(!ExpVarCheck(e, sA, "boolean")){
        sA.ISExError();
        return sA.Analysis();
    }

    //Comparing both then and else branches
    std::vector<Statement*> tBranch = node->thenBranch;

    std::vector<Statement*> eBranch = node->elseBranch;

    return SemTests(tBranch, sA) && SemTests(eBranch, sA);
}

bool whileLp(WhileLoop* node, SemAnalysis& sA) {
    Expression* e = node->condition;

    //compare while statement
    if(!ExpVarCheck(e, sA, "boolean")){
        sA.WLExError();
        return sA.Analysis();
    }

    //compare body
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA);
}

bool ArrayDec(ArrayDeclaration* node, SemAnalysis& sA) {
    std::string name = node->identifier;
    std::string decT = node->varType;

    //checking the size expression
    Expression* s = node->size;
    if(!ExpVarCheck(s, sA, "number")){
        sA.ADsExError();
        return sA.Analysis();
    }

    //checking vector of ArrayAccessExpression
    std::vector<Expression*> e = node->elements;
    for(int i = 0; i < e.size();i++){
        if(!ExpVarCheck(e[i], sA, decT)){
            sA.ADeExError();
            return sA.Analysis();
        }
    }

    //scope check
    if(!addVarTS(decT, name, sA)){
        sA.ADScError();
        return sA.Analysis();
    }
    sA.addarrayType(decT);

    return sA.Analysis();
}

bool FunctionDec(FunctionDeclaration* node, SemAnalysis& sA) {
    //look more into where the funciton declaration is in the scope
    std::string decT = node->returnType;
    std::string name = node->name;
    std::vector<std::pair<std::string, std::string>> params = node->parameters;

    if(!allScopeCheck(sA, name)) {
        sA.FDnScError();
        return false;
    }

    for(int i = 0; i < params.size();i++){
        std::pair<std::string, std::string> p = params[i];
        if(!allScopeCheck(sA, p.second)) {
            sA.FDpScError();
            return false;
        }
        sA.addToScope(p.second, p.first); //getting name, type
    }

    sA.addTofScope(name, decT);

    //checking body
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA);
}

bool forL(ForLoop* node, SemAnalysis& sA) {
    VariableDeclaration* init = dynamic_cast<VariableDeclaration*>(node->initialization);
    if (variableDec(init, sA) == false) {
        return false;
    }

    BinaryExpression* bE = dynamic_cast<BinaryExpression*>(node->condition);

    if (bExpCheck(bE, sA) == false) {
        sA.FLBnError();
        return false;
    }

    AssignmentStatement* up = dynamic_cast<AssignmentStatement*>(node->update);
    if (AssignState(up, sA) == false) {
        return false;
    }

    //compare body
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA);
}

bool AssignState(AssignmentStatement* node, SemAnalysis& sA) {
    std::string name = node->identifier;
    std::string decT;
    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();

    if(scopeCheck(name, scope)){
        sA.AScError();
        return sA.Analysis();
    }

    decT = getNameType(name, scope);

    Expression* v = node->value;

    if(!ExpVarCheck(v, sA, decT)){
        sA.AExError();
        return sA.Analysis();
    }

    return sA.Analysis();
}

bool ExpressState(ExpressionStatement* node, SemAnalysis& sA) {
    if(!ExpCheck(node->expression, sA)){
        sA.AExError();
        return false;
    }
    return true;
}

bool printState(PrintStatement* node, SemAnalysis& sA) {
    if(!ExpCheck(node->value, sA)){
        sA.PSExError();
        return false;
    }
    return true;
}

bool ReturnState(ReturnStatement* node, SemAnalysis& sA) {
    Expression* e = node->value;
    std::string decT = sA.LastTypeinFunction();

    if(!ExpVarCheck(e, sA, decT)){
        sA.RetSExError();
        return false;
    }
    return true;
}

bool ReadState(ReadStatement* node, SemAnalysis& sA) {
    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();
    if(IdentifierExpression* iE = dynamic_cast<IdentifierExpression*>(node->Var))
    {
        std::string n = iE->name;

        if(!allScopeCheck(sA, n)) {return true;}
        else {
            sA.RdScError();
            return false;
        }
    }
    sA.RdError();
    return false;
}

// ---Swine Specific---
bool GotoState(GotoStatement* node, SemAnalysis& sA) {
    std::string name = node->destinationNode;

    if(allScopeCheck(sA, name)){
        sA.GTScError();
        return false;
    }
    return true;
}

bool optionState(OptionStatement* node, SemAnalysis& sA) {
    Expression* text = node->displayText;

    if(!ExpVarCheck(text, sA, "word")) {
        sA.OSExError();
        return false;
    }

    GotoStatement* gTS = node->transition;
    return GotoState(gTS, sA);
}

bool optionSetState(OptionSetStatement* node, SemAnalysis& sA) {
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA);
}

bool nodeDec(NodeDeclaration* node, SemAnalysis& sA) {
    std::string name = node->nodeName;

    if(!allScopeCheck(sA, name)){sA.NScError(); return false;}

    sA.addTonScope(name);

    //compare body
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA);
}
