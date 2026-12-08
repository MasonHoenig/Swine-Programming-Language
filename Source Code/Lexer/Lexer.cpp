#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <fstream>
#include <algorithm>
#include "Lexer.h"

std::string getTokenTypeName(TokenType type)
{
    switch (type) {
    case TokenType::Keyword:
        return "Keyword";
    case TokenType::VarType:
        return "VarType";
    case TokenType::VarName:
        return "VarName";
    case TokenType::Integer:
        return "Integer";
    case TokenType::Decimal:
        return "Decimal";
    case TokenType::Word:
        return "Word";
    case TokenType::BoolValue:
        return "BoolValue";
    case TokenType::Assign:
        return "Assign";
    case TokenType::Math:
        return "Math";
    case TokenType::Quote:
        return "Quote";
    case TokenType::Semicolon:
        return "Semicolon";
    case TokenType::Comma:
        return "Comma";
    case TokenType::Parentheses:
        return "Parentheses";
    case TokenType::Comparison:
        return "Comparison";
    case TokenType::UNKNOWN:
        return "UNKNOWN";
    case TokenType::EndFileMarker:
        return "End of file";
    default:
        return "ERROR: Unknown TokenType";
    }
}

std::vector<Token> RunLexerLine(std::string input, int line, int vecSize, bool commenting, std::vector<std::string> vars, bool& hasUnknownToken) {
    std::vector<Token> lineSet;

    LexicalAnalyzer lexer(input);
    lineSet = lexer.tokenize(line, vecSize, commenting, vars, hasUnknownToken);

    return lineSet;
}

//assume the file type is correct
std::vector<Token> RunLexerProgram(const std::string& filePath) {
    std::vector<Token> tokenSet;
    int line = 1;
    std::string programLine;
    std::vector<std::string> vars;
    bool commenting = false;
    bool hasUnknownToken = false;

    try {
        std::ifstream file(filePath);
        if (file.is_open()) {
            while (getline(file, programLine)) {
                std::vector<Token> newLine = RunLexerLine(programLine, line, tokenSet.size(), commenting, vars, hasUnknownToken);
                if (newLine.size() > 0 && newLine.back().type == TokenType::UnclosedComment) {
                    commenting = true;
                    newLine.pop_back();
                }
                else {
                    commenting = false;
                }

                /*if (newLine.size() >= 3 && newLine[0].type == TokenType::Keyword && (newLine[0].value == "variable" || newLine[0].value == "function")) {
                    size_t nameIdx = (newLine[1].value == "array") ? 3 : 2;
                    if (newLine.size() > nameIdx && newLine[nameIdx].type == TokenType::VarName) {
                        vars.push_back(newLine[nameIdx].value);
                    }
                } else if (newLine.size() >= 3 && newLine[1].type == TokenType::Keyword && newLine[1].value == "array" && newLine[3].type == TokenType::VarName) {
                    vars.push_back(newLine[3].value);
                }*/
                if (newLine.size() >= 3 && newLine[0].type == TokenType::Keyword) {
                    if ((newLine[0].value == "variable" || newLine[0].value == "array") && newLine[2].type == TokenType::VarName) {
                        vars.push_back(newLine[2].value);
                    //} else if (newLine[1].type == TokenType::Keyword && newLine[1].value == "array" && newLine[3].type == TokenType::VarName) {
                        //vars.push_back(newLine[3].value);
                    } else if (newLine[0].value == "function" && newLine[2].type == TokenType::VarName) {
                        vars.push_back(newLine[2].value);
                        for (int i = 3; i < newLine.size(); ++i) {
                            if (newLine[i].type == TokenType::VarName) {
                                vars.push_back(newLine[i].value);
                            }
                        }
                    } else if (newLine[0].value == "for") {
                        for (int i = 1; i < newLine.size(); ++i) {
                            if (newLine[i].type == TokenType::VarName) {
                                vars.push_back(newLine[i].value);
                            }
                        }
                    } else if (newLine[0].value == "Node" && newLine[1].type == TokenType::VarName) {
                        vars.push_back(newLine[1].value);
                    }
                } else if (newLine.size() >= 2 && newLine[0].type == TokenType::Keyword && newLine[0].value == "Node" && newLine[1].type == TokenType::VarName) {
                    vars.push_back(newLine[1].value);
                }

                tokenSet.insert(tokenSet.end(), newLine.begin(), newLine.end());

                line++;
            }
        }

        if (hasUnknownToken) {
            throw std::runtime_error("Unknown tokens found.");
        }

        int finalOff = tokenSet.size() + 1;
        SourceLocation endFileLocation = { line, 0, finalOff };
        tokenSet.emplace_back(TokenType::EndFileMarker, "0", endFileLocation);

        return tokenSet;
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Lexer Error: " << e.what() << std::endl;
        throw;
    }
    catch (const std::exception& e) {
        std::cerr << "Unexpected Error: " << e.what() << std::endl;
        throw;
    }
}

/*int main(int argc, char *argv[]){
    std::vector<Token> output = RunLexerProgram("textProgram.txt");

   for (int i = 0; i < output.size(); i++) {
        std::cout << getTokenTypeName(output[i].type) << std::endl;
        std::cout << output[i].value << std::endl;
        std::cout << output[i].sourceLocal.line << " " << output[i].sourceLocal.column << " " << output[i].sourceLocal.offset << std::endl;
    }
    return 0;
}*/