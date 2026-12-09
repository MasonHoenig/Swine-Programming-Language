#include "Parser.h"
#include <stdexcept>
#include <sstream>
#include <string>
#include <vector>

//Constructor and Traversal

Parser::Parser(const std::vector<Token>& inputTokens) {
    tokens = inputTokens;
    currentIndex = 0;
}

bool Parser::isAtEnd() {
    //We are at end if out of bounds, OR if current token is EOF
    return currentIndex >= tokens.size() || tokens[currentIndex].type == TokenType::EndFileMarker;
}

Token Parser::peek() {
    if (currentIndex >= tokens.size()) {
        // if we go out of bounds, return dummy EOF
        SourceLocation dummyLoc = { 0,0,0 };
        return Token(TokenType::EndFileMarker, "EOF", dummyLoc); // construct dumy EOF
    }
    return tokens[currentIndex];
}

Token Parser::peekNext() {
    if (currentIndex + 1 >= tokens.size()){
        SourceLocation dummyLoc = {0,0,0};
        return Token(TokenType::EndFileMarker, "EOF", dummyLoc);
    }
    return tokens[currentIndex + 1];
}

Token Parser::advance() {
    if (!isAtEnd()) {
        currentIndex++;
    }
    return tokens[currentIndex - 1];
}

bool Parser::match(TokenType expectedType) {
    if (isAtEnd() || peek().type != expectedType) {
        // throw error
        error("Unexpected token '" + peek().value + "'");
    }
    advance();
    return true;
}

// Error handling

void Parser::error(const std::string& message) {
    Token badToken = peek();
    // get location
    std::string location = "Line " + std::to_string(badToken.sourceLocal.line) + 
                           ", Col " + std::to_string(badToken.sourceLocal.column);
    
    // Log into diagnostic vector
    diagnostics.push_back("[Syntax Error at " + location + "] : " + message);
    
    // Throw custom exception 
    throw ParseError(message);
}

void Parser::synchronize() {
    advance(); // Consume error token

    while (!isAtEnd()) {
        // Stop at semicolon or end brace
        if (peek().type == TokenType::Semicolon || peek().value == "}") {
            advance(); // Consume the boundary token
            return;    // Resume normal parsing
        }

        // Stop if next token is keyword for new statement
        if (peek().type == TokenType::Keyword) {
            std::string val = peek().value;
            if (val == "variable" || val == "constant" || val == "function" || 
                val == "if" || val == "while" || val == "for" || val == "print" || 
                val == "Node" || val == "OptionSet" || val == "return") {
                return;
            }
        }

        advance(); // Keep going
    }
}

//Parsing logic for recursive descent

ASTNode* Parser::Parse() {
    return parseProgram();
}

Statement* Parser::parseStatement() {
    //look at current token to see kind of statement

    if (peek().type == TokenType::Keyword) {
        if (peek().value == "while") {
            return parseWhileLoop();
        }
        else if (peek().value == "variable" || peek().value == "constant") {
            return parseVariableDeclaration();
        }
        else if (peek().value == "array") { // check if array
            return parseArrayDeclaration();
        }
        else if (peek().value == "if"){
            return parseIfStatement();
        }
        else if (peek().value == "print"){
            return parsePrintStatement();
        }
		else if (peek().value == "read") {
			return parseReadStatement();
		}
        else if (peek().value == "break"){
            return parseBreakStatement();
        }
        else if (peek().value == "function") {
            return parseFunctionDeclaration();
        }
        else if (peek().value == "return") {
            return parseReturnStatement();
        }
        else if (peek().value == "Node") {
            return parseNodeDeclaration();
        }
        else if (peek().value == "OptionSet") {
            return parseOptionSet();
        }
        else if (peek().value == "Option") {
            return parseOptionStatement();
        }
        else if (peek().value == "Goto") {
            return parseGotoStatement();
        }
        else if (peek().value == "for") {
            return parseForLoop();
        }
        else if (peek().value == "continue") {
            return parseContinueStatement();
        }
    }
    // var assign
    if (peek().type == TokenType::VarName) {
        if (peekNext().value == "(") {
            ExpressionStatement* statement = new ExpressionStatement();
            statement->expression = parseExpression();
            match(TokenType::Semicolon);
            return statement;
        }
        return parseAssignment();
    }
    // arrow ->
    if (peek().type == TokenType::Math && peek().value == "-") {
        if (peekNext().type == TokenType::Comparison && peekNext().value == ">") {
            return parseGotoStatement();
        }
    }

    // If it does not match anything throw error
    error("Unknown statement starting with '" + peek().value + "'");
    return nullptr; // satisfy return path
}

