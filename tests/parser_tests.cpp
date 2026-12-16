#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "../src/parser/parser.h"
#include "../src/lexer/lexer.h"
#include "../src/evaluator/evaluator.h"

class ParserTests : public ::testing::Test
{
protected:
    Parser parser;
    Lexer lexer;

    Token number(double value)
    {
        return {
            TokenType::NUMBER,
            std::to_string(value),
            0,
            value
        };
    }

    Token identifier(const std::string& name)
    {
        return { TokenType::IDENTIFIER, name, 0, std::nullopt };
    }

    Token operation(TokenType type)
    {
        return { type, "", 0, std::nullopt };
    }

    std::vector<Token> parse(std::vector<Token> tokens)
    {
        tokens.push_back(operation(TokenType::END));
        return parser.parse(tokens);
    }

    ParsedStatement parseStatement(const std::string& source)
    {
        return parser.parseStatement(lexer.tokenize(source));
    }
};

TEST_F(ParserTests, SimpleAddition)
{
    const auto rpn = parse({ number(2), operation(TokenType::PLUS), number(3) });

    ASSERT_EQ(rpn.size(), 3);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
}

TEST_F(ParserTests, SimpleSubtraction)
{
    const auto rpn = parse({ number(10), operation(TokenType::MINUS), number(3) });

    ASSERT_EQ(rpn.size(), 3);
    EXPECT_EQ(rpn[2].type, TokenType::MINUS);
}

