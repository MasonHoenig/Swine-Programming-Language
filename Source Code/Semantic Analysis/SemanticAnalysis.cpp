#include "SemanticAnalysis.h"

/*

    NOTE: The biggest problem currently is making sure changes stay
    Putting pointers instead is something that needs to be done

*/



//Test Stuff
bool SemTests(std::vector<Statement*> node, SemAnalysis sA){
    //grabbing the scope
    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();

    for(int i = 0; i < node.size();i++)
    {
        Statement* s = node.at(i);
        if(VariableDeclaration* vD = dynamic_cast<VariableDeclaration*>(s))
        {
            if(!variableDec(vD, sA, scope)) {return false;}
        }
        else if(IfStatement* iS = dynamic_cast<IfStatement*>(s))
        {
            sA.inLoop();
            if(!ifState(iS, sA, scope)) {sA.outLoop(); return false;}
            sA.outLoop();
        }
        else if(WhileLoop* wL = dynamic_cast<WhileLoop*>(s))
        {
            sA.inLoop();
            if(!whileLp(wL, sA, scope)) {sA.outLoop(); return false;}
            sA.outLoop();
        }
        else if(ArrayDeclaration* aD = dynamic_cast<ArrayDeclaration*>(s))
        {
            if(!ArrayDec(aD, sA, scope)) {return false;}
        }
        else if(FunctionDeclaration* fD = dynamic_cast<FunctionDeclaration*>(s))
        {
            sA.inFunction();
            if(!FunctionDec(fD, sA)) {sA.outFunction(); return false;}
            sA.outFunction();
        }
        else if(ForLoop* fL = dynamic_cast<ForLoop*>(s))
        {
            if(!forL(fL, sA, scope)) {return false;}
        }
        else if(AssignmentStatement* aS = dynamic_cast<AssignmentStatement*>(s))
        {
            if(!AssignState(aS, sA, scope)) {return false;}
        }
        // else if(ExpressionStatement* eS = dynamic_cast<ExpressionStatement*>(s))
        // {
        //     if(!ExpressState(eS, sA, scope)) {return false;}
        // }
        else if(ReturnStatement* rS = dynamic_cast<ReturnStatement*>(s))
        {
            if(sA.IsFunction())
            {
                if(!ReturnState(rS, sA, scope)) {return false;}
            }
            else
            {
                sA.isFalse();
                return false;
            }
        }
        else if(ContinueStatement* cS = dynamic_cast<ContinueStatement*>(s))
        {
            //evaluated here
            if(!sA.IsLoop()){
                sA.isFalse();
                return false;
            }
        }
        else if(PrintStatement* pS = dynamic_cast<PrintStatement*>(s))
        {
            if(!printState(pS, sA, scope)) {return false;}
        }
        else if(ReadStatement* rS = dynamic_cast<ReadStatement*>(s))
        {
            if(!ReadState(rS, sA, scope)) {return false;}
        }
        else if(BreakStatement* bS = dynamic_cast<BreakStatement*>(s))
        {
            //evaluated here
            if(!sA.IsLoop()){
                sA.isFalse();
                return false;
            }
        }
        //Swine Specific
        else if(GotoStatement* gTS = dynamic_cast<GotoStatement*>(s))
        {
            sA.isFalse();
            return false;
        }
        else if(OptionStatement* oS = dynamic_cast<OptionStatement*>(s))
        {
            if(sA.IsOpSetSt()){
                if(!optionState(oS, sA, scope)) {return false;}
            }
            else{
                sA.isFalse();
                return false;
            }
        }
        else if(OptionSetStatement* oSS = dynamic_cast<OptionSetStatement*>(s))
        {
            if(sA.IsNode()){
                sA.inOptionSet();
                if(!optionSetState(oSS, sA, scope)) {sA.outOptionSet(); return false;}
                sA.outOptionSet();
            }
            else{
                sA.isFalse();
                return false;
            }
        }
        else if(NodeDeclaration* nD = dynamic_cast<NodeDeclaration*>(s))
        {
            sA.inNode();
            if(!nodeDec(nD, sA, scope)) {sA.outNode(); return false;}
            sA.outNode();
        }
    }

    return true;
}

/*

    Putting this here as a note for how to do functions and swine specific:
    in SemTests call tests in order:
    FunctionDeclaration -> ReturnStatement
    NodeDeclaration -> OptionSetStatement -> OptionStatement -> GotoStatement


*/


bool runSemTests(Program* node) {
    SemAnalysis sA = SemAnalysis(node);
    std::vector<Statement*> nv = node->declarations;

    return SemTests(nv, sA);
}

//final output the ASTNode tree and a symbol table (vectors)
SemAnalysis SemanticAnalaysis(Program* node) {
    SemAnalysis sA = SemAnalysis(node);
    std::vector<Statement*> nv = node->declarations;

    SemTests(nv, sA);

    return sA;
}

