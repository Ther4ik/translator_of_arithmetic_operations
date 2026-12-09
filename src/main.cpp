#include <iostream>
#include <string>
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "evaluator/evaluator.h"

int main()
{
    Lexer lexer;
    Parser parser;
    Evaluator evaluator;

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

            double result = evaluator.evaluate(rpn);

            // Диагностика Evaluator
            std::cout << "\n--- EVALUATOR ---\n";
            std::cout << "Result: [" << result << "]\n\n";
            
        }
        catch (const std::exception& e)
        {
            std::cout << "Error: " << e.what() << '\n';
        };
    }
}
