#ifndef __EVALUATOR_H__
#define __EVALUATOR_H__

#include <vector>
#include <string>
#include "../common/myStack.h"
#include "../common/token.h"
#include "../common/variableTable.h"

class Evaluator
{
public:
	double evaluate(const std::vector<Token>& rpn, const VariableTable& variables) const
	{
		myStack<double> numberStack;

		for (const Token& currentToken : rpn)
		{
			switch (currentToken.type)
			{
			case TokenType::NUMBER:
			{
				if (!currentToken.numberValue.has_value())                //проверяем а есть ли у нас число в поле numberValue
					throw std::runtime_error("Number token has no value at position " + std::to_string(currentToken.position));

				numberStack.push(*currentToken.numberValue);
				break;
			}
			case TokenType::IDENTIFIER:
			{
				auto it = variables.find(currentToken.lexeme);

				if (it == variables.end())
					throw std::runtime_error("Undefined variable: " + currentToken.lexeme);

				numberStack.push(it->second);     // передаём значение в перменной в стек чисел
				break;
			}
			case TokenType::UNARYMINUS:
			{
				if (numberStack.empty())
					throw std::runtime_error("Not enough operands for unary minus");

				double operand = numberStack.top();
				numberStack.pop();

				numberStack.push(-operand);
				break;
			}
			case TokenType::PLUS:
			case TokenType::MINUS:
			case TokenType::MULTIPLY:
			case TokenType::DIVIDE:
			case TokenType::POWER:
			{
				if (numberStack.empty())
					throw std::runtime_error("Not enough operands for binary operator");

				double rightOperand = numberStack.top();
				numberStack.pop();

				if (numberStack.empty())
					throw std::runtime_error("Not enough operands for binary operator");

				double leftOperand = numberStack.top();
				numberStack.pop();

				double result = 0.0;

				switch (currentToken.type)
				{
				case TokenType::PLUS:
					result = leftOperand + rightOperand;
					break;

				case TokenType::MINUS:
					result = leftOperand - rightOperand;
					break;

				case TokenType::MULTIPLY:
					result = leftOperand * rightOperand;
					break;

				case TokenType::DIVIDE:
				{
					if (rightOperand == 0.0)
						throw std::runtime_error("Division by zero");

					result = leftOperand / rightOperand;
					break;
				}
				case TokenType::POWER:
				{
					result = std::pow(leftOperand, rightOperand);
					break;
				}

				default:
					break;
				}

				numberStack.push(result);
				break;
			}
			default:
				throw std::runtime_error("Unexpected token in RPN at position " + std::to_string(currentToken.position));
			}
		}

		if (numberStack.empty())
			throw std::runtime_error("Expression has no result");

		double answer = numberStack.top();
		numberStack.pop();

		if (!numberStack.empty())     // защита, если из парсера передана запись 2 3 4
			throw std::runtime_error("Invalid expression: too many operands");

		return answer;
	}
};

#endif  // __EVALUATOR.H__
