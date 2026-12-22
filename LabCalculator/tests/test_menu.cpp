// Copyright 2026 Unjiin
#include "Calculator.h"

#include <gtest/gtest.h>

#include <sstream>
#include <string>

namespace {
std::string session(const std::string& commands) {
  std::istringstream input(commands);
  std::ostringstream output;
  runCalculator(input, output);
  return output.str();
}
}  // namespace

TEST(CalculatorMenuTest, ShowsUnknownValuesAndRecalculates) {
  const auto text = session("1\nx+x*y\n2\n2\n3\n3\n2\n1\n0\n3\n0\n");
  EXPECT_NE(text.find("x = ?, y = ?"), std::string::npos);
  EXPECT_NE(text.find("x = 2, y = 3"), std::string::npos);
  EXPECT_NE(text.find("Результат: 8"), std::string::npos);
  EXPECT_NE(text.find("Результат: 1"), std::string::npos);
}

TEST(CalculatorMenuTest, KeepsPreviousExpressionOnError) {
  const auto text = session("1\n-x^2\n2\n3\n1\n3.14.3\n4\n3\n0\n");
  EXPECT_NE(text.find("3.14.3\n    ^"), std::string::npos);
  EXPECT_NE(text.find("символ 5"), std::string::npos);
  EXPECT_NE(text.find("ОПЗ: x 2 ^ neg"), std::string::npos);
  EXPECT_NE(text.find("Результат: -9"), std::string::npos);
}

TEST(CalculatorMenuTest, RecoversAfterInvalidInputAndDivisionByZero) {
  const auto text = session("3\n1\n1/x\n3\n2\n5oops\n0\n3\n2\n.5\n3\n0\n");
  EXPECT_NE(text.find("Сначала создайте"), std::string::npos);
  EXPECT_NE(text.find("Не задано значение"), std::string::npos);
  EXPECT_NE(text.find("Введите одно число"), std::string::npos);
  EXPECT_NE(text.find("Деление на ноль"), std::string::npos);
  EXPECT_NE(text.find("Результат: 2"), std::string::npos);
}

TEST(CalculatorMenuTest, HandlesEndOfInputAndConstantExpression) {
  EXPECT_NE(session("1\n42\n2\n3\n").find("Результат: 42"), std::string::npos);
  EXPECT_NE(session("1\nx\n2\n").find("x = ?"), std::string::npos);
  EXPECT_NE(session("q\n0\n").find("Выберите пункт"), std::string::npos);
}