/*

Functions for Statements

*/

//Comparing a string declared type and a Token's actualy type
bool compareTType(std::string dT, TokenType aT) {
    if(dT == "number") {
        if(aT != TokenType::Integer) {
            return false;
        }
    }
    else if(dT == "decimal") {
        if(aT != TokenType::Decimal) {
            return false;
        }
    }
    else if(dT == "word") {
        if(aT != TokenType::Word) {
            return false;
        }
    }
    else if(dT == "boolean") {
        if(aT != TokenType::BoolValue) {
            return false;
        }
    }
    return true;
}

//Checking to see if the left and right sides are the same variable
bool bExpCheck(BinaryExpression* b, std::stack<std::unordered_map<std::string, std::string>> scope){
    TokenType lTType;
    std::string lType;
    TokenType rTType;
    std::string rType;

    //getting left side type
    if(LiteralExpression* l = dynamic_cast<LiteralExpression*>(b->left)){
        lTType = l-> type;
    }
    else if(IdentifierExpression* l = dynamic_cast<IdentifierExpression*>(b->left)){
        if(scope.empty())
        {
            return false;
        }
        else
        {
            std::unordered_map<std::string, std::string> sMap = scope.top();
            if(!sMap.count(l->name)){
                return false;
            }
            else
            {
                lType = sMap[l->name];
            }
        }
    }
    else if(BinaryExpression* l = dynamic_cast<BinaryExpression*>(b->left)){
        if(bExpCheck(l, scope)) {} else {return false;}
    }

    //getting right side type
    if(LiteralExpression* r = dynamic_cast<LiteralExpression*>(b->right)){
        rTType = r-> type;
    }
    else if(IdentifierExpression* r = dynamic_cast<IdentifierExpression*>(b->right)){
        if(scope.empty())
        {
            return false;
        }
        else
        {
            std::unordered_map<std::string, std::string> sMap = scope.top();
            if(!sMap.count(r->name)){
                return false;
            }
            else
            {
                rType = sMap[r->name];
            }
        }
    }
    else if(BinaryExpression* r = dynamic_cast<BinaryExpression*>(b->right)){
        if(bExpCheck(r, scope)) {} else {return false;}
    }

    //comparing types
    if(lTType == TokenType::UNKNOWN) //assuming UNKNOWN is empty
    {
        if(rTType == TokenType::UNKNOWN)
        {
            if(lType == rType)
            {
                return true;
            }
        }
        else
        {
            return compareTType(lType, rTType);
        }
    }
    else
    {
        if(rTType == TokenType::UNKNOWN)
        {
            return compareTType(rType, lTType);
        }
        else
        {
            if(lTType == rTType)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }
    return false;
}



//Checking to see if one side (left) is an Integer, assumes both sides are the same varialbe
bool bIntCheck(BinaryExpression* b, std::stack<std::unordered_map<std::string, std::string>> scope) {
    //function assumes variables line up, checking to see if binary expression variables are all Integers
    TokenType lTType;
    std::string lType;

    //getting left side type, we only need one side as all variables are the same
    if(LiteralExpression* l = dynamic_cast<LiteralExpression*>(b->left)){
        lTType = l-> type;
    }
    else if(IdentifierExpression* l = dynamic_cast<IdentifierExpression*>(b->left)){
        std::unordered_map<std::string, std::string> sMap = scope.top();
        lType = sMap[l->name];
    }
    else if(BinaryExpression* l = dynamic_cast<BinaryExpression*>(b->left)){
        if(bIntCheck(l, scope)) {} else {return false;}
    }

    //comparing types
    if(lTType == TokenType::UNKNOWN) //assuming UNKNOWN is empty
    {
        if(lType == "Integer") {return true;}
    }
    else
    {
        if(lTType == TokenType::Integer) {return true;}
    }

    return false;    
}

//NOTE: May have to look at scope later
//Looking to see if a declared type is the same in an expression that is given
bool ExpVarCheck(Expression* exp, std::stack<std::unordered_map<std::string, std::string>> scope, std::string decT) {
    if(LiteralExpression* lE = dynamic_cast<LiteralExpression*>(exp))
    {
        TokenType actT = lE->type;
        
        if(!compareTType(decT, actT)) {
            return false;
        }
    }
    else if(IdentifierExpression* iE = dynamic_cast<IdentifierExpression*>(exp))
    {
        std::string n = iE->name;

        return scopeVarCheck(decT, n, scope);
    }
    else if(BinaryExpression* bE = dynamic_cast<BinaryExpression*>(exp))
    {
        if(!bExpCheck(bE, scope))
        {
            return false;
        }
    }
    else if(UnaryExpression* uE = dynamic_cast<UnaryExpression*>(exp))
    {
        std::string op = bE->op;

        if(op == "not") {
            if(decT != "boolean") {
                return false;
            }
        }
        else {
            if(decT != "Integer") {
                return false;
            }
        }

        Expression* e = uE->right;

        return ExpVarCheck(e, scope, decT);
    }
    else if(FunctionCallExpression* fE = dynamic_cast<FunctionCallExpression*>(exp))
    {
        //How Do functions work inside the scope, is it name, "function". If so how to find the type it returns?
        std::string n = fE->functionName;

        return scopeVarCheck(decT, n, scope);
    }
    else if(ArrayAccessExpression* aE = dynamic_cast<ArrayAccessExpression*>(exp))
    {
        std::string n = aE->arrayName;

        if(!scopeVarCheck(decT, n, scope)) {return false;}

        return ExpVarCheck(aE->index, scope, "Integer");
    }
}

/*

    Function Scope Checks

*/

/* Name Checks */

//looks through the whole scope to see if a name is in the scope
//This remains a copy of scope
bool scopeCheck(std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    while(!scope.empty()) {
        std::unordered_map<std::string, std::string> sMap = scope.top();
        if(sMap.count(name)){
            return true;
        }
        scope.pop();
    }
    return false;
}

//checking function scope if a function exists
bool fScopeCheck(std::string name, std::unordered_map<std::string, std::string> fScope){
    if(fScope.count(name)){
        return true;
    }
    return false;
}

//checking node scope if a node exists
bool nScopeCheck(std::string name, std::unordered_map<std::string, std::string> nScope){
    if(nScope.count(name)){
        return true;
    }
    return false;
}

/* Variable Scope Checks */

//gets type of a given name in the scope, assuming name is in the scope
//This remians a copy of scope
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

//checking if a decarled node is the same as the decalred type
bool nScopeVarCheck(std::string name, std::string decT, std::unordered_map<std::string, std::string> nScope){
    if(nScope[name] == decT){
        return true;
    }
    return false;
}

//All scopes are checked for a newly declared name
bool allScopeCheck(SemAnalysis sA, std::string name) {
    std::stack<std::unordered_map<std::string, std::string>> S = sA.getScope();
    std::unordered_map<std::string, std::string> F = sA.getfScope();
    std::unordered_map<std::string, std::string> N = sA.getnScope();

    if(!scopeCheck(name, S)) {return false;}
    if(!fScopeCheck(name, F)) {return false;}
    if(!nScopeCheck(name, N)) {return false;}
    return true;
}

//adding a created varialbe into the current scope
bool addVarTS(std::string decT, std::string name, SemAnalysis sA) {
    if(!allScopeCheck(sA, name)) {return false;}
    std::stack<std::unordered_map<std::string, std::string>> scope = sA.getScope();
    if(!scopeVarCheck(decT, name, scope)) {return false;}

    sA.addToScope(name, decT);

    return true;
}


/* 

All Statement types looked at 

*/

//good*
bool variableDec(VariableDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string decT = node->varType;
    std::string name = node->identifier;

    Expression* i = node->initializer;
    
    if(!ExpVarCheck(i, scope, decT)){
        sA.isFalse();
        return sA.Analysis();
    }

    if(!addVarTS(decT, name, sA)){
        sA.isFalse();
        return sA.Analysis();
    }

    return sA.Analysis();
}

//good
bool ifState(IfStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::unordered_map<std::string, std::string> m;
    scope.push(m);

    //compare if statement
    Expression* e = node->condition;
    if(!ExpVarCheck(e, scope, "Boolean")){
        sA.isFalse();
        return sA.Analysis();
    }

    //Comparing both then and else branches
    std::vector<Statement*> tBranch = node->thenBranch;

    std::vector<Statement*> eBranch = node->elseBranch;

    return SemTests(tBranch, sA, scope) && SemTests(eBranch, sA, scope);;
}

//good
bool whileLp(WhileLoop* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::unordered_map<std::string, std::string> m;
    scope.push(m);
    Expression* e = node->condition;

    //compare while statement
    if(!ExpVarCheck(e, scope, "Boolean")){
        sA.isFalse();
        return sA.Analysis();
    }

    //compare body
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA, scope);
}

