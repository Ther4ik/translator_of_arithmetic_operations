#include <gtest/gtest.h>

#include "../src/lexer/lexer.h"

class LexerTests : public ::testing::Test
{
protected:
    Lexer lexer;
};

TEST_F(LexerTests, TokenizeInteger)
{
    auto tokens = lexer.tokenize("123");

    ASSERT_EQ(tokens.size(), 2);

    EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
    EXPECT_EQ(tokens[0].lexeme, "123");
    EXPECT_DOUBLE_EQ(*tokens[0].numberValue, 123.0);

    EXPECT_EQ(tokens[1].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeDecimal)
{
    auto tokens = lexer.tokenize("3.14");

    ASSERT_EQ(tokens.size(), 2);

    EXPECT_EQ(tokens[0].type, TokenType::NUMBER);
    EXPECT_DOUBLE_EQ(*tokens[0].numberValue, 3.14);
}

TEST_F(LexerTests, TokenizeOperators)
{
    auto tokens = lexer.tokenize("+ - * /");

    ASSERT_EQ(tokens.size(), 5);

    EXPECT_EQ(tokens[0].type, TokenType::PLUS);
    EXPECT_EQ(tokens[1].type, TokenType::MINUS);
    EXPECT_EQ(tokens[2].type, TokenType::MULTIPLY);
    EXPECT_EQ(tokens[3].type, TokenType::DIVIDE);
    EXPECT_EQ(tokens[4].type, TokenType::END);
}

TEST_F(LexerTests, TokenizeParentheses)
{
    auto tokens = lexer.tokenize("(2+3)");

    ASSERT_EQ(tokens.size(), 6);

    EXPECT_EQ(tokens[0].type, TokenType::LEFTPAREN);
    EXPECT_EQ(tokens[4].type, TokenType::RIGHTPAREN);
}

TEST_F(LexerTests, IgnoreWhitespaces)
{
    auto tokens = lexer.tokenize("2   +   3");

    ASSERT_EQ(tokens.size(), 4);

    EXPECT_EQ(tokens[0].lexeme, "2");
    EXPECT_EQ(tokens[1].type, TokenType::PLUS);
    EXPECT_EQ(tokens[2].lexeme, "3");
}

TEST_F(LexerTests, UnknownCharacter)
{
    EXPECT_THROW(
        lexer.tokenize("2 & 3"),
        std::runtime_error
    );
}

TEST_F(LexerTests, InvalidDecimal)
{
    EXPECT_THROW(
        lexer.tokenize("3."),
        std::runtime_error
    );
}