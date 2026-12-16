#ifndef __VARIABLETABLE_H__
#define __VARIABLETABLE_H__

#include <unordered_map>
#include <string>
#include <vector>
#include "token.h"

using VariableTable = std::unordered_map<std::string, double>;  //переменная + значение

enum class StatementType
{
    EXPRESSION,      // выражение 
    ASSIGNMENT      // переменная 
};

struct ParsedStatement
{
    StatementType type;
    std::string variableName;
    std::vector<Token> rpn;
};

#endif