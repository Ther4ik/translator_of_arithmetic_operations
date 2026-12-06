#ifndef __TOKEN_H__
#define __TOKEN_H__
#include <optional>
#include <cstddef>

enum class TokenType
{
    NUMBER,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    LEFTPAREN,
    RIGHTPAREN,
    END
};

struct Token                           // cтруктура отдельного токена
{
    TokenType type;                      
    std::string lexeme;                  // хотел сделать char, но так как число может быть 123,то string  
    std::size_t position;                 
    std::optional<double> numberValue;    
};
#endif // __TOKEN_H__