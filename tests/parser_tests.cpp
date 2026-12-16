
#include <gtest/gtest.h>

#include "../src/parser/parser.h"

class ParserTests : public ::testing::Test
{
protected:
    Parser parser;

    Token number(double value)                                        // создание числового токена
    {
        return {
            TokenType::NUMBER,
            std::to_string(value),
            0,
            value
        };
    }

    Token operation(TokenType type)                                        // создание токена операции или скобки
    {
        return { type, "", 0, std::nullopt };
    }

    std::vector<Token> parse(std::vector<Token> tokens)                // добавление END и вызов Parser
    {
        tokens.push_back(operation(TokenType::END));
        return parser.parse(tokens);
    }
};

// 2 + 3
TEST_F(ParserTests, SimpleAddition)
{
    auto rpn = parse({
        number(2),
        operation(TokenType::PLUS),
        number(3)
        });

    ASSERT_EQ(rpn.size(), 3);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
}

// 10 - 3
TEST_F(ParserTests, SimpleSubtraction)
{
    auto rpn = parse({
        number(10),
        operation(TokenType::MINUS),
        number(3)
        });

    ASSERT_EQ(rpn.size(), 3);

    EXPECT_EQ(rpn[2].type, TokenType::MINUS);
}

//  2 + 3 * 4
TEST_F(ParserTests, OperatorPrecedence)
{
    auto rpn = parse({
        number(2),
        operation(TokenType::PLUS),
        number(3),
        operation(TokenType::MULTIPLY),
        number(4)
        });

    ASSERT_EQ(rpn.size(), 5);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[3].type, TokenType::MULTIPLY);
    EXPECT_EQ(rpn[4].type, TokenType::PLUS);
}

//  10 - 3 - 2
TEST_F(ParserTests, OperatorAssociativity)
{
    auto rpn = parse({number(10),operation(TokenType::MINUS),number(3),operation(TokenType::MINUS),number(2)});

    ASSERT_EQ(rpn.size(), 5);

    EXPECT_EQ(rpn[2].type, TokenType::MINUS);
    EXPECT_EQ(rpn[4].type, TokenType::MINUS);
}

//  (2 + 3) * 4
TEST_F(ParserTests, Parentheses)
{
    auto rpn = parse({
        operation(TokenType::LEFTPAREN),
        number(2),
        operation(TokenType::PLUS),
        number(3),
        operation(TokenType::RIGHTPAREN),
        operation(TokenType::MULTIPLY),
        number(4)
        });

    ASSERT_EQ(rpn.size(), 5);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

//  2 * (3 + (4 - 1))
TEST_F(ParserTests, NestedParentheses)
{
    auto rpn = parse({
        number(2),
        operation(TokenType::MULTIPLY),
        operation(TokenType::LEFTPAREN),
        number(3),
        operation(TokenType::PLUS),
        operation(TokenType::LEFTPAREN),
        number(4),
        operation(TokenType::MINUS),
        number(1),
        operation(TokenType::RIGHTPAREN),
        operation(TokenType::RIGHTPAREN)
        });

    ASSERT_EQ(rpn.size(), 7);

    EXPECT_EQ(rpn[4].type, TokenType::MINUS);
    EXPECT_EQ(rpn[5].type, TokenType::PLUS);
    EXPECT_EQ(rpn[6].type, TokenType::MULTIPLY);
}

// унарный минус: -5
TEST_F(ParserTests, UnaryMinus)
{
    auto rpn = parse({
        operation(TokenType::MINUS),
        number(5)
        });

    ASSERT_EQ(rpn.size(), 2);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::UNARYMINUS);
}

// унарный минус после оператора: 2 * -3
TEST_F(ParserTests, UnaryMinusAfterOperator)
{
    auto rpn = parse({
        number(2),
        operation(TokenType::MULTIPLY),
        operation(TokenType::MINUS),
        number(3)
        });

    ASSERT_EQ(rpn.size(), 4);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::UNARYMINUS);
    EXPECT_EQ(rpn[3].type, TokenType::MULTIPLY);
}