ContinueStatement* Parser::parseContinueStatement() {
    ContinueStatement* stmt = new ContinueStatement();
    // consume continue
    match(TokenType::Keyword);
    // consume ;
    match(TokenType::Semicolon);
    return stmt;
}

VariableDeclaration* Parser::parseVariableDeclaration() {
    VariableDeclaration* decl = new VariableDeclaration();

    // constant check
    if (peek().value == "constant") {
        decl->isConstant = true;
        advance(); // Consume 'constant'
    }

    // 1. Consume 'variable' keyword
    match(TokenType::Keyword);

    // 2. Grab the type and consume 
    decl->varType = peek().value;
    match(TokenType::VarType);

    // 3. Grab identifier name and consume
    decl->identifier = peek().value;
    match(TokenType::VarName);

    // 4. Consume '=' sign
    match(TokenType::Assign);

    // 5. Parse right side of equals
    decl->initializer = parseExpression();

    // 6. Consume the simicolon
    match(TokenType::Semicolon);

    return decl;
}

WhileLoop* Parser::parseWhileLoop() {
    WhileLoop* whil = new WhileLoop();

    // 1. Consume 'while' keyword
    match(TokenType::Keyword);

    // 2. Consume first parenthasis  "("
    match(TokenType::Parentheses);

    // 3. Get and Consume Condition
    whil->condition = parseExpression();
    // 4. Consume second parenthasis ")"
    match(TokenType::Parentheses);

    // 5. Consume first curly "{"
    match(TokenType::Parentheses);

    // 6. Loop over the body to get and consume body
    while (!isAtEnd() && peek().value != "}") {
        whil->body.push_back(parseStatement());
    }

    // 7. Consume last curly "}"
    match(TokenType::Parentheses);

    return whil;
}

ForLoop* Parser::parseForLoop() {
    ForLoop* stmt = new ForLoop();
    // consume for and (
    match(TokenType::Keyword);
    match(TokenType::Parentheses); 

    // 1. Initalizing ex: variable number y = 0
    VariableDeclaration* init = new VariableDeclaration();
    // consume variable
    match(TokenType::Keyword);
    // get and consume type
    init->varType = peek().value;
    match(TokenType::VarType);
    // get and consume name
    init->identifier = peek().value;
    match(TokenType::VarName);
    // consume =
    match(TokenType::Assign);

    init->initializer = parseExpression();
    stmt->initialization = init;
    // consume comma
    if (peek().value == ",") advance(); 

    // 2. Conditions ex: y < 5
    stmt->condition = parseExpression();
    //consume comma
    if (peek().value == ",") advance();

    // 3. Updating ex: y = y + 1
    AssignmentStatement* update = new AssignmentStatement();
    // get identifier
    update->identifier = peek().value;
    // consume name and equals
    match(TokenType::VarName);
    match(TokenType::Assign);
    //parsing
    update->value = parseExpression();
    stmt->update = update;
    // consume ) and {
    match(TokenType::Parentheses);
    match(TokenType::Parentheses);

    // 4. Body
    //loop through and add statements
    while (!isAtEnd() && peek().value != "}") {
        stmt->body.push_back(parseStatement());
    }
    //consume }
    match(TokenType::Parentheses);

    return stmt;
}

AssignmentStatement* Parser::parseAssignment() {
    AssignmentStatement* asign = new AssignmentStatement();

    // 1. Grab and consume var name
    asign->identifier = peek().value;
    match(TokenType::VarName);

    // 2. Consume the "="
    match(TokenType::Assign);

    // 3. Parse right side
    asign->value = parseExpression();

    // 4. Consume the semicolon ";"
    match(TokenType::Semicolon);

    return asign;
}

