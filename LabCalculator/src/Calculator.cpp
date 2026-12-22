// Copyright 2026 Unjiin
#include "Calculator.h"

#include <cmath>
#include <exception>
#include <iomanip>
#include <istream>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>

#include "Expression.h"

namespace {
void showExpression(const std::optional<Expression>& expression,
                    std::ostream& output) {
  output << "\nТекущее выражение: ";
  if (!expression) {
    output << "не задано\n";
    return;
  }
  output << expression->text() << "\nПеременные и значения: ";
  if (expression->variables().empty()) output << "нет";

  bool first = true;
  for (const auto& [name, value] : expression->variables()) {
    if (!first) output << ", ";
    output << name << " = ";
    if (value) {
      output << *value;
    } else {
      output << '?';
    }
    first = false;
  }
  output << '\n';
}

void readVariables(Expression& expression, std::istream& input,
                   std::ostream& output) {
  if (expression.variables().empty()) {
    output << "В выражении нет переменных.\n";
    return;
  }
  for (const auto& entry : expression.variables()) {
    const char name = entry.first;
    while (true) {
      output << name << " = ";
      std::string line;
      if (!std::getline(input, line)) return;
      std::istringstream number(line);
      double value;
      char extra;
      if ((number >> value) && !(number >> extra) && std::isfinite(value)) {
        expression.setVariable(name, value);
        break;
      }
      output << "Введите одно число. Пример: -2.5\n";
    }
  }
}

void showPostfix(const Expression& expression, std::ostream& output) {
  output << "ОПЗ:";
  for (const Lexem& token : expression.postfix()) {
    output << ' ' << (token.type == UnOperator ? "neg" : token.name);
  }
  output << '\n';
}
}  // namespace

void runCalculator(std::istream& input, std::ostream& output) {
  std::optional<Expression> expression;
  output << std::setprecision(12);
  output << "Калькулятор. Углы в радианах. Пример: x*sin(y)+abs(-2)\n";
  while (input) {
    showExpression(expression, output);
    output << "1. Создать новое выражение\n"
           << "2. Задать переменные\n"
           << "3. Вычислить значение выражения\n"
           << "4. Показать обратную польскую запись\n"
           << "0. Выйти\nВаш выбор: ";
    std::string choice;
    if (!std::getline(input, choice) || choice == "0") return;
    try {
      if (choice == "1") {
        output << "Введите выражение: ";
        std::string text;
        if (!std::getline(input, text)) return;
        // Старое выражение сохраняется, если разбор нового завершится ошибкой.
        expression = Expression(text);
      } else if (choice != "2" && choice != "3" && choice != "4") {
        output << "Выберите пункт от 0 до 4.\n";
      } else if (!expression) {
        output << "Сначала создайте выражение.\n";
      } else if (choice == "2") {
        readVariables(*expression, input, output);
      } else if (choice == "3") {
        const double result = expression->evaluate();
        output << "Результат: " << result << '\n';
      } else {
        showPostfix(*expression, output);
      }
    } catch (const std::exception& error) {
      output << '\n' << error.what() << '\n';
    }
  }
}