//good
bool ArrayDec(ArrayDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string name = node->identifier;
    std::string decT = node->varType;

    //checking the size expression
    Expression* s = node->size;
    if(!ExpVarCheck(s, scope, "Integer")){
        sA.isFalse();
        return sA.Analysis();
    }

    //checking vector of ArrayAccessExpression
    std::vector<Expression*> e = node->elements;
    for(int i = 0; i < e.size();i++){
        if(!ExpVarCheck(e[i], scope, "Integer")){
            sA.isFalse();
            return sA.Analysis();
        }
    }

    //scope check
    if(!addVarTS(decT, name, scope)){
        sA.isFalse();
        return sA.Analysis();
    }
    return sA.Analysis();
}

bool FunctionDec(FunctionDeclaration* node, SemAnalysis sA) {
    //look more into where the funciton declaration is in the scope
    std::string decT = node->returnType;
    std::string name = node->name;
    std::vector<std::pair<std::string, std::string>> params = node->parameters;
    std::vector<Statement*> b = node->body;

    std::unordered_map<std::string, std::string> sMap;
    sMap.insert(params.begin(), params.end());

    return SemTests(b, sA);
    return true;
}

bool forL(ForLoop* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    // std::unordered_map<std::string, std::string> m;
    // scope.push(m);
    // VariableDeclaration* init = dynamic_cast<VariableDeclaration*>(node->initialization);
    // if (variableDec(init, sA, scope) == false) {
    //     return false;
    // }
    // BinaryExpression* bE = dynamic_cast<BinaryExpression*>(node->condition);
    // AssignmentStatement* up = dynamic_cast<AssignmentStatement*>(node->update);
    // if (AssignState(up, sA, scope) == false) {
    //     return false;
    // }
    // std::vector<Statement*> b = node->body;

    // IdentifierExpression* l = dynamic_cast<IdentifierExpression*>(bE->left);
    // LiteralExpression* r = dynamic_cast<LiteralExpression*>(bE->right);
    // TokenType rType = r->type;
    // std::string lType;

    // if(scope.empty())
    // {
    //     sA.isFalse();
    //         return sA.Analysis();
    // }
    // else
    // {
    //     std::unordered_map<std::string, std::string> sMap = scope.top();
    //     if(!sMap.count(l->name)){
    //         sA.isFalse();
    //         return sA.Analysis();
    //     }
    //     else
    //     {
    //         lType = sMap[l->name];
    //     }
    // }

    // if(compareTType(lType, rType)) {}
    // else{
    //         sA.isFalse();
    //         return sA.Analysis();
    // }

    // //compare body
    // std::unordered_map<std::string, std::string> sMap;
    // scope.push(sMap);

    // return SemTests(b, sA, scope);
    return true;
}

