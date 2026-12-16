#ifndef __PARSER_H__
#define __PARSER_H__
#include <vector>
#include <stdexcept>
#include <string>
#include "../common/token.h"
#include "../common/myStack.h"
#include "../common/variableTable.h"

bool isBinaryOperator(TokenType type) 
{
    return type == TokenType::PLUS || type == TokenType::MINUS || type == TokenType::MULTIPLY || type == TokenType::DIVIDE || type == TokenType::POWER;
}

bool isOperator(TokenType type)                
{
    return isBinaryOperator(type) || type == TokenType::UNARYMINUS;
}

bool isRightAssociative(TokenType type)
{
    return type == TokenType::POWER || type == TokenType::UNARYMINUS;
}

int getPrecedence(TokenType type)
{
    switch (type)
    {
    case TokenType::MINUS:
    case TokenType::PLUS:
        return 1;

    case TokenType::DIVIDE:
    case TokenType::MULTIPLY:
        return 2;

    case TokenType::UNARYMINUS:
        return 3;

    case TokenType::POWER:
        return 4;

    default:
        return -1;
    }
}

[[noreturn]] void syntaxError(const std::string& message, std::size_t position)
{
    throw std::runtime_error(message + " at position " + std::to_string(position));
}

class Parser
{
public:
    std::vector<Token> parse(const std::vector<Token>& tokens) const                    // проверяет выражение и преобразует его в запись для вычисления
    {
        std::vector<Token> output; 
        myStack<Token> operatorStack;

        auto pushOperator = [&](const Token& op)
        {
                while (!operatorStack.empty() && isOperator(operatorStack.top().type))
                {
                    TokenType topType = operatorStack.top().type;

                    int topPrecedence = getPrecedence(topType);
                    int currentPrecedence = getPrecedence(op.type);

                    if (topPrecedence > currentPrecedence || (topPrecedence == currentPrecedence && !isRightAssociative(op.type)))
                    {
                        output.push_back(operatorStack.top());
                        operatorStack.pop();
                    }
                    else
                    {
                        break;
                    }
                }

                operatorStack.push(op);
        };
         
        bool expectOperand = true;  //изначально мы ждём операнд = число

        int consecutiveSigns = 0;


        for (std::size_t i = 0; i < tokens.size(); ++i)
        {
            const Token& currentToken = tokens[i];

            if (currentToken.type == TokenType::PLUS || currentToken.type == TokenType::MINUS)
            {
                consecutiveSigns++;

                if (consecutiveSigns > 2)
                    syntaxError("Too many consecutive signs (maximum is 2)",currentToken.position);
            }
            else
            {
                consecutiveSigns = 0;                    // любой другой токен прерывает последовательность знаков
            }
            
            if (currentToken.type == TokenType::END)
            {
                if (i == 0)
                    syntaxError("Empty expression", currentToken.position);

                if (i != tokens.size() - 1)
                    syntaxError("Tokens after end of expression",tokens[i + 1].position);

                if (expectOperand)
                    syntaxError("Expected operand before end of expression",currentToken.position);


                while (!operatorStack.empty())
                {
                        if (operatorStack.top().type == TokenType::LEFTPAREN)
                            syntaxError("Unclosed opening parenthesis",operatorStack.top().position);

                        output.push_back(operatorStack.top());
                        operatorStack.pop();
                }

                return output;
            }

            if (currentToken.type == TokenType::NUMBER || currentToken.type == TokenType::IDENTIFIER)
            {
                if (!expectOperand)
                {
                    if (i > 0 && tokens[i - 1].type == TokenType::RIGHTPAREN)
                    {
                        Token implicitMultiply = {TokenType::MULTIPLY,"*",currentToken.position,std::nullopt};

                        pushOperator(implicitMultiply);
                        expectOperand = true;
                    }
                    else
                        syntaxError("Missing operator before number",currentToken.position);
                }

                output.push_back(currentToken);
                expectOperand = false;

                continue;
            }
            
            if (currentToken.type == TokenType::LEFTPAREN)
            {
                if (!expectOperand)
                {
                    Token implicitMultiply = { TokenType::MULTIPLY, "*",currentToken.position,std::nullopt };
                    pushOperator(implicitMultiply);
                    expectOperand = true;
                }

                operatorStack.push(currentToken);
                continue;
            }

            if (currentToken.type == TokenType::RIGHTPAREN)
            {
                if (expectOperand)
                    syntaxError("Expected operand before closing parenthesis", currentToken.position);

                bool foundLeftParen = false;

                while (!operatorStack.empty())
                {
                    if (operatorStack.top().type == TokenType::LEFTPAREN)
                    {
                        operatorStack.pop();
                        foundLeftParen = true;
                        break;
                    }

                    output.push_back(operatorStack.top());
                    operatorStack.pop();
                }

                if (!foundLeftParen)
                    syntaxError("Unmatched closing parenthesis",currentToken.position);

                expectOperand = false;
                continue;
            }

            if (currentToken.type == TokenType::PLUS && expectOperand)
            {
                continue;
            }

            if (currentToken.type == TokenType::MINUS && expectOperand)
            {
                Token unaryMinus = currentToken;
                unaryMinus.type = TokenType::UNARYMINUS;

                operatorStack.push(unaryMinus);
                continue;
            }

            if (isBinaryOperator(currentToken.type))
            {
                if (expectOperand) 
                    syntaxError("Operator without left operand",currentToken.position);

                pushOperator(currentToken);

                expectOperand = true;
                continue;
            }

            syntaxError("Unexpected token", currentToken.position);
        }

        throw std::runtime_error("Missing End token");
    };

    ParsedStatement parseStatement(const std::vector<Token>& tokens) const
    {
        if (tokens.size() >= 2 && tokens[0].type == TokenType::IDENTIFIER && tokens[1].type == TokenType::ASSIGN)                 // проверяем, начинается ли строка с конструкции IDENTIFIER ASSIGN
        {
            std::string variableName = tokens[0].lexeme;

            std::vector<Token> expressionTokens(tokens.begin() + 2, tokens.end());                                           // правая часть выражения 
            std::vector<Token> rpn = parse(expressionTokens);

            return  { StatementType::ASSIGNMENT,variableName,rpn };         // мы даём значение перменной 
        }

        return { StatementType::EXPRESSION,"", parse(tokens) };    // вместо переменной у нас полноценное выражение 
    };

};
#endif  // __PARSER.H__