TEST_F(ParserTests, OperatorPrecedence)
{
    // 2 + 3 * 4 -> 2 3 4 * +
    const auto rpn = parse({
        number(2), operation(TokenType::PLUS),
        number(3), operation(TokenType::MULTIPLY), number(4)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[3].type, TokenType::MULTIPLY);
    EXPECT_EQ(rpn[4].type, TokenType::PLUS);
}

TEST_F(ParserTests, OperatorAssociativity)
{
    // 10 - 3 - 2 -> 10 3 - 2 -
    const auto rpn = parse({
        number(10), operation(TokenType::MINUS),
        number(3), operation(TokenType::MINUS), number(2)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[2].type, TokenType::MINUS);
    EXPECT_EQ(rpn[4].type, TokenType::MINUS);
}

TEST_F(ParserTests, PowerIsRightAssociative)
{
    // 2 ^ 3 ^ 2 -> 2 3 2 ^ ^
    const auto rpn = parse({
        number(2), operation(TokenType::POWER),
        number(3), operation(TokenType::POWER), number(2)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[3].type, TokenType::POWER);
    EXPECT_EQ(rpn[4].type, TokenType::POWER);
}

TEST_F(ParserTests, PowerHasHigherPrecedenceThanUnaryMinus)
{
    // -2 ^ 2 -> 2 2 ^ unary-
    const auto rpn = parse({
        operation(TokenType::MINUS), number(2),
        operation(TokenType::POWER), number(2)
        });

    ASSERT_EQ(rpn.size(), 4);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::POWER);
    EXPECT_EQ(rpn[3].type, TokenType::UNARYMINUS);
}

TEST_F(ParserTests, UnaryMinusCanBeUsedAsPowerExponent)
{
    // 2 ^ -2 -> 2 2 unary- ^
    const auto rpn = parse({
        number(2), operation(TokenType::POWER),
        operation(TokenType::MINUS), number(2)
        });

    ASSERT_EQ(rpn.size(), 4);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::UNARYMINUS);
    EXPECT_EQ(rpn[3].type, TokenType::POWER);
}

TEST_F(ParserTests, Parentheses)
{
    // (2 + 3) * 4 -> 2 3 + 4 *
    const auto rpn = parse({
        operation(TokenType::LEFTPAREN), number(2),
        operation(TokenType::PLUS), number(3),
        operation(TokenType::RIGHTPAREN),
        operation(TokenType::MULTIPLY), number(4)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, NestedParentheses)
{
    // 2 * (3 + (4 - 1)) -> 2 3 4 1 - + *
    const auto rpn = parse({
        number(2), operation(TokenType::MULTIPLY),
        operation(TokenType::LEFTPAREN), number(3),
        operation(TokenType::PLUS), operation(TokenType::LEFTPAREN),
        number(4), operation(TokenType::MINUS), number(1),
        operation(TokenType::RIGHTPAREN), operation(TokenType::RIGHTPAREN)
        });

    ASSERT_EQ(rpn.size(), 7);
    EXPECT_EQ(rpn[4].type, TokenType::MINUS);
    EXPECT_EQ(rpn[5].type, TokenType::PLUS);
    EXPECT_EQ(rpn[6].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, UnaryMinus)
{
    const auto rpn = parse({ operation(TokenType::MINUS), number(5) });

    ASSERT_EQ(rpn.size(), 2);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::UNARYMINUS);
}

TEST_F(ParserTests, UnaryMinusAfterOperator)
{
    // 2 * -3 -> 2 3 unary- *
    const auto rpn = parse({
        number(2), operation(TokenType::MULTIPLY),
        operation(TokenType::MINUS), number(3)
        });

    ASSERT_EQ(rpn.size(), 4);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::UNARYMINUS);
    EXPECT_EQ(rpn[3].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, MultipleUnaryMinus)
{
    const auto rpn = parse({
        operation(TokenType::MINUS), operation(TokenType::MINUS), number(5)
        });

    ASSERT_EQ(rpn.size(), 3);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::UNARYMINUS);
    EXPECT_EQ(rpn[2].type, TokenType::UNARYMINUS);
}

TEST_F(ParserTests, UnaryPlus)
{
    const auto rpn = parse({ operation(TokenType::PLUS), number(5) });

    ASSERT_EQ(rpn.size(), 1);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    ASSERT_TRUE(rpn[0].numberValue.has_value());
    EXPECT_DOUBLE_EQ(*rpn[0].numberValue, 5.0);
}

TEST_F(ParserTests, UnaryPlusBeforeSubtraction)
{
    const auto rpn = parse({
        operation(TokenType::PLUS), number(2),
        operation(TokenType::MINUS), number(2)
        });

    ASSERT_EQ(rpn.size(), 3);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::MINUS);
}

TEST_F(ParserTests, UnaryPlusAfterMultiplication)
{
    const auto rpn = parse({
        number(2), operation(TokenType::MULTIPLY),
        operation(TokenType::PLUS), number(3)
        });

    ASSERT_EQ(rpn.size(), 3);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, ParseSingleIdentifier)
{
    const auto rpn = parse({ identifier("x") });

    ASSERT_EQ(rpn.size(), 1);
    EXPECT_EQ(rpn[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(rpn[0].lexeme, "x");
}

TEST_F(ParserTests, ParseExpressionWithVariables)
{
    // x + y * 2 -> x y 2 * +
    const auto rpn = parse({
        identifier("x"), operation(TokenType::PLUS),
        identifier("y"), operation(TokenType::MULTIPLY), number(2)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(rpn[0].lexeme, "x");
    EXPECT_EQ(rpn[1].type, TokenType::IDENTIFIER);
    EXPECT_EQ(rpn[1].lexeme, "y");
    EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[3].type, TokenType::MULTIPLY);
    EXPECT_EQ(rpn[4].type, TokenType::PLUS);
}

TEST_F(ParserTests, ParseVariableInsideParentheses)
{
    // (x + 2) * y -> x 2 + y *
    const auto rpn = parse({
        operation(TokenType::LEFTPAREN), identifier("x"),
        operation(TokenType::PLUS), number(2),
        operation(TokenType::RIGHTPAREN),
        operation(TokenType::MULTIPLY), identifier("y")
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[3].type, TokenType::IDENTIFIER);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, ImplicitMultiplicationBeforeParentheses)
{
    // 2(3+4) -> 2 3 4 + *
    const auto rpn = parse({
        number(2), operation(TokenType::LEFTPAREN), number(3),
        operation(TokenType::PLUS), number(4), operation(TokenType::RIGHTPAREN)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[2].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[3].type, TokenType::PLUS);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, ImplicitMultiplicationAfterParentheses)
{
    // (2+3)4 -> 2 3 + 4 *
    const auto rpn = parse({
        operation(TokenType::LEFTPAREN), number(2),
        operation(TokenType::PLUS), number(3),
        operation(TokenType::RIGHTPAREN), number(4)
        });

    ASSERT_EQ(rpn.size(), 5);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[3].type, TokenType::NUMBER);
    EXPECT_EQ(rpn[4].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, ImplicitMultiplicationBetweenParentheses)
{
    // (2+3)(4+5) -> 2 3 + 4 5 + *
    const auto rpn = parse({
        operation(TokenType::LEFTPAREN), number(2),
        operation(TokenType::PLUS), number(3), operation(TokenType::RIGHTPAREN),
        operation(TokenType::LEFTPAREN), number(4),
        operation(TokenType::PLUS), number(5), operation(TokenType::RIGHTPAREN)
        });

    ASSERT_EQ(rpn.size(), 7);
    EXPECT_EQ(rpn[2].type, TokenType::PLUS);
    EXPECT_EQ(rpn[5].type, TokenType::PLUS);
    EXPECT_EQ(rpn[6].type, TokenType::MULTIPLY);
}

TEST_F(ParserTests, EmptyExpression)
{
    EXPECT_THROW(parser.parse({ operation(TokenType::END) }), std::runtime_error);
}

TEST_F(ParserTests, MissingOperand)
{
    EXPECT_THROW(parse({ number(2), operation(TokenType::PLUS) }), std::runtime_error);
}

TEST_F(ParserTests, MissingOperator)
{
    EXPECT_THROW(parse({ number(2), number(3) }), std::runtime_error);
}

TEST_F(ParserTests, MissingOperatorBetweenIdentifiers)
{
    EXPECT_THROW(parse({ identifier("x"), identifier("y") }), std::runtime_error);
}

TEST_F(ParserTests, UnclosedParenthesis)
{
    EXPECT_THROW(parse({
        operation(TokenType::LEFTPAREN), number(2),
        operation(TokenType::PLUS), number(3)
        }), std::runtime_error);
}

TEST_F(ParserTests, UnmatchedClosingParenthesis)
{
    EXPECT_THROW(parse({
        number(2), operation(TokenType::PLUS), number(3),
        operation(TokenType::RIGHTPAREN)
        }), std::runtime_error);
}

TEST_F(ParserTests, MissingEndToken)
{
    EXPECT_THROW(parser.parse({
        number(2), operation(TokenType::PLUS), number(3)
        }), std::runtime_error);
}

TEST_F(ParserTests, TooManyConsecutiveSigns)
{
    EXPECT_THROW(parse({
        number(2), operation(TokenType::PLUS),
        operation(TokenType::MINUS), operation(TokenType::PLUS), number(3)
        }), std::runtime_error);
}

TEST_F(ParserTests, ParseAssignmentStatement)
{
    const ParsedStatement statement = parseStatement("x = 2 + 3");

    EXPECT_EQ(statement.type, StatementType::ASSIGNMENT);
    EXPECT_EQ(statement.variableName, "x");
    ASSERT_EQ(statement.rpn.size(), 3);
    EXPECT_EQ(statement.rpn[0].type, TokenType::NUMBER);
    EXPECT_EQ(statement.rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(statement.rpn[2].type, TokenType::PLUS);
}

TEST_F(ParserTests, ParseAssignmentWithVariables)
{
    const ParsedStatement statement = parseStatement("total = x + y * 2");

    EXPECT_EQ(statement.type, StatementType::ASSIGNMENT);
    EXPECT_EQ(statement.variableName, "total");
    ASSERT_EQ(statement.rpn.size(), 5);
    EXPECT_EQ(statement.rpn[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(statement.rpn[1].type, TokenType::IDENTIFIER);
    EXPECT_EQ(statement.rpn[3].type, TokenType::MULTIPLY);
    EXPECT_EQ(statement.rpn[4].type, TokenType::PLUS);
}

TEST_F(ParserTests, ParseExpressionStatementWithoutAssignment)
{
    const ParsedStatement statement = parseStatement("x + 2");

    EXPECT_EQ(statement.type, StatementType::EXPRESSION);
    EXPECT_TRUE(statement.variableName.empty());
    ASSERT_EQ(statement.rpn.size(), 3);
    EXPECT_EQ(statement.rpn[0].type, TokenType::IDENTIFIER);
    EXPECT_EQ(statement.rpn[1].type, TokenType::NUMBER);
    EXPECT_EQ(statement.rpn[2].type, TokenType::PLUS);
}

TEST_F(ParserTests, AssignmentWithoutExpression)
{
    EXPECT_THROW(parseStatement("x ="), std::runtime_error);
}

TEST_F(ParserTests, ChainedAssignmentIsRejected)
{
    EXPECT_THROW(parseStatement("x = y = 2"), std::runtime_error);
}

TEST_F(ParserTests, AssignmentToNonIdentifierIsRejected)
{
    EXPECT_THROW(parseStatement("2 = x"), std::runtime_error);
}

// Сквозные тесты: лексер -> парсер -> вычислитель -> таблица переменных.
class TranslatorPipelineTests : public ::testing::Test
{
protected:
    Lexer lexer;
    Parser parser;
    Evaluator evaluator;
    VariableTable variables;

    double execute(const std::string& source)
    {
        const std::vector<Token> tokens = lexer.tokenize(source);
        const ParsedStatement statement = parser.parseStatement(tokens);
        const double result = evaluator.evaluate(statement.rpn, variables);

        // Как и в main.cpp, сохраняем значение только после успешного вычисления.
        if (statement.type == StatementType::ASSIGNMENT)
            variables[statement.variableName] = result;

        return result;
    }
};

TEST_F(TranslatorPipelineTests, VariablesCanBeAssignedAndUsedInExpressions)
{
    EXPECT_DOUBLE_EQ(execute("x = 5"), 5.0);
    EXPECT_DOUBLE_EQ(execute("y = 3"), 3.0);
    EXPECT_DOUBLE_EQ(execute("x + y * 2"), 11.0);
}

TEST_F(TranslatorPipelineTests, AssignmentCanUsePreviouslyDefinedVariables)
{
    execute("x = 5");
    execute("y = 3");

    EXPECT_DOUBLE_EQ(execute("z = x + y"), 8.0);
    EXPECT_DOUBLE_EQ(execute("z * 2"), 16.0);
}

TEST_F(TranslatorPipelineTests, VariableCanBeUpdated)
{
    execute("x = 5");
    EXPECT_DOUBLE_EQ(execute("x = x + 7"), 12.0);
    EXPECT_DOUBLE_EQ(execute("x * 2"), 24.0);
}

TEST_F(TranslatorPipelineTests, UndefinedVariableProducesAnError)
{
    EXPECT_THROW(execute("unknown + 1"), std::runtime_error);
}

TEST_F(TranslatorPipelineTests, FailedAssignmentDoesNotCreateVariable)
{
    EXPECT_THROW(execute("x = unknown + 1"), std::runtime_error);
    EXPECT_EQ(variables.count("x"), 0u);
}