IfStatement* Parser::parseIfStatement(){
    IfStatement* stmt = new IfStatement();

    // Consume 'if' keyword
    match(TokenType::Keyword);
    // Consume (
    match(TokenType::Parentheses);
    // Get condition
    stmt->condition = parseExpression();
    // Consume )
    match(TokenType::Parentheses);

    //consume {
    match(TokenType::Parentheses);

    // add to then branches
    while (!isAtEnd() && peek().value != "}"){
        stmt->thenBranch.push_back(parseStatement());
    }
    //consume }
    match(TokenType::Parentheses);

    // check for else
    if (!isAtEnd() && peek().type == TokenType::Keyword && peek().value == "else") {
        //consume else
        advance();
        // else if
        if (!isAtEnd() && peek().type == TokenType::Keyword && peek().value == "if"){
            stmt->elseBranch.push_back(parseIfStatement());
        } else {
            // Standard else block
            //Consume {
            match(TokenType::Parentheses);
            while (!isAtEnd() && peek().value != "}"){
                stmt->elseBranch.push_back(parseStatement());
            }
            //consume }
            match(TokenType::Parentheses);
        }
    }
    return stmt;
}

PrintStatement* Parser::parsePrintStatement(){
    PrintStatement* stmt = new PrintStatement();
    //consume print
    match(TokenType::Keyword);
    //consume (
    match(TokenType::Parentheses);
    // get what gets printed
    stmt->value = parseExpression();
    //consume )
    match(TokenType::Parentheses);
    //consume ;
    match(TokenType::Semicolon);
    return stmt;
}

BreakStatement* Parser::parseBreakStatement() {
    BreakStatement* stmt = new BreakStatement();
    //consume break
    match(TokenType::Keyword);
    //consume ;
    match(TokenType::Semicolon);
    return stmt;
}

ReadStatement* Parser::parseReadStatement() {
    ReadStatement* stmt = new ReadStatement();
    //consume read
    match(TokenType::Keyword);
    //consume (
    match(TokenType::Parentheses);
    
    // REQUIRED agument inside read now
    stmt->Var = parseExpression();
    
    //consume )
    match(TokenType::Parentheses);

    //consume ;
    match(TokenType::Semicolon);
    return stmt;
}

ArrayDeclaration* Parser::parseArrayDeclaration() {
    ArrayDeclaration* decl = new ArrayDeclaration();
    //consume array
    match(TokenType::Keyword);
    //get type of array
    decl->varType = peek().value;
    match(TokenType::VarType); // type, ex number
    //get identifier
    decl->identifier = peek().value;
    match(TokenType::VarName);
    //consume [
    match(TokenType::Parentheses);
    //get size
    decl->size = parseExpression();
    //consume ]
    match(TokenType::Parentheses);

    //handle if it is initialized inline: arr[3] = [1, 2, 3];
    if (peek().type == TokenType::Assign) {
        //consume =
        match(TokenType::Assign);
        //consume [
        match(TokenType::Parentheses);
        // loop through all elements
        while (!isAtEnd() && peek().value != "]") {
            //get elements
            decl->elements.push_back(parseExpression());
            //Consume commas
            if (peek().value == ",") advance(); 
        }
        match(TokenType::Parentheses); // ']'
    }
    
    match(TokenType::Semicolon); // ';'
    return decl;
}

FunctionDeclaration* Parser::parseFunctionDeclaration(){
    FunctionDeclaration* decl = new FunctionDeclaration();

    //consume function
    match(TokenType::Keyword);

    //get return type and consume
    decl->returnType = peek().value;
    match(TokenType::VarType);

    //get name and consume
    decl->name = peek().value;
    match(TokenType::VarName);

    //consume (
    match(TokenType::Parentheses);

    //parse params
    while (!isAtEnd() && peek().value != ")") {
        // Consume variables
        if (peek().type == TokenType::Keyword && peek().value == "variable") {
            advance();
        }
        //get and consume param type
        std::string paramType = peek().value;
        match(TokenType::VarType);
        // get and consume param name
        std::string paramName = peek().value;
        match(TokenType::VarName);
        // add param to list
        decl->parameters.push_back({paramType, paramName});
        //consume comma
        if (peek().value == ",") advance(); 
    }

    //consume )
    match(TokenType::Parentheses);
    // consume {
    match(TokenType::Parentheses);

    //parse body
    while (!isAtEnd() && peek().value != "}"){
        decl->body.push_back(parseStatement());
    }

    //consume }
    match(TokenType::Parentheses);
    return decl;
}

