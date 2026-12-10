#include "CodeGeneration.h"

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <typeinfo>

std::string mapType(const std::string& type) {
    auto it = typeMap.find(type);
    if (it == typeMap.end()) //Something is up with this logic, should probably be looked at.
        throw std::runtime_error(std::string("mapType: unknown mapping from type ") + type);
    return it->second;
}

// ---Expression Generation---
// 
// Takes Expression*, figures out what concrete type it is, and returns a string representing the complete expression.
std::string generateExpression(const Expression* expr) {

    if (const LiteralExpression *literal = dynamic_cast<const LiteralExpression *>(expr))
        return literal->value;

    if (const IdentifierExpression* identifier = dynamic_cast<const IdentifierExpression*>(expr))
        return identifier->name;

    if (const BinaryExpression* binaryExpr = dynamic_cast<const BinaryExpression*>(expr)) {
        return "(" + generateExpression(binaryExpr->left) + " " + binaryExpr->op + " "  // recursively calls generateExpression; handles cases like 'x + (y * 2)'
            + generateExpression(binaryExpr->right) + ")";
    }
    if (const UnaryExpression* unaryExpr = dynamic_cast<const UnaryExpression*>(expr)) {
        return unaryExpr->op + "(" + generateExpression(unaryExpr->right) + ")";
    }
    if (const ArrayAccessExpression *arrExpr = dynamic_cast<const ArrayAccessExpression *>(expr))
    {
        return arrExpr->arrayName + "[" + generateExpression(arrExpr->index) + "]";
    }
    if (const FunctionCallExpression *funcExpr = dynamic_cast<const FunctionCallExpression *>(expr)){
		return funcExpr->functionName + "(" + [&]() {
			std::string args;
			for (size_t i = 0; i < funcExpr->arguments.size(); ++i) {
				if (i > 0) args += ", ";
				args += generateExpression(funcExpr->arguments[i]);
			}
			return args;
		    }() + ")";
    }
    if (const PrintStatement* printStatment = dynamic_cast<const PrintStatement*>(expr)) {
        return "std::cout << " + generateExpression(printStatment->value) + " << std::endl";
    }
	if (const ReadStatement* readStatement = dynamic_cast<const ReadStatement*>(expr)) {
		return "std::cin >> " + generateExpression(readStatement->Var);
	}
    if(dynamic_cast<const BreakStatement*>(expr)) {
        return "break";
    }

    throw std::runtime_error(std::string("generateExpression: unhandled node ") + typeid(*expr).name());
}

// ---Statement Generation---

