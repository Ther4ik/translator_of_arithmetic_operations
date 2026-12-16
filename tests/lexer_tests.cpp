#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "../src/lexer/lexer.h"

class LexerTests : public ::testing::Test
{
protected:
    Lexer lexer;
};

TEST_F(LexerTests, TokenizeInteger)
{
    const auto tokens = lexer.tokenize("123");

    ASSERT_EQ(tokens.size(), 2);
    EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
    EXPECT_EQ(tokens[0].lexeme, "123");
    ASSERT_TRUE(tokens[0].numberValue.has_value());
    EXPECT_DOUBLE_EQ(*tokens[0].numberValue, 123.0);
    EXPECT_EQ(tokens[1].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeDecimal)
{
    const auto tokens = lexer.tokenize("3.14");

    ASSERT_EQ(tokens.size(), 2);
    EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
    EXPECT_EQ(tokens[0].lexeme, "3.14");
    ASSERT_TRUE(tokens[0].numberValue.has_value());
    EXPECT_DOUBLE_EQ(*tokens[0].numberValue, 3.14);
}

TEST_F(LexerTests, TokenizeOperators)
{
    const auto tokens = lexer.tokenize("+ - * / ^");

    ASSERT_EQ(tokens.size(), 6);
    EXPECT_EQ(tokens[0].type, TokenType::PLUS);
    EXPECT_EQ(tokens[1].type, TokenType::MINUS);
    EXPECT_EQ(tokens[2].type, TokenType::MULTIPLY);
    EXPECT_EQ(tokens[3].type, TokenType::DIVIDE);
    EXPECT_EQ(tokens[4].type, TokenType::POWER);
    EXPECT_EQ(tokens[5].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeParentheses)
{
    const auto tokens = lexer.tokenize("(2+3)");

    ASSERT_EQ(tokens.size(), 6);
    EXPECT_EQ(tokens[0].type, TokenType::LEFTPAREN);
    EXPECT_EQ(tokens[4].type, TokenType::RIGHTPAREN);
    EXPECT_EQ(tokens[5].type, TokenType::END);
}

TEST_F(LexerTests, IgnoreWhitespaces)
{
    const auto tokens = lexer.tokenize("2   +   3");

    ASSERT_EQ(tokens.size(), 4);
    EXPECT_EQ(tokens[0].lexeme, "2");
    EXPECT_EQ(tokens[1].type, TokenType::PLUS);
    EXPECT_EQ(tokens[2].lexeme, "3");
}

TEST_F(LexerTests, TokenizeIdentifier)
{
    const auto tokens = lexer.tokenize("total");

    ASSERT_EQ(tokens.size(), 2);
    EXPECT_EQ(tokens[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(tokens[0].lexeme, "total");
    EXPECT_FALSE(tokens[0].numberValue.has_value());
    EXPECT_EQ(tokens[1].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeIdentifiersWithUnderscoresAndDigits)
{
    const auto tokens = lexer.tokenize("_value2 + result_10");

    ASSERT_EQ(tokens.size(), 4);
    EXPECT_EQ(tokens[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(tokens[0].lexeme, "_value2");
    EXPECT_EQ(tokens[1].type, TokenType::PLUS);
    EXPECT_EQ(tokens[2].type, TokenType::IDENTIFIER);
    EXPECT_EQ(tokens[2].lexeme, "result_10");
    EXPECT_EQ(tokens[3].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeAssignment)
{
    const auto tokens = lexer.tokenize("x = 10");

    ASSERT_EQ(tokens.size(), 4);
    EXPECT_EQ(tokens[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(tokens[1].type, TokenType::ASSIGN);
    EXPECT_EQ(tokens[1].lexeme, "=");
    EXPECT_EQ(tokens[2].type, TokenType::NUMBER);
    EXPECT_EQ(tokens[3].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeExpressionWithVariables)
{
    const auto tokens = lexer.tokenize("sum = first + second * 2.5");

    ASSERT_EQ(tokens.size(), 8);
    EXPECT_EQ(tokens[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(tokens[0].lexeme, "sum");
    EXPECT_EQ(tokens[1].type, TokenType::ASSIGN);
    EXPECT_EQ(tokens[2].lexeme, "first");
    EXPECT_EQ(tokens[3].type, TokenType::PLUS);
    EXPECT_EQ(tokens[4].lexeme, "second");
    EXPECT_EQ(tokens[5].type, TokenType::MULTIPLY);
    EXPECT_EQ(tokens[6].type, TokenType::NUMBER);
    EXPECT_DOUBLE_EQ(*tokens[6].numberValue, 2.5);
    EXPECT_EQ(tokens[7].type, TokenType::END);
}

TEST_F(LexerTests, UnknownCharacter)
{
    EXPECT_THROW(lexer.tokenize("2 & 3"), std::runtime_error);
}

TEST_F(LexerTests, InvalidDecimalWithoutFractionalDigits)
{
    EXPECT_THROW(lexer.tokenize("3."), std::runtime_error);
}

TEST_F(LexerTests, InvalidDecimalWithTwoSeparators)
{
    EXPECT_THROW(lexer.tokenize("3.1.4"), std::runtime_error);
}
