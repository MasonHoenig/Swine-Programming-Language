#define DRIVER_H

#pragma once

#include <string>

#include "../Lexer/Lexer.h"
#include "../Parser/Parser.h"
#include "../SemanticAnalysis/SemanticAnalysis.h"
#include "../CodeGeneration/CodeGeneration.h"
#include "../Parser/AST.h"

int RunCompiler(const std::string& inputPath);