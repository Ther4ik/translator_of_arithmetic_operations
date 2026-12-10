#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <cstdlib>

#include "lexer/lexer.h"
#include "parser/parser.h"
#include "evaluator/evaluator.h"

bool loop = false;

namespace
{
    void clearScreen()
    {
        system("cls");
    }

    void show()
    {
        std::cout << "==================================\n";
        std::cout << "      ARITHMETIC TRANSLATOR\n";
        std::cout << "==================================\n";
        std::cout << "1. Evaluate an expression\n";
        // std::cout << "2. Run tests from file\n";
        std::cout << "0. Exit\n";
        std::cout << "Select an option: ";
    }

    void printRpn(const std::vector<Token>& rpn)
    {
        for (const Token& token : rpn)
        {
            switch (token.type)
            {
            case TokenType::NUMBER:
                std::cout << token.lexeme;
                break;
            case TokenType::PLUS:
                std::cout << "+";
                break;
            case TokenType::MINUS:
                std::cout << "-";
                break;
            case TokenType::UNARYMINUS:
                std::cout << "UNARY_MINUS";
                break;
            case TokenType::MULTIPLY:
                std::cout << "*";
                break;
            case TokenType::DIVIDE:
                std::cout << "/";
                break;
            case TokenType::POWER:
                std::cout << "^";
                break;
            default:
                std::cout << "<?>";
                break;
            }

            std::cout << ' ';
        }
    }

    void evaluateInteractive(
        const Lexer& lexer,
        const Parser& parser,
        const Evaluator& evaluator)
    {
        std::string expression;
        std::cout << "\nEnter an expression (or 'back' to return): ";

        if (!std::getline(std::cin, expression))
            return;

        if (expression == "back")
        {
            loop = false;
            return;
        }

        try
        {
            const std::vector<Token> tokens = lexer.tokenize(expression);
            const std::vector<Token> rpn = parser.parse(tokens);
            const double result = evaluator.evaluate(rpn);

            std::cout << "RPN:    ";
            printRpn(rpn);
            std::cout << "\nResult: " << result << "\n\n";
        }
        catch (const std::exception& exception)
        {
            std::cout << "Error: " << exception.what() << "\n\n";
        }
    }
}


void waitForEnter()
{
    std::string pause;
    std::getline(std::cin, pause);
}

int main()
{
    Lexer lexer;
    Parser parser;
    Evaluator evaluator;

    while (true)
    {
        clearScreen();
        show();

        std::string choice;

        if (!std::getline(std::cin, choice))
            break;

        if (choice == "1")
        {
            loop = true;
            while (loop)
                evaluateInteractive(lexer, parser, evaluator);
        }
        else if (choice == "0")
        {
            std::cout << "Program finished.\n";
            break;
        }
        else
        {
            std::cout << "Unknown option. Press Enter...";
            waitForEnter();
            clearScreen();
        }
    }
}
