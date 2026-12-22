// Copyright 2026 Unjiin
#include "Expression.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <string>

TEST(ExpressionTest, KeepsInfixAndPostfixLists) {
  Expression expression("-x^2+sin(y*3)");
  std::string infix;
  for (const Lexem& token : expression.tokens()) {
    infix += token.name;
  }
  EXPECT_EQ(infix, "-x^2+sin(y*3)");

  std::string postfix;
  for (const Lexem& token : expression.postfix()) {
    postfix += token.type == UnOperator ? "neg" : token.name;
    postfix += ' ';
  }
  EXPECT_EQ(postfix, "x 2 ^ neg y 3 * sin + ");
}

TEST(ExpressionTest, RespectsPriorityAndOperandOrder) {
  EXPECT_DOUBLE_EQ(Expression("2+3*4-6/2").evaluate(), 11);
  EXPECT_DOUBLE_EQ(Expression("12/3/2").evaluate(), 2);
  EXPECT_DOUBLE_EQ(Expression("5-2-1").evaluate(), 2);
  EXPECT_DOUBLE_EQ(Expression("2^3^2").evaluate(), 512);
  EXPECT_DOUBLE_EQ(Expression("-2^2").evaluate(), -4);
  EXPECT_DOUBLE_EQ(Expression("(-2)^2").evaluate(), 4);
  EXPECT_DOUBLE_EQ(Expression("2^(-3)").evaluate(), 0.125);
  EXPECT_DOUBLE_EQ(Expression("-(2+3)*(-4)").evaluate(), 20);
  EXPECT_DOUBLE_EQ(Expression("-(-(-1))").evaluate(), -1);
  EXPECT_NEAR(Expression("9^.5").evaluate(), 3, 1e-12);
}

TEST(ExpressionTest, AppliesFunctionsAfterTheirArgument) {
  EXPECT_NEAR(Expression("sin(0)+cos(0)+tg(0)").evaluate(), 1, 1e-12);
  EXPECT_NEAR(Expression("tg(.5)*ctg(.5)").evaluate(), 1, 1e-12);
  EXPECT_NEAR(Expression("-abs(-cos(0))^2").evaluate(), -1, 1e-12);
  EXPECT_DOUBLE_EQ(Expression("abs ( (2-5)*2 )").evaluate(), 6);
}

TEST(ExpressionTest, ReusesParsedFormulaWithNewVariableValues) {
  Expression formula("a*sin(y + 7) + y*(-abs(b - 17) + 23)");
  ASSERT_EQ(formula.variables().size(), 3u);
  EXPECT_EQ(formula.variables()[0].first, 'a');
  EXPECT_FALSE(formula.variables()[0].second.has_value());
  formula.setVariable('a', 2);
  formula.setVariable('y', -7);
  formula.setVariable('b', 20);
  EXPECT_DOUBLE_EQ(formula.evaluate(), -140);
  formula.setVariable('b', 17);
  EXPECT_DOUBLE_EQ(formula.evaluate(), -161);
}

TEST(ExpressionTest, DistinguishesZeroUnsetAndDifferentLetters) {
  Expression formula("x+X+x");
  EXPECT_EQ(formula.variables().size(), 2u);
  formula.setVariable('x', 0);
  EXPECT_THROW(formula.evaluate(), ExpressionError);
  formula.setVariable('X', 5);
  EXPECT_DOUBLE_EQ(formula.evaluate(), 5);
  EXPECT_THROW(formula.setVariable('b', 1), std::invalid_argument);
  const double infinity = std::numeric_limits<double>::infinity();
  EXPECT_THROW(formula.setVariable('x', infinity), std::invalid_argument);
}

TEST(ExpressionTest, RejectsConsecutiveOperatorsEvenWithSpaces) {
  const std::string operators = "+-*/^";
  for (char first : operators) {
    for (char second : operators) {
      const auto input = std::string("1") + first + " " + second + "2";
      SCOPED_TRACE(input);
      EXPECT_THROW(Expression{input}, ExpressionError);
    }
  }
}

TEST(ExpressionTest, RejectsInvalidSyntax) {
  for (const char* text : {"", "  ", "()", "( )", "(", ")", "1+", "1-",
                           "+1", "*1", "-+2", "--2", "(-)", "sin()", "sin",
                           "sin x", "sin cos(0)", "(1+2", "1+2)", "2(3)",
                           "(3)2", "(1)(2)", "x(y)", "x y", "1 2", "2x",
                           "2sin(3)", "cos(1)x", "sin(2)cos(1)", "sin(-)"}) {
    SCOPED_TRACE(text);
    EXPECT_THROW(Expression{text}, ExpressionError);
  }
}

TEST(ExpressionTest, LocatesSyntaxAndEvaluationErrors) {
  struct Example {
    std::string input;
    std::size_t position;
    std::string stage;
  };
  const Example examples[] = {
      {"x + y * (x^2 - 16*)x", 19, "buildPostfix"},
      {"1 + -2", 5, "buildPostfix"},
      {"1+(2", 3, "buildPostfix"},
      {"1+2)", 4, "buildPostfix"},
      {"  2 / (4-4)", 5, "evaluate"},
      {"1 + ctg(0)", 5, "evaluate"},
      {"(-2)^0.5", 5, "evaluate"},
      {"(0)^0", 4, "evaluate"},
      {"1 + x", 5, "evaluate"},
      {"10^400", 3, "evaluate"}};
  for (const auto& example : examples) {
    SCOPED_TRACE(example.input);
    try {
      Expression(example.input).evaluate();
      FAIL() << "Expected an exception";
    } catch (const ExpressionError& error) {
      EXPECT_EQ(error.position, example.position);
      EXPECT_NE(std::string(error.what()).find(example.stage),
                std::string::npos);
    }
  }
}

TEST(ExpressionTest, EvaluatesLongInputIteratively) {
  std::string input = "1";
  for (int i = 0; i < 2000; ++i) input += "+1";
  EXPECT_DOUBLE_EQ(Expression(input).evaluate(), 2001);
}
