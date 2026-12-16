#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "../src/evaluator/evaluator.h"

class EvaluatorTests : public ::testing::Test
{
protected:
    Evaluator evaluator;
    VariableTable variables;

    Token number(double value)
    {
        return { TokenType::NUMBER, std::to_string(value),0, value };
    }

    Token identifier(const std::string& name)
    {
        return { TokenType::IDENTIFIER, name, 0,std::nullopt};
    }

    Token operation(TokenType type)
    {
        return { type, "", 0, std::nullopt };
    }

    double evaluate(const std::vector<Token>& rpn) const
    {
        return evaluator.evaluate(rpn, variables);
    }
};

TEST_F(EvaluatorTests, Addition)
{
    const std::vector<Token> rpn = { number(2), number(3), operation(TokenType::PLUS) };

    EXPECT_DOUBLE_EQ(evaluate(rpn), 5.0);
}

TEST_F(EvaluatorTests, Subtraction)
{
    const std::vector<Token> rpn = { number(10), number(3), operation(TokenType::MINUS)};

    EXPECT_DOUBLE_EQ(evaluate(rpn), 7.0);
}

TEST_F(EvaluatorTests, Multiplication)
{
    const std::vector<Token> rpn = {number(3), number(4), operation(TokenType::MULTIPLY)};

    EXPECT_DOUBLE_EQ(evaluate(rpn), 12.0);
}

TEST_F(EvaluatorTests, Division)
{
    const std::vector<Token> rpn = {number(10), number(2), operation(TokenType::DIVIDE)};

    EXPECT_DOUBLE_EQ(evaluate(rpn), 5.0);
}

TEST_F(EvaluatorTests, Power)
{
    const std::vector<Token> rpn = {number(2), number(3), operation(TokenType::POWER)};

    EXPECT_DOUBLE_EQ(evaluate(rpn), 8.0);
}

TEST_F(EvaluatorTests, UnaryMinus)
{
    const std::vector<Token> rpn = {number(5), operation(TokenType::UNARYMINUS)};

    EXPECT_DOUBLE_EQ(evaluate(rpn), -5.0);
}

TEST_F(EvaluatorTests, EvaluateVariable)
{
    variables["x"] = 42.0;

    const std::vector<Token> rpn = { identifier("x") };

    EXPECT_DOUBLE_EQ(evaluate(rpn), 42.0);
}

TEST_F(EvaluatorTests, EvaluateExpressionWithSeveralVariables)
{
    variables["x"] = 5.0;
    variables["y"] = 3.0;

    // x + y * 2 -> x y 2 * +
    const std::vector<Token> rpn = {
        identifier("x"),
        identifier("y"),
        number(2),
        operation(TokenType::MULTIPLY),
        operation(TokenType::PLUS)
    };

    EXPECT_DOUBLE_EQ(evaluate(rpn), 11.0);
}

TEST_F(EvaluatorTests, EvaluateParenthesizedExpressionWithVariables)
{
    variables["x"] = 5.0;
    variables["y"] = 3.0;

    // (x + y) * (x - y) -> x y + x y - *
    const std::vector<Token> rpn = {
        identifier("x"),
        identifier("y"),
        operation(TokenType::PLUS),
        identifier("x"),
        identifier("y"),
        operation(TokenType::MINUS),
        operation(TokenType::MULTIPLY)
    };

    EXPECT_DOUBLE_EQ(evaluate(rpn), 16.0);
}

TEST_F(EvaluatorTests, UndefinedVariable)
{
    const std::vector<Token> rpn = { identifier("unknown") };

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, DivisionByZero)
{
    const std::vector<Token> rpn = {number(5), number(0), operation(TokenType::DIVIDE)};

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, TooManyOperands)
{
    const std::vector<Token> rpn = { number(2), number(3) };

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, NotEnoughOperandsForBinaryOperator)
{
    const std::vector<Token> rpn = {number(2), operation(TokenType::PLUS)};

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, NotEnoughOperandsForUnaryMinus)
{
    const std::vector<Token> rpn = { operation(TokenType::UNARYMINUS) };

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, EmptyExpression)
{
    const std::vector<Token> rpn;

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, NumberTokenWithoutValue)
{
    const std::vector<Token> rpn = {
        { TokenType::NUMBER, "5", 0, std::nullopt }
    };

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}

TEST_F(EvaluatorTests, UnexpectedTokenInRpn)
{
    const std::vector<Token> rpn = { operation(TokenType::END) };

    EXPECT_THROW(evaluate(rpn), std::runtime_error);
}
