#ifndef __LEXER_H__
#define __LEXER_H__

#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>
#include "../common/token.h"

class Lexer
{
public:
    std::vector<Token> tokenize(const std::string& expression) const
    {
        std::vector<Token> tokens;
        std::size_t i = 0;

        while (i < expression.size())
        {
            char c = expression[i];

            if (std::isspace(static_cast<unsigned char>(c)))
            {
                ++i;
                continue;
            }


            if (std::isdigit(static_cast<unsigned char>(c)))                                                  // считываем число
            {
                std::size_t start = i;

                while (i < expression.size() && std::isdigit(static_cast<unsigned char>(expression[i]))) i++;

                if (i < expression.size() && expression[i] == '.')
                {
                    i++;

                    if (i >= expression.size() || !std::isdigit(static_cast<unsigned char>(expression[i])))      // обрабатываем ошибку
                    {
                        throw std::runtime_error("Invalid number at position " + std::to_string(start));
                    }

                    while (i < expression.size() && std::isdigit(static_cast<unsigned char>(expression[i]))) i++;
                }

                std::string number = expression.substr(start, i - start);

                tokens.push_back({ TokenType::NUMBER,number,start,std::stod(number)});

                continue;
            }

            if (std::isalpha(static_cast<unsigned char>(c)) || c == '_')                                 // распазноём переменную 
            {
                std::size_t start = i;

                while (i < expression.size() && (std::isalnum(static_cast<unsigned char>(expression[i])) || expression[i] == '_')) i++;

                std::string identifier = expression.substr(start, i - start);

                tokens.push_back({TokenType::IDENTIFIER,identifier,start,std::nullopt});
                continue;
            }

                switch (c)
                {
                case '-':
                    tokens.push_back({ TokenType::MINUS,"-",i,std::nullopt });
                    break;

                case '+':
                    tokens.push_back({ TokenType::PLUS,"+",i,std::nullopt });
                    break;

                case '*':
                    tokens.push_back({ TokenType::MULTIPLY,"*",i,std::nullopt });
                    break;

                case '/':
                    tokens.push_back({ TokenType::DIVIDE,"/",i,std::nullopt });
                    break;

                case '^':
                    tokens.push_back({ TokenType::POWER,"^",i,std::nullopt });
                    break;

                case '(':
                    tokens.push_back({ TokenType::LEFTPAREN,"(",i,std::nullopt });
                    break;

                case ')':
                    tokens.push_back({ TokenType::RIGHTPAREN,")",i,std::nullopt });
                    break;

                case '=':
                    tokens.push_back({TokenType::ASSIGN,"=",i,std::nullopt });
                    break;

                default:
                    throw std::runtime_error("Unknown character at position " + std::to_string(i));
                    break;
                }
            i++;
        }

        tokens.push_back({ TokenType::END,"",expression.size(),std::nullopt });

        return tokens;
    }
};

#endif  // __LEXER_H__