// несколько унарных минусов: --5
TEST_F(ParserTests, MultipleUnaryMinus)
{
    auto rpn = parse({
        operation(TokenType::MINUS),
        operation(TokenType::MINUS),
        number(5)
        });

    ASSERT_EQ(rpn.size(), 3);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::UNARYMINUS);
    EXPECT_EQ(rpn[2].type, TokenType::UNARYMINUS);
}

// пустое выражение
TEST_F(ParserTests, EmptyExpression)
{
    EXPECT_THROW(
        parser.parse({
            operation(TokenType::END)
            }),
        std::runtime_error
    );
}

// отсутствие операнда: 2 +
TEST_F(ParserTests, MissingOperand)
{
    EXPECT_THROW(
        parse({
            number(2),
            operation(TokenType::PLUS)
            }),
        std::runtime_error
    );
}

// отсутствие оператора: 2 3
TEST_F(ParserTests, MissingOperator)
{
    EXPECT_THROW(
        parse({
            number(2),
            number(3)
            }),
        std::runtime_error
    );
}

// незакрытая скобка: (2 + 3
TEST_F(ParserTests, UnclosedParenthesis)
{
    EXPECT_THROW(
        parse({
            operation(TokenType::LEFTPAREN),
            number(2),
            operation(TokenType::PLUS),
            number(3)
            }),
        std::runtime_error
    );
}

// лишняя закрывающая скобка: 2 + 3)
TEST_F(ParserTests, UnmatchedClosingParenthesis)
{
    EXPECT_THROW(
        parse({
            number(2),
            operation(TokenType::PLUS),
            number(3),
            operation(TokenType::RIGHTPAREN)
            }),
        std::runtime_error
    );
}

// отсутствие END
TEST_F(ParserTests, MissingEndToken)
{
    EXPECT_THROW(
        parser.parse({
            number(2),
            operation(TokenType::PLUS),
            number(3)
            }),
        std::runtime_error
    );
}


TEST_F(ParserTests, UnaryPlus)
{
    auto rpn = parse({
        operation(TokenType::PLUS),
        number(5)
        });

    ASSERT_EQ(rpn.size(), 1);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_DOUBLE_EQ(*rpn[0].numberValue, 5.0);
}

TEST_F(ParserTests, UnaryPlusBeforeSubtraction)
{
    auto rpn = parse({
        operation(TokenType::PLUS),
        number(2),
        operation(TokenType::MINUS),
        number(2)
        });

    ASSERT_EQ(rpn.size(), 3);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::MINUS);
}

TEST_F(ParserTests, UnaryPlusAfterMultiplication)
{
    auto rpn = parse({
        number(2),
        operation(TokenType::MULTIPLY),
        operation(TokenType::PLUS),
        number(3)
        });

    ASSERT_EQ(rpn.size(), 3);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::MULTIPLY);
}

// число перед скобками: 2(3+4)
TEST_F(ParserTests, ImplicitMultiplicationBeforeParentheses)
{
    auto rpn = parse({
        number(2),
        operation(TokenType::LEFTPAREN),
        number(3),
        operation(TokenType::PLUS),
        number(4),
        operation(TokenType::RIGHTPAREN)
        });

    ASSERT_EQ(rpn.size(), 5);

    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[3].type, TokenType::PLUS);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

// 2. Скобки перед числом: (2+3)4
TEST_F(ParserTests, ImplicitMultiplicationAfterParentheses)
{
    auto rpn = parse({
        operation(TokenType::LEFTPAREN),
        number(2),
        operation(TokenType::PLUS),
        number(3),
        operation(TokenType::RIGHTPAREN),
        number(4)
        });

    ASSERT_EQ(rpn.size(), 5);

    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

// умножение двух скобочных выражений
TEST_F(ParserTests, ImplicitMultiplicationBetweenParentheses)
{
    auto rpn = parse({
        operation(TokenType::LEFTPAREN),
        number(2),
        operation(TokenType::PLUS),
        number(3),
        operation(TokenType::RIGHTPAREN),

        operation(TokenType::LEFTPAREN),
        number(4),
        operation(TokenType::PLUS),
        number(5),
        operation(TokenType::RIGHTPAREN)
        });

    ASSERT_EQ(rpn.size(), 7);

    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[5].type, TokenType::PLUS);
    EXPECT_EQ(rpn[6].type, TokenType::MULTIPLY);
}


