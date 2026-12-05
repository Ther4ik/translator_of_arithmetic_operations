#ifndef __TOKEN_H__
#define __TOKEN_H__

enum class TokenType
{
    Number,
    Plus,
    Minus,
    Multiply,
    Divide,
    LeftParen,
    RightParen,
    End
};

struct Token
{
    TokenType type;
    char value = ' ';
};


#endif // __TOKEN_H__