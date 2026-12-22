// Copyright 2026 Unjiin
#include "Parser.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <string>

TEST(ParserTest, RecognizesAllSevenTypesAndKeepsPositions) {
  const auto tokens = Parser::parse("  -sin(x + 2.5)");
  const TypeLexem types[] = {UnOperator, Function, OpenBrecket, Variable,
                             Operator, Constant, ClosedBrecket};
  const std::size_t positions[] = {3, 4, 7, 8, 10, 12, 15};
  ASSERT_EQ(tokens.size(), 7u);
  std::size_t i = 0;
  for (const Lexem& token : tokens) {
    EXPECT_EQ(token.type, types[i]);
    EXPECT_EQ(token.position, positions[i]);
    if (token.type == Constant) {
      EXPECT_DOUBLE_EQ(token.value, 2.5);
    }
    if (token.type == Function) {
      EXPECT_NE(token.function, nullptr);
    }
    ++i;
  }
}

TEST(ParserTest, ReadsFractionsAndLastTokenWithoutSeparator) {
  const auto tokens = Parser::parse("\t.5+12. - 003.25");
  ASSERT_EQ(tokens.size(), 5u);
  EXPECT_DOUBLE_EQ(tokens.front().value, 0.5);
  EXPECT_DOUBLE_EQ((tokens.begin() + 2)->value, 12);
  EXPECT_DOUBLE_EQ(tokens.back().value, 3.25);
}

TEST(ParserTest, DistinguishesSubtractionFromUnaryMinus) {
  const auto tokens = Parser::parse("-x-(-y)");
  ASSERT_EQ(tokens.size(), 7u);
  EXPECT_EQ(tokens.front().type, UnOperator);
  EXPECT_EQ((tokens.begin() + 2)->type, Operator);
  EXPECT_EQ((tokens.begin() + 4)->type, UnOperator);
}

TEST(ParserTest, ReportsFirstInvalidSymbolInOriginalText) {
  struct Example {
    std::string input;
    std::size_t position;
  };
  const Example examples[] = {
      {"3.14.3", 5}, {"2..4", 3}, {".", 1},       {"Sin(x)", 1},
      {"x4", 2},     {"x_1", 2},  {"  z & y", 5}, {"|x|", 1},
      {"foo(y)", 1}, {"aa", 1},   {"1%2", 2},     {"$2", 1},
      {"1,2", 2},    {"[2]", 1},  {"sin2", 4},    {"2 + .x", 5}};
  for (const auto& example : examples) {
    SCOPED_TRACE(example.input);
    try {
      Parser::parse(example.input);
      FAIL() << "Expected an exception";
    } catch (const ExpressionError& error) {
      EXPECT_EQ(error.position, example.position);
      const std::string message = error.what();
      EXPECT_NE(message.find("Parser::parse()"), std::string::npos);
      EXPECT_NE(message.find(example.input), std::string::npos);
      EXPECT_NE(message.find('^'), std::string::npos);
    }
  }
}

TEST(ParserTest, RejectsOutOfRangeNumbers) {
  EXPECT_THROW(Parser::parse(std::string(400, '9')), ExpressionError);
}

TEST(ParserTest, LeavesSyntaxChecksToNextStage) {
  const auto tokens = Parser::parse("a+-b");
  EXPECT_EQ(tokens.size(), 4u);
}
