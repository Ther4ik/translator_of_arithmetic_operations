#include <iostream>
#include "lexer/lexer.h"

int main()
{
    Lexer lexer;

    std::string expression = "(15 + 3.5) * 2";

    try
    {
        auto tokens = lexer.tokenize(expression);

        for (const Token& token : tokens)
        {
            std::cout << token.lexeme
                << " | position: " << token.position
                << '\n';
        }
    }
    catch (const std::exception& e)
    {
        std::cout << "Error: " << e.what() << '\n';
    }

    return 0;
}