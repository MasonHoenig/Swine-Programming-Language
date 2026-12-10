#define DRIVER_H

#pragma once

#include <string>

#include "../Lexer/Lexer.h"
#include "../Parser/Parser.h"
#include "../Parser/AST.h"
#include "../SemanticAnalysis/SemanticAnalysis.h"
#include "../CodeGeneration/CodeGeneration.h"

int RunCompiler(const std::string& inputPath);