ReturnStatement* Parser::parseReturnStatement(){
    ReturnStatement* stmt = new ReturnStatement();
    //consume return
    match(TokenType::Keyword);
    // if not semicolon next theres value
    if (peek().value != ";") {
        stmt->value = parseExpression();
    }

    // consume ;
    match(TokenType::Semicolon);
    return stmt;
}

NodeDeclaration* Parser::parseNodeDeclaration() {
    NodeDeclaration* node = new NodeDeclaration();
    // consume node
    match(TokenType::Keyword);
    
    //get and consume node name
    node->nodeName = peek().value;
    match(TokenType::VarName);
    //consume {
    match(TokenType::Parentheses); 
    // get contents
    while (!isAtEnd() && peek().value != "}") {
        node->body.push_back(parseStatement());
    }
    //consume }
    match(TokenType::Parentheses);
    
    return node;
}

OptionSetStatement* Parser::parseOptionSet() {
    OptionSetStatement* optSet = new OptionSetStatement();
    // consume optionset
    match(TokenType::Keyword);
    // consume {
    match(TokenType::Parentheses);
    // get contents
    while (!isAtEnd() && peek().value != "}") {
        optSet->body.push_back(parseStatement()); // options or if statements
    }
    // consume }
    match(TokenType::Parentheses); 
    
    return optSet;
}

OptionStatement* Parser::parseOptionStatement() {
    OptionStatement* stmt = new OptionStatement();
    //consume option and (
    match(TokenType::Keyword);
    match(TokenType::Parentheses);
    
    // Optional ID ex: Option(1, "Go to the house?")
    if (peek().type == TokenType::Integer) {
        // consume number
        advance();
        // consume comma
        if (peek().value == ",") advance();
    }
    
    // get text
    stmt->displayText = parseExpression();
    // consume )
    match(TokenType::Parentheses);
    
    // Transition for braces, semicolon, or arrow
    if (peek().value == "{") {
        // consume {
        match(TokenType::Parentheses);
        stmt->transition = parseGotoStatement();
        // consume }
        match(TokenType::Parentheses);
    } 
    else if (peek().value == "-" || peek().value == "Goto") { //arrow and goto
        stmt->transition = parseGotoStatement();
    } 
    else if (peek().value == ";") {
        match(TokenType::Semicolon); // ex: Option(2, "Stay");
        stmt->transition = nullptr; 
    }
    
    return stmt;
}

GotoStatement* Parser::parseGotoStatement() {
    GotoStatement* stmt = new GotoStatement();
    
    // consume optional -> arrow
    if (peek().type == TokenType::Math && peek().value == "-") {
        advance();
        if (peek().type == TokenType::Comparison && peek().value == ">") advance();
    }
    
    // consume optional goto
    if (peek().value == "Goto") {
        advance();
    }
    
    // get destination node and consume name
    stmt->destinationNode = peek().value;
    advance();
    
    // consume optional semicolon
    if (peek().value == ";") advance(); 
    
    return stmt;
}

Program* Parser::parseProgram() {
    Program* program = new Program();

    // Keep parsing until run out of tokens or hit the EOF, handling errors along the way
    while (!isAtEnd()) {
        try {
            program->declarations.push_back(parseStatement());
        } 
        catch (const ParseError& err) {
            synchronize();
        }
    }

    return program;
}

Expression* Parser::parseExpression() {
    // Logicals are at the top of ladder
    return parseLogical();
}

Expression* Parser::parseLogical() {
    // 1. Down one level for left side
    Expression* leftNode = parseComparison();

    // 2. Check for logical operators
    while (!isAtEnd() && peek().type == TokenType::Keyword && 
          (peek().value == "and" || peek().value == "or" || peek().value == "xor")) {
        
        std::string operatorString = peek().value;
        advance(); // Consume operator

        Expression* rightNode = parseComparison();
        // 3. Build the node
        BinaryExpression* binExpr = new BinaryExpression();
        binExpr->left = leftNode;
        binExpr->op = operatorString;
        binExpr->right = rightNode;

        leftNode = binExpr; 
    }

    return leftNode;
}

