#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <cstdlib>
#include <algorithm>
#include <iomanip>

#include "lexer/lexer.h"
#include "parser/parser.h"
#include "evaluator/evaluator.h"
#include "common/variableTable.h"

    void clearScreen()
    {
        std::system("cls"); // Для Windows
    }

    void showMenu()
    {
        std::cout << "==================================\n";
        std::cout << "      ARITHMETIC TRANSLATOR\n";
        std::cout << "==================================\n";
        std::cout << "1. Evaluate an expression\n";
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
            case TokenType::IDENTIFIER:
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

    void printVariables(const VariableTable& variables)
    {
        if (variables.empty())
        {
            std::cout << "\nNo variables have been defined yet.\n\n";
            return;
        }

        // Сортируем имена, чтобы вывод всегда был в одном порядке.
        std::vector<std::string> names;
        names.reserve(variables.size());

        for (const auto& entry : variables)
        {
            names.push_back(entry.first);
        }

        std::sort(names.begin(), names.end());

        std::cout << "\nVariables:\n";

        for (const std::string& name : names)
        {
            std::cout << "  " << name << " = "
                << std::setprecision(15)
                << variables.at(name) << '\n';
        }

        std::cout << '\n';
    }

    // Возвращает false, если пользователь завершил ввод через EOF.
    bool runCalculator(
        const Lexer& lexer,
        const Parser& parser,
        const Evaluator& evaluator,
        VariableTable& variables)
    {
        while (true)
        {
            std::string expression;

            std::cout << "\nEnter an expression, 'vars' to show variables "
                "or 'back' to return: ";

            if (!std::getline(std::cin, expression))
                return false;

            if (expression == "back")
                return true;

            if (expression == "vars")
            {
                printVariables(variables);
                continue;
            }

            try
            {
                // 1. Лексический анализ
                const std::vector<Token> tokens =
                    lexer.tokenize(expression);

                const ParsedStatement statement = parser.parseStatement(tokens);                       // проверяем: это выражение или присваивание?
                const double result = evaluator.evaluate(statement.rpn, variables);                    // вычисляем правую часть выражения

                std::cout << "RPN: ";
                printRpn(statement.rpn);
                std::cout << '\n';

                if (statement.type == StatementType::ASSIGNMENT)
                {
                    // Сохраняем значение только после успешного вычисления.
                    variables[statement.variableName] = result;

                    std::cout << statement.variableName << " = "
                        << std::setprecision(15) << result
                        << " (variable saved)\n\n";
                }
                else
                {
                    std::cout << "Result: "
                        << std::setprecision(15) << result
                        << "\n\n";
                }
            }
            catch (const std::exception& exception)
            {
                std::cout << "Error: " << exception.what() << "\n\n";
            }
        }
    }

int main()
{
    Lexer lexer;
    Parser parser;
    Evaluator evaluator;
    VariableTable variables;
     
    while (true)
    {
        clearScreen();
        showMenu();

        std::string choice;

        if (!std::getline(std::cin, choice))
            break;

        if (choice == "1")
        {
            if (!runCalculator(lexer, parser, evaluator, variables))
                break;
        }
        else if (choice == "0")
        {
            std::cout << "Program finished.\n";
            break;
        }
        else
        {
            std::cout << "Unknown option. Press Enter to continue...";
            std::string pause;
            if (!std::getline(std::cin, pause))
                break;
        }
    }

    return 0;
}