std::string generateStatement(const Statement* statement, int indent) {
    if (const VariableDeclaration* declareVariable = dynamic_cast<const VariableDeclaration*>(statement)) {
        std::string output = std::string(indent * 4, ' ') + mapType(declareVariable->varType) + " " + declareVariable->identifier;
        if (declareVariable->initializer)
            output += " = " + generateExpression(declareVariable->initializer);
        return output + ";\n";
    }

    if (const AssignmentStatement* assignVariable = dynamic_cast<const AssignmentStatement*>(statement)) {
        return std::string(indent * 4, ' ') + assignVariable->identifier + " = "
            + generateExpression(assignVariable->value) + ";\n";
    }

    if (const IfStatement* ifState = dynamic_cast<const IfStatement*>(statement)) {
        return generateIf(ifState, indent, false, generateStatement);
    }

    if (const WhileLoop* whileState = dynamic_cast<const WhileLoop*>(statement)) {
    std::string pad(indent * 4, ' ');
    return pad + "while (" + generateCondition(whileState->condition) + ") {\n"
        + generateBlock(whileState->body, indent + 1)
        + pad + "}\n";
    }

    if (const ForLoop* forState = dynamic_cast<const ForLoop*>(statement)) {
        std::string pad(indent * 4, ' ');

        auto inlineStatement = [&](const Statement* statement) -> std::string {
            if (!statement) return "";
            std::string inlineStatement = generateStatement(statement, 0); 
            while (!inlineStatement.empty() && (inlineStatement.back() == '\n' || inlineStatement.back() == ' ' || inlineStatement.back() == ';'))
                inlineStatement.pop_back();
            return inlineStatement;
            };

        return pad + "for (" + inlineStatement(forState->initialization) + "; "
            + generateCondition(forState->condition) + "; "
            + inlineStatement(forState->update) + ") {\n"
            + generateBlock(forState->body, indent + 1)
            + pad + "}\n";
    }

    if (const ArrayDeclaration* arrState = dynamic_cast<const ArrayDeclaration*>(statement)) {
        std::string pad(indent * 4, ' ');
        std::string output = pad + "std::array<" + mapType(arrState->varType) + ", " + generateExpression(arrState->size) + "> " + arrState->identifier + "{";

        for (size_t i = 0; i < arrState->elements.size(); ++i)
        {
            if (i > 0) 
                output += ", ";
            if (arrState->varType == "word") {
                output += "\"" + generateExpression(arrState->elements[i]) + "\"";
            }
            else {
                output += generateExpression(arrState->elements[i]);
            }
        }
		
        output += "};\n";
        return output;
    }

    if (const PrintStatement* printState = dynamic_cast<const PrintStatement*>(statement)) {
        std::string pad(indent * 4, ' ');
        std::string value = "";

        const LiteralExpression* literal = dynamic_cast<const LiteralExpression*>(printState->value);
        if (literal && literal->type == TokenType::Word) {
            value = "\"" + literal->value + "\"";
        }
        else {
            value = generateExpression(printState->value);
        }
        return pad + "std::cout << " + value + " << std::endl;\n";
    }

    if (const ReadStatement* readState = dynamic_cast<const ReadStatement*>(statement)) {
        std::string pad(indent * 4, ' ');
        return pad + "std::cin >> " + generateExpression(readState->Var) + ";\n";
    }

    if (dynamic_cast<const BreakStatement*>(statement)) {
        std::string pad(indent * 4, ' ');
        return pad + "break;\n";
    }

    if (const FunctionDeclaration* funcState = dynamic_cast<const FunctionDeclaration*>(statement)) {
        bool isEntry = (funcState->name == "start");

        std::string output = "";
        if (isEntry) {
            output += "int main() {\n";
        }
        else {
            output += mapType(funcState->returnType) + " " + funcState->name + "(";
            for (size_t i = 0; i < funcState->parameters.size(); i++) {
                const auto& param = funcState->parameters[i];
                output += mapType(param.first) + " " + param.second;
                if (i < funcState->parameters.size() - 1)
                    output += ", ";
            }
            output += "){\n";
        }

        output += generateBlock(funcState->body, indent);

        if (isEntry && funcState->returnType == "void")
            output += std::string((indent) * 4, ' ') + "return 0;\n";

        return output + "}\n";
    }

    if (const ExpressionStatement* exprStmt = dynamic_cast<const ExpressionStatement*>(statement)) {
        return std::string(indent * 4, ' ') + generateExpression(exprStmt->expression) + ";\n";
    }

    if (const ReturnStatement* retState = dynamic_cast<const ReturnStatement*>(statement)) {
        std::string pad(indent * 4, ' ');
        std::string output = pad + "return";
        if(retState->value != nullptr){
            output += " " + generateExpression(retState->value) + ";\n";
        }
        else{
            output += ";\n";
        }
        return output;
    }

    if (dynamic_cast<const ContinueStatement*>(statement)) {
        std::string pad(indent * 4, ' ');
        std::string output = pad + "continue;\n";
        return output;
    }

    if  ( // if swine-specific type
        dynamic_cast<const GotoStatement *>(statement) ||
        dynamic_cast<const OptionStatement *>(statement) ||
        dynamic_cast<const OptionSetStatement *>(statement) ||
        dynamic_cast<const NodeDeclaration *>(statement)
        )
    {
        std::string pad(indent * 4, ' ');
        std::string output;
        output = generateSwineSpecific(statement,indent);
        return output;
    }
    // unknown node: report it instead of silently dropping it. Runtime Error to make it visable in the console
    throw std::runtime_error(std::string("generateStatement: unhandled node ") + typeid(*statement).name());
}

// ----------- Generation Helpers -----------

std::string generateIf(const IfStatement* node, int indent, bool isElseIf, StatementGenerator generator) {
    std::string pad(indent * 4, ' ');
    std::string output = isElseIf ? " else " : pad;
    output += "if (" + generateCondition(node->condition) + ") {\n";

    for (const Statement* statement : node->thenBranch)
        output += generator(statement, indent + 1);
    output += pad + "}";

    if (node->elseBranch.empty())
        return output + "\n";

    if (node->elseBranch.size() == 1)
        if (IfStatement* nested = dynamic_cast<IfStatement*>(node->elseBranch[0]))
            return output + generateIf(nested, indent, true, generator);

    output += " else {\n";
    for (const Statement* statement : node->elseBranch)
        output += generator(statement, indent + 1);
    return output + pad + "}\n";
}

std::string generateBlock(const std::vector<Statement*>& body, int indent) {
    std::string output;
    for (const Statement* statement : body)
        output += generateStatement(statement, indent);   // not 0, and not a hardcoded value
    return output;
}

// removes extra parentheses from conditionals (while, if, etc.)
std::string generateCondition(const Expression* expr) {
    if (const BinaryExpression* binaryExpr = dynamic_cast<const BinaryExpression*>(expr))
        return generateExpression(binaryExpr->left) + " " + binaryExpr->op + " "
        + generateExpression(binaryExpr->right);
    return generateExpression(expr);
}

// ----------- Swine Specific Helpers -----------

// Collects options and actions from an OptionSetStatement, generating C++ code for the option selection loop.
std::string generateOption(const Statement* stmt, int indent) {
    std::string pad(indent * 4, ' ');
    std::string output;

    if (const OptionStatement* optState = dynamic_cast<const OptionStatement*>(stmt)) {
        output += pad + "_labels.push_back(\"" + generateExpression(optState->displayText) + "\");\n";
        // Check if there is a goto or if function should break
        if (optState->transition) {
            output += pad + "_actions.push_back([&]() { _transitioned = true; "
                + optState->transition->destinationNode + "(); });\n";
        }
        else {
            output += pad + "_actions.push_back([&]() {});\n";
        }
        return output;
    }

    if (const IfStatement* ifs = dynamic_cast<const IfStatement*>(stmt))
        return generateIf(ifs, indent, false, generateOption);

    throw std::runtime_error("OptionSet may only contain Option or if statements");
}