Expression* Parser::parseComparison() {
    // 1. Down one level for left side
    Expression* leftNode = parseArithmetic();

    // 2. Check if the current token is a comparison operator (<, >, ==, <=, >=, !=)
    if (!isAtEnd() && peek().type == TokenType::Comparison) {
        std::string operatorString = peek().value;
        advance(); // Consume 

        // 3. Go down one level again for the right side
        Expression* rightNode = parseArithmetic();

        // 4. Build the node
        BinaryExpression* binExpr = new BinaryExpression();
        binExpr->left = leftNode;
        binExpr->op = operatorString;
        binExpr->right = rightNode;

        return binExpr; // Return the node
    }

    // If there was no comparison operator, just return the left side
    return leftNode;
}

Expression* Parser::parseArithmetic() {
    // 1. Down to the bottom level to get left side
    Expression* leftNode = parseUnary();

    // 2. While loop for chain math like 1 + 2 * 3
    while (!isAtEnd() && peek().type == TokenType::Math) {
        std::string operatorString = peek().value;
        advance(); // Consume the math operator (+, -, *, /, %)

        // 3. Grab the right side
        Expression* rightNode = parseUnary();

        // 4. Build the node
        BinaryExpression* binExpr = new BinaryExpression();
        binExpr->left = leftNode;
        binExpr->op = operatorString;
        binExpr->right = rightNode;

        // 5. New binary expression becomes left side
        leftNode = binExpr;
    }

    return leftNode;
}

Expression* Parser::parseUnary() {
    // Check for not or minus sign
    if (!isAtEnd() && ((peek().type == TokenType::Keyword && peek().value == "not") || 
                       (peek().type == TokenType::Math && peek().value == "-"))) {
        
        std::string operatorString = peek().value;
        advance(); // Consume it
        
        // Recursive call to allow stacking ex: not not
        Expression* rightNode = parseUnary(); 
        // build node
        UnaryExpression* unaryExpr = new UnaryExpression();
        unaryExpr->op = operatorString;
        unaryExpr->right = rightNode;
        return unaryExpr;
    }

    // Base case: go to the bottom of the ladder
    return parsePrimary();
}

Expression* Parser::parsePrimary() {
    Token current = peek();

    // Literals
    if (current.type == TokenType::Integer || current.type == TokenType::Decimal ||
        current.type == TokenType::Word || current.type == TokenType::BoolValue) {

        LiteralExpression* expr = new LiteralExpression();
        expr->value = current.value;
        expr->type = current.type; // Set type and value

        advance(); // Consume the literal
        return expr;
    }

    if (current.type == TokenType::Quote) {
        advance();
        LiteralExpression* expr = new LiteralExpression();
        expr->type = TokenType::Word;
        expr->value = peek().value;
        match(TokenType::Word);
        match(TokenType::Quote);
        return expr;
    }

    // Handle identifiers (variables and array access)
    if (current.type == TokenType::VarName) {
        std::string varName = current.value;
        advance(); 

        // If a bracket after we know its array access
        if (!isAtEnd() && peek().value == "[") {
            ArrayAccessExpression* arrExpr = new ArrayAccessExpression();
            arrExpr->arrayName = varName;
            // consume [
            match(TokenType::Parentheses); 
            arrExpr->index = parseExpression(); // get index
            // consume ]
            match(TokenType::Parentheses);
            return arrExpr;
        }

        if (!isAtEnd() && peek().value == "(") {
            FunctionCallExpression* funcCall = new FunctionCallExpression();
            funcCall->functionName = varName;
            
            //consume (
            match(TokenType::Parentheses);
            while (!isAtEnd() && peek().value != ")") {
                funcCall->arguments.push_back(parseExpression());
                // Consume commas for multiple args
                if (peek().value == ",") advance(); 
            }
            //consume )
            match(TokenType::Parentheses); 
            return funcCall;
        }

        // Standard variable otherwise
        IdentifierExpression* expr = new IdentifierExpression();
        expr->name = varName;
        return expr;
    }

    // If we reach here, the token is not a valid expression
    error("Expected expression, found '" + current.value + "'");
    return nullptr;
}