//good
bool AssignState(AssignmentStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string name = node->identifier;
    std::string decT;

    if(!scopeCheck(name, scope)){
        sA.isFalse();
        return sA.Analysis();
    }

    decT = getNameType(name, scope);

    Expression* v = node->value;

    if(!ExpVarCheck(v, scope, decT)){
        sA.isFalse();
        return sA.Analysis();
    }

    return sA.Analysis();
}


bool printState(PrintStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    // if(LiteralExpression* lE = dynamic_cast<LiteralExpression*>(node->value)){
        
    // }
    // else if(IdentifierExpression* iE = dynamic_cast<IdentifierExpression*>(node->value)){
    //     if(scope.empty())
    //     {
            
    //     }
    //     else
    //     {
    //         std::unordered_map<std::string, std::string> sMap = scope.top();
    //         if(!sMap.count(iE->name)){
    //             sA.isFalse();
    //             return sA.Analysis();
    //         }
    //     }
    // }
    // else if(BinaryExpression* bE = dynamic_cast<BinaryExpression*>(node->value)){
    //     if(bExpCheck(bE, scope)) {} 
    //     else {
    //         sA.isFalse();
    //         return sA.Analysis();
    //     }
    // }
    return true;
}

bool ReturnState(ReturnStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    return true;
}

//good, unless if there is a way that the read can take in something other than a string
bool ReadState(ReadStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    // Expression* v = node->Var;
    
    // if(!ExpVarCheck(node->Var, scope, "String")) {
    //     sA.isFalse();
    //     return sA.Analysis();
    // }
    return true;
}

// ---Swine Specific---
bool GotoState(GotoStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string name = node->destinationNode;

    //have to look at this
    if(!scopeVarCheck("Node", name, scope)){
        sA.isFalse();
        return sA.Analysis();
    }
}

bool optionState(OptionStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    Expression* text = node->displayText;

    if(!ExpVarCheck(text, scope, "String")) {
        sA.isFalse();
        return false;
    }

    GotoStatement* gTS = node->transition;
    return GotoState(gTS, sA, scope);
}

bool optionSetState(OptionSetStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::unordered_map<std::string, std::string> m;
    scope.push(m);
    
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA, scope);
}

bool nodeDec(NodeDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string name = node->nodeName;

    //have to add a node in the scope
    if(addVarTS("Node", name, scope)){
        sA.isFalse();
        return sA.Analysis();
    }

    std::unordered_map<std::string, std::string> m;
    scope.push(m);

    //compare body
    std::vector<Statement*> b = node->body;

    return SemTests(b, sA, scope);
}
