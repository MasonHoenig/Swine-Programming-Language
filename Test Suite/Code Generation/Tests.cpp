//The test suite file for the IR/Code Generation
#include "../Run_Tests.h"
#include "../../Source Code/CodeGeneration/CodeGeneration.cpp"

//Make a dedicated function to test each AST Polymorphic class type first and foremost.

//Statement Tests
void testVariableDeclaration(Program *program,testReturn* passFail)
{
    //Initialize the declarations vector state to represent the test state.
    VariableDeclaration *varDecl = new VariableDeclaration();
    varDecl->identifier = "x";
    varDecl->varType = "number";

    LiteralExpression *literal1 = new LiteralExpression();
    literal1->value = "5";
    literal1->type = TokenType::Integer;

    varDecl->initializer = literal1;

    program->declarations.push_back(varDecl);
    //Statement* varDeclStatement = dynamic_cast<Statement*>(varDecl);
    //Set up the expected output string:
    std::string expectedOutput = "int x = 5;\n";

    //Call the function(s) from the real code.
    std::string realOutput = generateStatement(varDecl,0);
    //Compare output.
    if (expectedOutput.compare(realOutput) == 0)
    {
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing VariableDeclaration. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }

    //Clean up declarations vector for the next function to use.
    program->declarations.clear();
}
void testIfStatement(Program *program, testReturn *passFail)
{

    LiteralExpression *ifLeft = new LiteralExpression();
    ifLeft->value = "1";
    ifLeft->type = TokenType::Integer;

    BinaryExpression *ifBinary = new BinaryExpression();
    ifBinary->op = "==";
    ifBinary->left = ifLeft;
    ifBinary->right = ifLeft;

    VariableDeclaration *thenState = new VariableDeclaration();
    thenState->identifier = "x";
    thenState->varType = "number";

    LiteralExpression *thenLiteral = new LiteralExpression();
    thenLiteral->value = "5";
    thenLiteral->type = TokenType::Integer;

    thenState->initializer = thenLiteral;

    IfStatement *ifState = new IfStatement();
    ifState->condition = ifBinary;
    ifState->thenBranch.push_back(thenState);

    std::string expectedOutput = R"---(if (1 == 1) {
    int x = 5;
}
)---";

    // Call the function(s) from the real code.
    std::string realOutput = generateStatement(ifState, 0);
    // Compare output.
    if (expectedOutput.compare(realOutput) == 0){
        passFail->passed++;
    }
    else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing IfStatement. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testWhileLoop(Program *program, testReturn *passFail)
{
    std::string expectedOutput = R"---(while (x <= 5) {
    int x = 5;
}
)---";

    LiteralExpression *right = new LiteralExpression();
    right->type = TokenType::Integer;
    right->value = "5";
    IdentifierExpression *left = new IdentifierExpression();
    left->name = "x";
    BinaryExpression *condition = new BinaryExpression();
    condition->left = left;
    condition->right = right;
    condition->op = "<=";

    LiteralExpression *intitializer = new LiteralExpression();
    intitializer->type = TokenType::Integer;
    intitializer->value = "5";
    VariableDeclaration *varDec = new VariableDeclaration();
    varDec->varType = "number";
    varDec->identifier = "x";
    varDec->initializer = intitializer;

    WhileLoop *whileState = new WhileLoop();
    whileState->condition = condition;
    whileState->body.push_back(varDec);

    std::string realOutput = generateStatement(whileState,0);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing WhileLoop. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testArrayDeclaration(Program *program, testReturn *passFail)
{
    std::string expectedOutput = R"---(std::array<int, 3> arr{};
)---";

    LiteralExpression *size = new LiteralExpression();
    size->type = TokenType::Integer;
    size->value = "3";
    ArrayDeclaration *arrDec = new ArrayDeclaration();
    arrDec->varType = "number";
    arrDec->identifier = "arr";
    arrDec->size = size;
    arrDec->elements.clear(); //Make sure that the vector is empty

    std::string realOutput = generateStatement(arrDec,0);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing WhileLoop. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testFunctionDeclaration(Program *program, testReturn *passFail)
{
    std::string expectedOutput = R"---(void func(){
}
)---";

    FunctionDeclaration *funDec = new FunctionDeclaration();
    funDec->name = "func";
    funDec->returnType = "void";
    funDec->parameters.clear();
    funDec->body.clear();

    std::string realOutput = generateStatement(funDec,0);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing WhileLoop. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testAssignmentStatement(Program *program, testReturn *passFail)
{
    std::string expectedOutput = R"---(x = 5;
)---";

    LiteralExpression *val = new LiteralExpression();
    val->type = TokenType::Integer;
    val->value = "5";
    AssignmentStatement *assState = new AssignmentStatement();
    assState->identifier = "x";
    assState->value = val;

    std::string realOutput = generateStatement(assState,0);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing WhileLoop. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testForLoop(Program *program, testReturn *passFail)
{
    std::string expectedOutput = R"---(for (i = 0; i <= 5; i = (i + 1)) {
}
)---";

    LiteralExpression *init_value = new LiteralExpression();
    init_value->type = TokenType::Integer;
    init_value->value = "0";
    AssignmentStatement *init = new AssignmentStatement();
    init->identifier = "i";
    init->value = init_value;

    IdentifierExpression *condition_left = new IdentifierExpression();
    condition_left->name = "i";
    LiteralExpression *condition_right = new LiteralExpression();
    condition_right->type = TokenType::Integer;
    condition_right->value = "5";
    BinaryExpression *condition = new BinaryExpression();
    condition->left = condition_left;
    condition->right = condition_right;
    condition->op = "<=";

    IdentifierExpression *value_left = new IdentifierExpression();
    value_left->name = "i";
    LiteralExpression *value_right = new LiteralExpression();
    value_right->type = TokenType::Integer;
    value_right->value = "1";
    BinaryExpression *value = new BinaryExpression();
    value->left = value_left;
    value->op = "+";
    value->right = value_right;
    AssignmentStatement *update = new AssignmentStatement();
    update->identifier = "i";
    update->value = value;

    ForLoop *forState = new ForLoop();
    forState->initialization = init;
    forState->condition = condition;
    forState->update = update;
    forState->body.clear();

    std::string realOutput = generateStatement(forState,0);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing WhileLoop. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}