std::string generateSwineSpecific (const Statement* statement, int indent) { 
    
    std::string pad(indent * 4, ' ');
    std::string output = "";

    if (const GotoStatement* gotoState = dynamic_cast<const GotoStatement *>(statement)) {
        return pad + gotoState->destinationNode + "();\n" + pad + "return;\n";
    }
    
    if (const OptionStatement* optionState = dynamic_cast<const OptionStatement *>(statement)){
        output += pad + "std::cout << " + generateExpression(optionState->displayText) + "<< std::endl;\n";

        if (optionState->transition) {
            output += pad + optionState->transition->destinationNode + "();\n";
			output += pad + "return;\n";
        }
        return output;
    }

    if (const OptionSetStatement* optionSetState = dynamic_cast<const OptionSetStatement *>(statement)){
        output += "{\n";
        output += pad + "std::vector<std::string> _labels;\n";
        output += pad + "std::vector<std::function<void()>> _actions;\n";
        output += pad + "bool _transitioned = false;\n";

        for (const Statement* statement : optionSetState->body)
            output += generateOption(statement, indent + 1);

        output += pad + "while (true) {\n";
        output += pad + "    for (size_t i = 0; i < _labels.size(); i++) {\n";
        output += pad + "        std::cout << (i + 1) << \": \" << _labels[i] << \"\\n\";\n";
        output += pad + "    }\n";
        output += pad + "    std::cout << \"Enter your decision: \";\n";
        output += pad + "    std::string input;\n\n";
        output += pad + "    if (!std::getline(std::cin, input)) return;\n";
        output += pad + "    int choice = 0;\n";
        output += pad + "    try {\n";
        output += pad + "        choice = std::stoi(input);\n";
        output += pad + "    } catch (const std::exception&) {\n";
        output += pad + "        std::cout << \"Invalid input. Try again.\\n\";\n";
        output += pad + "    continue;\n";
        output += pad + "    }\n";
        output += pad + "    if (choice < 1 || choice > (int)_actions.size()) {\n";
        output += pad + "        std::cout << \"Invalid input. Try again.\\n\";\n";
        output += pad + "        continue;\n";
        output += pad + "    }\n";
        output += pad + "    _actions[choice - 1]();\n";
        output += pad + "    break;\n";
        output += pad + "}\n";
        output += pad + "if (_transitioned) return;\n";
        output += "}\n";

        return output;
    }

    if (const NodeDeclaration* nodeDecl = dynamic_cast<const NodeDeclaration*>(statement)) {
        output += "void " + nodeDecl->nodeName + "() {\n";
        output += generateBlock(nodeDecl->body, indent + 1);
        output += "}\n\n";
        return output;
    }

    throw std::runtime_error(std::string("generateSwineSpecific: unhandled node ") + typeid(*statement).name());
} 

// Generates all Node and function declarations so they can be called before their definitions.
std::string generateDeclarations(const std::vector<Statement*>& statements) {
    std::string output = "";
    for (const Statement* statement : statements) {
        if (const NodeDeclaration* nodeDec = dynamic_cast<const NodeDeclaration*>(statement)) {
            output += "void " + nodeDec->nodeName + "();\n";
        }
		if (const FunctionDeclaration* funcDec = dynamic_cast<const FunctionDeclaration*>(statement)) {
            if (funcDec->name != "start") {
                output += mapType(funcDec->returnType) + " " + funcDec->name + "(";
                for (size_t i = 0; i < funcDec->parameters.size(); i++) {
                    const auto& param = funcDec->parameters[i];
                    output += mapType(param.first) + " " + param.second;
                    if (i < funcDec->parameters.size() - 1)
                        output += ", ";
                }
                output += ");\n";
            }
		}
    }
    output += "\n";
    return output;
}

// ----------- Main Generation Functions -----------

void handleStatement(Statement* statement, std::ofstream* output, int indent = 1) {
    *output << generateStatement(statement, indent);
}

std::string GenerateCode(const Program* program) {
    std::string outputPath = "./GeneratedCode.cpp";
    std::ofstream outputFile(outputPath);

    if (!outputFile.is_open()) {
        std::cerr << "Unable to open output file: " << outputPath << "\n";
        exit(EXIT_FAILURE);
    }
    outputFile << "#include <iostream>\n"
        << "#include <array>\n"
        << "#include <string>\n"
        << "#include <vector>\n"
        << "#include <functional>\n"
        << "#include <exception>\n"
        << "#include <stdexcept>\n"
        << "#include <cstddef>\n\n";

    outputFile << generateDeclarations(program->declarations);

    for (auto* statement : program->declarations) {
        handleStatement(statement, &outputFile);
    }

    return outputPath;
}