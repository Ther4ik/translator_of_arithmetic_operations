#include <iostream>
#include "lexer/lexer.h"
#include "parser/parser.h"




int main()
{
    Lexer lexer;
    Parser parser;

    std::string expression;

    std::cout << "Arithmetic Translator\n";
    std::cout << "Enter 'end' to exit.\n\n";


    while (true)
    {
        std::cout << "Expression: ";

        if (!std::getline(std::cin, expression))
        {
            break;
        }

        if (expression == "end")
        {
            std::cout << "Program finished.\n";
            break;
        }

        try
        {
            std::vector<Token> tokens = lexer.tokenize(expression);

            std::vector<Token> rpn = parser.parse(tokens);

            std::cout << "RPN: ";

            for (const Token& token : rpn)
            {
                if (token.type == TokenType::UNARYMINUS)
                {
                    std::cout << "UNARY_MINUS ";
                }
                else
                {
                    std::cout << token.lexeme << " ";
                }
            }

            std::cout << '\n';
        }
        catch (const std::exception& e)
        {
            std::cout << "Error: " << e.what() << '\n';
        };
    }
}
