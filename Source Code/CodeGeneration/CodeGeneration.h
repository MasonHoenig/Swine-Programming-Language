#pragma once

#include "../Parser/AST.h"

#include <string>
#include <sstream>
#include <unordered_map>

const std::unordered_map<std::string, std::string> typeMap = {
    { "number", "int" },
    { "decimal", "double"},
    { "word", "std::string" },
    { "bool", "bool" },
    { "void", "void"}
};

// generates code for one statement at the current indent level, helps with compound statements (while/if, etc)
using StatementGenerator = std::string(*)(const Statement*, int);

std::string mapType(const std::string& type);
std::string generateExpression(const Expression* expr);
std::string generateStatement(const Statement* statement, int indent);
std::string generateIf(const IfStatement* node, int indent, bool isElseIf = false, StatementGenerator generator = generateStatement);
std::string generateBlock(const std::vector<Statement*>& block, int indent);
std::string generateCondition(const Expression* expr);
std::string generateOption(const Statement* statement, int indent);
std::string generateSwineSpecific(const Statement* statement, int indent);
std::string generateDeclarations(const std::vector<const Statement*>& statements);

std::string GenerateCode(const Program* program);