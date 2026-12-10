#include <gtest/gtest.h>

#include "../src/evaluator/evaluator.h"

class EvaluatorTests : public ::testing::Test
{
protected:
    Evaluator evaluator;

    Token number(double value)
    {
        return {
            TokenType::NUMBER,
            std::to_string(value),
            0,
            value
        };
    }

    Token operation(TokenType type)
    {
        return { type, "", 0, std::nullopt };
    }
};

TEST_F(EvaluatorTests, Addition)
{
    std::vector<Token> rpn = {
        number(2),
        number(3),
        operation(TokenType::PLUS)
    };

    EXPECT_DOUBLE_EQ(evaluator.evaluate(rpn), 5.0);
}

TEST_F(EvaluatorTests, Subtraction)
{
    std::vector<Token> rpn = {
        number(10),
        number(3),
        operation(TokenType::MINUS)
    };

    EXPECT_DOUBLE_EQ(evaluator.evaluate(rpn), 7.0);
}

TEST_F(EvaluatorTests, Multiplication)
{
    std::vector<Token> rpn = {
        number(3),
        number(4),
        operation(TokenType::MULTIPLY)
    };

    EXPECT_DOUBLE_EQ(evaluator.evaluate(rpn), 12.0);
}

TEST_F(EvaluatorTests, Division)
{
    std::vector<Token> rpn = {
        number(10),
        number(2),
        operation(TokenType::DIVIDE)
    };

    EXPECT_DOUBLE_EQ(evaluator.evaluate(rpn), 5.0);
}

TEST_F(EvaluatorTests, UnaryMinus)
{
    std::vector<Token> rpn = {
        number(5),
        operation(TokenType::UNARYMINUS)
    };

    EXPECT_DOUBLE_EQ(evaluator.evaluate(rpn), -5.0);
}

TEST_F(EvaluatorTests, DivisionByZero)
{
    std::vector<Token> rpn = {
        number(5),
        number(0),
        operation(TokenType::DIVIDE)
    };

    EXPECT_THROW(
        evaluator.evaluate(rpn),
        std::runtime_error
    );
}

TEST_F(EvaluatorTests, TooManyOperands)
{
    std::vector<Token> rpn = {
        number(2),
        number(3)
    };

    EXPECT_THROW(
        evaluator.evaluate(rpn),
        std::runtime_error
    );
}