//AST Printer 

std::string Parser::PrintTree(ASTNode* node) {
    if (!node) return "";

    std::ostringstream output;

    //Check if program root node
    if (Program* prog = dynamic_cast<Program*>(node)) {
        output << "Program\n";
        for (Statement* stmt : prog->declarations) {
            output << PrintTree(stmt); // recursive call all top level stmt
        }
    }
    // check if node is assignment
    else if (AssignmentStatement* assignStmt = dynamic_cast<AssignmentStatement*>(node)) {
        output << "└── AssignmentStatement\n";
        output << "    ├── Identifier: " << assignStmt->identifier << "\n";
        output << "    └── Value: \n";

        // Recursively print the right side of the equals sign
        output << "        " << PrintTree(assignStmt->value);
    }
    //Check if node is literal expression
    else if (LiteralExpression* litExpr = dynamic_cast<LiteralExpression*>(node)) {
        output << "LiteralExpression\n";
        output << "        └── Value: " << litExpr->value;
    }
    //Check if node is while loop
    else if (WhileLoop* whileStmt = dynamic_cast<WhileLoop*>(node)) {
        output << "└── WhileLoop\n";
        output << "    ├── Condition: \n";
        output << "    │   " << PrintTree(whileStmt->condition);
        output << "    └── Body: \n";

        for (Statement* stmt : whileStmt->body) {
            output << "        " << PrintTree(stmt);
        }
    }
    // Check if node is a BinaryExpression
    else if (BinaryExpression* binExpr = dynamic_cast<BinaryExpression*>(node)) {
        output << "BinaryExpression\n";
        output << "        ├── Left: " << PrintTree(binExpr->left);
        output << "        ├── Operator: " << binExpr->op << "\n";
        output << "        └── Right: " << PrintTree(binExpr->right);
    }
    // Check if node is an IdentifierExpression
    else if (IdentifierExpression* idExpr = dynamic_cast<IdentifierExpression*>(node)) {
        output << "IdentifierExpression (" << idExpr->name << ")\n";
    }
    else if (IfStatement* ifStmt = dynamic_cast<IfStatement*>(node)) {
        output << "└── IfStatement\n";
        output << "    ├── Condition: \n        " << PrintTree(ifStmt->condition) << "\n";
        output << "    ├── ThenBranch: \n";
        for (Statement* stmt : ifStmt->thenBranch) {
            output << "        " << PrintTree(stmt);
        }
        if (!ifStmt->elseBranch.empty()) {
            output << "    └── ElseBranch: \n";
            for (Statement* stmt : ifStmt->elseBranch) {
                output << "        " << PrintTree(stmt);
            }
        }
    }
    else if (PrintStatement* printStmt = dynamic_cast<PrintStatement*>(node)) {
        output << "└── PrintStatement\n";
        output << "    └── Value: " << PrintTree(printStmt->value) << "\n";
    }
    else if (ReadStatement* readStmt = dynamic_cast<ReadStatement*>(node)) {
        output << "ReadStatement\n";
        output << "    └── Variable: " << PrintTree(readStmt->Var);
    }
    else if (dynamic_cast<BreakStatement*>(node)) {
        output << "└── BreakStatement\n";
    }
    else if (ArrayDeclaration* arrDecl = dynamic_cast<ArrayDeclaration*>(node)) {
        output << "└── ArrayDeclaration\n";
        output << "    ├── Type: " << arrDecl->varType << "\n";
        output << "    ├── Identifier: " << arrDecl->identifier << "\n";
        output << "    ├── Size: " << PrintTree(arrDecl->size) << "\n";
        
        if (!arrDecl->elements.empty()) {
            output << "    └── Elements: \n";
            for (Expression* expr : arrDecl->elements) {
                output << "        " << PrintTree(expr) << "\n";
            }
        }
    }
    else if (ArrayAccessExpression* arrAccess = dynamic_cast<ArrayAccessExpression*>(node)) {
        output << "ArrayAccessExpression\n";
        output << "        ├── ArrayName: " << arrAccess->arrayName << "\n";
        output << "        └── Index: " << PrintTree(arrAccess->index);
    }
    else if (FunctionDeclaration* funcDecl = dynamic_cast<FunctionDeclaration*>(node)) {
        output << "└── FunctionDeclaration (" << funcDecl->name << ")\n";
        output << "    ├── ReturnType: " << funcDecl->returnType << "\n";
        output << "    ├── Parameters: \n";
        for (const auto& param : funcDecl->parameters) {
            output << "    │   " << param.first << " " << param.second << "\n";
        }
        output << "    └── Body: \n";
        for (Statement* stmt : funcDecl->body) {
            output << "        " << PrintTree(stmt);
        }
    }
    else if (ReturnStatement* retStmt = dynamic_cast<ReturnStatement*>(node)) {
        output << "└── ReturnStatement\n";
        if (retStmt->value) {
            output << "    └── Value: \n        " << PrintTree(retStmt->value);
        }
    }
    else if (FunctionCallExpression* funcCall = dynamic_cast<FunctionCallExpression*>(node)) {
        output << "FunctionCallExpression (" << funcCall->functionName << ")\n";
        if (!funcCall->arguments.empty()) {
            output << "        └── Arguments: \n";
            for (Expression* arg : funcCall->arguments) {
                output << "            " << PrintTree(arg) << "\n";
            }
        }
    }
    else if (NodeDeclaration* nodeDecl = dynamic_cast<NodeDeclaration*>(node)) {
        output << "└── NodeDeclaration (" << nodeDecl->nodeName << ")\n";
        output << "    └── Body: \n";
        for (Statement* stmt : nodeDecl->body) {
            output << "        " << PrintTree(stmt);
        }
    }
    else if (OptionSetStatement* optSet = dynamic_cast<OptionSetStatement*>(node)) {
        output << "└── OptionSetStatement\n";
        output << "    └── Options: \n";
        for (Statement* stmt : optSet->body) {
            output << "        " << PrintTree(stmt);
        }
    }
    else if (OptionStatement* optStmt = dynamic_cast<OptionStatement*>(node)) {
        output << "└── OptionStatement\n";
        output << "    ├── Text: " << PrintTree(optStmt->displayText) << "\n";
        if (optStmt->transition) {
            output << "    └── Transition: \n        " << PrintTree(optStmt->transition);
        }
    }
    else if (GotoStatement* gotoStmt = dynamic_cast<GotoStatement*>(node)) {
        output << "└── GotoStatement (" << gotoStmt->destinationNode << ")\n";
    }
    else if (VariableDeclaration* varDecl = dynamic_cast<VariableDeclaration*>(node)) {
        output << "└── VariableDeclaration\n";
        if (varDecl->isConstant) {
            output << "    ├── Modifier: constant\n";
        }
        output << "    ├── Type: " << varDecl->varType << "\n";
        output << "    ├── Identifier: " << varDecl->identifier << "\n";
        output << "    └── Initializer: " << PrintTree(varDecl->initializer);
    }
    else if (ForLoop* forStmt = dynamic_cast<ForLoop*>(node)) {
        output << "└── ForLoop\n";
        output << "    ├── Init: \n        " << PrintTree(forStmt->initialization);
        output << "    ├── Condition: \n        " << PrintTree(forStmt->condition) << "\n";
        output << "    ├── Update: \n        " << PrintTree(forStmt->update);
        output << "    └── Body: \n";
        for (Statement* stmt : forStmt->body) {
            output << "        " << PrintTree(stmt);
        }
    }
    else if (dynamic_cast<ContinueStatement*>(node)) {
        output << "└── ContinueStatement\n";
    }
    else if (UnaryExpression* unExpr = dynamic_cast<UnaryExpression*>(node)) {
        output << "UnaryExpression\n";
        output << "        ├── Operator: " << unExpr->op << "\n";
        output << "        └── Right: " << PrintTree(unExpr->right);
    }
    else if (ExpressionStatement* exprStmt = dynamic_cast<ExpressionStatement*>(node)) {
        output << "└── ExpressionStatement\n";
        output << "    └── Expression: \n        " << PrintTree(exprStmt->expression);
    }
    return output.str();
}