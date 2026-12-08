#include "SemanticAnalysis.h"

//Test Stuff
bool SemTests(std::vector<Statement*> node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope){
    bool check;
    bool function = false;

    for(int i = 0; i < node.size();i++)
    {
        Statement* s = node.at(i);
        if(VariableDeclaration* vD = dynamic_cast<VariableDeclaration*>(s))
        {
            if(!variableDec(vD, sA, scope)) {return false;}
        }
        else if(IfStatement* iS = dynamic_cast<IfStatement*>(s))
        {
            if(!ifState(iS, sA, scope)) {return false;}
        }
        else if(WhileLoop* wL = dynamic_cast<WhileLoop*>(s))
        {
            check = whileLp(wL, sA, scope);
        }
        else if(ArrayDeclaration* aD = dynamic_cast<ArrayDeclaration*>(s))
        {
            check = ArrayDec(aD, sA, scope);
        }
        else if(FunctionDeclaration* fD = dynamic_cast<FunctionDeclaration*>(s))
        {
            check = FunctionDec(fD, sA, scope);
            function = true;
        }
        else if(ForLoop* fL = dynamic_cast<ForLoop*>(s))
        {
            check = forL(fL, sA, scope);
        }
        else if(AssignmentStatement* aS = dynamic_cast<AssignmentStatement*>(s))
        {
            check = AssignState(aS, sA, scope);
        }
        // else if(ExpressionStatement* eS = dynamic_cast<ExpressionStatement*>(s))
        // {
        //     check = (eS, sA, scope);
        // }
        else if(ReturnStatement* rS = dynamic_cast<ReturnStatement*>(s))
        {
            if(function == true)
            {
                check = ReturnState(rS, sA, scope);
            }
            else
            {
                sA.isFalse();
                check = false;
            }
        }
        else if(ContinueStatement* cS = dynamic_cast<ContinueStatement*>(s))
        {
            check = ContinueState(cS, sA, scope);
        }
        else if(PrintStatement* pS = dynamic_cast<PrintStatement*>(s))
        {
            check = printState(pS, sA, scope);
        }
        else if(ReadStatement* rS = dynamic_cast<ReadStatement*>(s))
        {
            check = ReadState(rS, sA, scope);
        }
        //look into this
        else if(BreakStatement* bS = dynamic_cast<BreakStatement*>(s))
        {
            check = BreakState(bS, sA, scope);
        }
        //Swine Specific
        else if(GotoStatement* gTS = dynamic_cast<GotoStatement*>(s))
        {
            check = GotoState(gTS, sA, scope);
        }
        else if(OptionStatement* oS = dynamic_cast<OptionStatement*>(s))
        {
            check = optionState(oS, sA, scope);
        }
        else if(OptionSetStatement* oSS = dynamic_cast<OptionSetStatement*>(s))
        {
            check = optionSetState(oSS, sA, scope);
        }
        else if(NodeDeclaration* nD = dynamic_cast<NodeDeclaration*>(s))
        {
            check = nodeDec(nD, sA, scope);
        }
    }

    return check;
}

/*

    Putting this here as a note for how to do functions and swine specific:
    in SemTests call tests in order:
    FunctionDeclaration -> ReturnStatement
    NodeDeclaration -> OptionSetStatement -> OptionStatement -> GotoStatement


*/

// Add to the SemAnalysis constructor to initialize the analysis state and push a global scope onto the stack
SemAnalysis::SemAnalysis(Program* prog) : analysis(true) {
    Scope.push({});
}

bool runSemTests(Program* node) {
    SemAnalysis sA = SemAnalysis(node);
    std::stack<std::unordered_map<std::string, std::string>> S = sA.Sc();
    std::unordered_map<std::string, std::string> m;
    S.push(m);
    std::vector<Statement*> nv = node->declarations;

    return SemTests(nv, sA, S);
}

//final output the ASTNode tree and a symbol table (vectors)
SemAnalysis SemanticAnalaysis(Program* node) {
    SemAnalysis sA = SemAnalysis(node);
    std::stack<std::unordered_map<std::string, std::string>> S = sA.Sc();
    std::unordered_map<std::string, std::string> m;
    S.push(m);
    std::vector<Statement*> nv = node->declarations;

    SemTests(nv, sA, S);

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
    TokenType lTType = TokenType::UNKNOWN;  // assign a default value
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
        std::string n = fE->functionName;

        return scopeVarCheck(decT, n, scope);
    }
    else if(ArrayAccessExpression* aE = dynamic_cast<ArrayAccessExpression*>(exp))
    {
        std::string n = aE->arrayName;

        if(!scopeVarCheck(decT, n, scope)) {return false;}

        return ExpVarCheck(aE->index, scope, "Integer");
    }

    return true;
}

//looks through the whole scope to see if a name is in the scope
bool scopeNameCheck(std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    while(!scope.empty()) {
        std::unordered_map<std::string, std::string> sMap = scope.top();
        if(sMap.count(name)){
            return true;
        }
        scope.pop();
    }
    return false;
}

//checking the Variable of the scope, given a declared type
bool scopeVarCheck(std::string decT, std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    if(!scopeNameCheck(name, scope)) {return false;}
    while(!scope.empty()) {
        std::unordered_map<std::string, std::string> sMap = scope.top();
        if(!(decT == sMap[name])) {
            return false;
        }
        scope.pop();
    }
    return true;
}

//adding a created varialbe into the current scope
bool addVarTS(std::string decT, std::string name, std::stack<std::unordered_map<std::string, std::string>> scope) {
    if(scopeVarCheck(decT, name, scope)) {return false;}
    std::unordered_map<std::string, std::string> sMap = scope.top();
    sMap[name] = decT;
    return true;
}


/* 

All Statement types looked at 

*/

//good
bool variableDec(VariableDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    std::string decT = node->varType;
    std::string name = node->identifier;

    Expression* i = node->initializer;
    
    if(!ExpVarCheck(i, scope, decT)){
        sA.isFalse();
        return sA.Analysis();
    }

    if(!addVarTS(decT, name, scope)){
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

bool FunctionDec(FunctionDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    //look more into where the funciton declaration is in the scope
    // std::unordered_map<std::string, std::string> m;
    // scope.push(m);
    // std::string decT = node->returnType;
    // std::string name = node->name;
    // std::vector<std::pair<std::string, std::string>> params = node->parameters;
    // std::vector<Statement*> b = node->body;

    // std::unordered_map<std::string, std::string> sMap;
    // sMap.insert(params.begin(), params.end());
    // scope.push(sMap);

    // return SemTests(b, sA, scope);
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

    Expression* v = node->value;

    if(!ExpVarCheck(v, scope, decT)){
        sA.isFalse();
        return sA.Analysis();
    }

    if(!scopeNameCheck(name, scope)){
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

bool ContinueState(ContinueStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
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

bool BreakState(BreakStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    return true;
}

// ---Swine Specific---
bool GotoState(GotoStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    return true;
}

bool optionState(OptionStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    return true;
}

bool optionSetState(OptionSetStatement* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    return true;
}

bool nodeDec(NodeDeclaration* node, SemAnalysis sA, std::stack<std::unordered_map<std::string, std::string>> scope) {
    return true;
}
