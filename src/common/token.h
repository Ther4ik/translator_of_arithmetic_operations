#ifndef __TOKEN_H__
#define __TOKEN_H__
#include <optional>
#include <cstddef>
#include <string>

enum class TokenType
{
    NUMBER,
    IDENTIFIER,  
           
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    POWER,
    ASSIGN,

    UNARYMINUS,

    LEFTPAREN,
    RIGHTPAREN,

    END
};

struct Token                             // cтруктура отдельного токена
{
    TokenType type;                      
    std::string lexeme;                  
    std::size_t position;                 
    std::optional<double> numberValue;    
};
#endif // __TOKEN_H__