//Expression Tests

void testLiteralExpression(Program *program, testReturn *passFail)
{
    std::string expectedOutput = "15";

    LiteralExpression *litExp = new LiteralExpression();
    litExp->type = TokenType::Integer;
    litExp->value = "15";

    std::string realOutput = generateExpression(litExp);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing LiteralExpression. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }

}
void testIdentifierExpression(Program *program, testReturn *passFail)
{
    std::string expectedOutput = "x";

    IdentifierExpression *idenExp = new IdentifierExpression();
    idenExp->name = "x";

    std::string realOutput = generateExpression(idenExp);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing LiteralExpression. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testBinaryExpression(Program *program, testReturn *passFail)
{
    std::string expectedOutput = "(x <= 17)";

    IdentifierExpression *left = new IdentifierExpression();
    left->name = "x";

    LiteralExpression *right = new LiteralExpression();
    right->type = TokenType::Integer;
    right->value = "17";

    BinaryExpression *binExp = new BinaryExpression();
    binExp->left = left;
    binExp->right = right;
    binExp->op = "<=";


    std::string realOutput = generateExpression(binExp);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing LiteralExpression. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testUnaryExpression(Program *program, testReturn *passFail)
{
    std::string expectedOutput = "not(true)";

    LiteralExpression *right = new LiteralExpression();
    right->type = TokenType::BoolValue;
    right->value = "true";

    UnaryExpression *unExp = new UnaryExpression();
    unExp->op = "not";
    unExp->right = right;

    std::string realOutput = generateExpression(unExp);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing LiteralExpression. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testFunctionCallExpression(Program *program, testReturn *passFail)
{
    std::string expectedOutput = "func(arg1, arg2, arg3)";

    IdentifierExpression *arg1 = new IdentifierExpression();
    arg1->name = "arg1";
    IdentifierExpression *arg2 = new IdentifierExpression();
    arg2->name = "arg2";
    IdentifierExpression *arg3 = new IdentifierExpression();
    arg3->name = "arg3";

    FunctionCallExpression *funcExp = new FunctionCallExpression();
    funcExp->functionName = "func";
    funcExp->arguments.push_back(arg1);
    funcExp->arguments.push_back(arg2);
    funcExp->arguments.push_back(arg3);


    std::string realOutput = generateExpression(funcExp);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing LiteralExpression. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}
void testArrayAccessExpression(Program *program, testReturn *passFail)
{
    std::string expectedOutput = "arr[0]";

    LiteralExpression *index = new LiteralExpression();
    index->type = TokenType::Integer;
    index->value = "0";

    ArrayAccessExpression *arrExp = new ArrayAccessExpression();
    arrExp->arrayName = "arr";
    arrExp->index = index;

    std::string realOutput = generateExpression(arrExp);
    if (realOutput.compare(expectedOutput) == 0){
        passFail->passed++;
    }else{
        passFail->failed++;
        passFail->errorMessages.push_back("Error when testing LiteralExpression. Expected: \"" + expectedOutput + "\" Got: \"" + realOutput + "\"\n");
    }
}


// Return the number of tests passed and failed. All error reporting should be handled by adding the error message to the provided vector.
testReturn codeGenerationTests(){
    testReturn passFail; //Initialize the passFail struct
    passFail.passed = 0;
    passFail.failed = 0;
    
    Program* testInput = new Program();
    // Actual function execution goes here.
    testVariableDeclaration(testInput,&passFail);
    testIfStatement(testInput,&passFail);
    testWhileLoop(testInput,&passFail);
    testArrayDeclaration(testInput,&passFail);
    testFunctionDeclaration(testInput,&passFail);
    testForLoop(testInput,&passFail);
    testAssignmentStatement(testInput,&passFail);
    testLiteralExpression(testInput,&passFail);
    testIdentifierExpression(testInput,&passFail);
    testBinaryExpression(testInput,&passFail);
    testUnaryExpression(testInput,&passFail);
    testFunctionCallExpression(testInput,&passFail);
    testArrayAccessExpression(testInput,&passFail);
    


    return passFail;
}
