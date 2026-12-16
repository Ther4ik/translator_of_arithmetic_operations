#ifndef __VARIABLETABLE_H__
#define __VARIABLETABLE_H__

#include <unordered_map>
#include <string>
#include <vector>
#include "token.h"

using VariableTable = std::unordered_map<std::string, double>;

enum class StatementType
{
    EXPRESSION,
    ASSIGNMENT
};

struct ParsedStatement
{
    StatementType type;
    std::string variableName;
    std::vector<Token> rpn;
};

#endif