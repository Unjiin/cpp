// Copyright 2026 Unjiin
#include "Expression.h"

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>

#include "Parser.h"
#include "Series.h"
#include "StackOnList.h"

namespace {
// Оба стека хранят лексемы в нашем односвязном списке.
using Stack = StackOnList<Lexem>;

bool shouldPop(const Lexem& top, const Lexem& current) {
  if (top.type != Operator && top.type != UnOperator) return false;
  if (top.priority() != current.priority()) {
    return top.priority() > current.priority();
  }
  return current.name != "^";  // 2^3^2 = 2^(3^2).
}

double calculateBinary(const std::string& op, double left, double right) {
  if (op == "+") return left + right;
  if (op == "-") return left - right;
  if (op == "*") return left * right;
  if (op == "/") {
    if (right == 0) throw std::domain_error("Деление на ноль.");
    return left / right;
  }
  if (op == "^") return series::power(left, right);
  throw std::logic_error("Неизвестная операция.");
}
}  // namespace

Expression::Expression(const std::string& text)
    : text_(text), tokens_(Parser::parse(text)) {
  buildPostfix();

  for (const Lexem& token : tokens_) {
    if (token.type != Variable) continue;
    const char name = token.name[0];
    bool found = false;
    for (const auto& entry : variables_) {
      if (entry.first == name) {
        found = true;
        break;
      }
    }
    if (!found) variables_.emplace_back(name, std::nullopt);
  }
}

void Expression::buildPostfix() {
  Stack operators;
  bool needOperand = true;
  const Lexem* previous = nullptr;
  const std::string stage = "Expression::buildPostfix()";

  for (const Lexem& token : tokens_) {
    if (previous && previous->type == Function && token.type != OpenBrecket) {
      throw ExpressionError(stage, text_, token.position,
                            "После имени функции нужна '('.");
    }

    if (token.type == Constant || token.type == Variable) {
      if (!needOperand) {
        throw ExpressionError(stage, text_, token.position,
                              "Между значениями нужен оператор.");
      }
      postfix_.push_back(token);
      needOperand = false;

    } else if (token.type == OpenBrecket || token.type == Function ||
               token.type == UnOperator) {
      if (!needOperand) {
        throw ExpressionError(stage, text_, token.position,
                              "Пропущен оператор. Для умножения нужен '*'.");
      }
      operators.push(token);

    } else if (token.type == ClosedBrecket) {
      if (needOperand) {
        if (previous && previous->type == Operator) {
          throw ExpressionError(stage, text_, token.position,
                                "После '" + previous->name +
                                "' ожидался операнд, получена ')'.");
        }
        throw ExpressionError(stage, text_, token.position,
                              "Перед ')' ожидалось значение.");
      }
      while (!operators.empty() && operators.top().type != OpenBrecket) {
        postfix_.push_back(operators.top());
        operators.pop();
      }
      if (operators.empty()) {
        throw ExpressionError(stage, text_, token.position,
                              "Лишняя закрывающая скобка.");
      }
      operators.pop();  // Удаляем '(' без записи в результат.
      if (!operators.empty() && operators.top().type == Function) {
        postfix_.push_back(operators.top());
        operators.pop();
      }

    } else if (token.type == Operator) {
      if (needOperand) {
        throw ExpressionError(stage, text_, token.position,
                              "Ожидалось значение. Минус после оператора "
                              "допустим только в скобках, например 2*(-3).");
      }
      while (!operators.empty() && shouldPop(operators.top(), token)) {
        postfix_.push_back(operators.top());
        operators.pop();
      }
      operators.push(token);
      needOperand = true;
    }
    previous = &token;
  }

  if (previous == nullptr) {
    throw ExpressionError(stage, text_, 1, "Пустое выражение.");
  }
  if (previous->type == Function) {
    throw ExpressionError(stage, text_, previous->position,
                          "У функции отсутствует аргумент в скобках.");
  }
  if (needOperand) {
    throw ExpressionError(stage, text_, previous->position,
                          "Выражение не закончено, требуется операнд.");
  }
  while (!operators.empty()) {
    if (operators.top().type == OpenBrecket) {
      throw ExpressionError(stage, text_, operators.top().position,
                            "Для открывающей скобки не найдена ')'.");
    }
    postfix_.push_back(operators.top());
    operators.pop();
  }
}

void Expression::setVariable(char name, double value) {
  if (!std::isfinite(value)) {
    throw std::invalid_argument("Значение должно быть конечным числом.");
  }
  for (auto& entry : variables_) {
    if (entry.first == name) {
      entry.second = value;
      return;
    }
  }
  throw std::invalid_argument("В выражении нет такой переменной.");
}

double Expression::variableValue(const Lexem& token) const {
  for (const auto& entry : variables_) {
    if (entry.first == token.name[0] && entry.second.has_value()) {
      return *entry.second;
    }
  }
  throw ExpressionError("Expression::evaluate()", text_, token.position,
                        "Не задано значение переменной " + token.name + ".");
}

double Expression::evaluate() const {
  Stack values;
  const std::string stage = "Expression::evaluate()";
  for (const Lexem& token : postfix_) {
    if (token.type == Constant || token.type == Variable) {
      Lexem operand = token;
      if (token.type == Variable) operand.value = variableValue(token);
      values.push(operand);
      continue;
    }

    const std::size_t count = token.type == Operator ? 2 : 1;
    if (values.size() < count) {
      throw ExpressionError(stage, text_, token.position,
                            "Недостаточно операндов.");
    }
    const double right = values.top().value;
    values.pop();
    double result;
    try {
      if (token.type == Function) {
        result = token.function(right);
      } else if (token.type == UnOperator) {
        result = -right;
      } else {
        const double left = values.top().value;
        values.pop();
        result = calculateBinary(token.name, left, right);
      }
    } catch (const std::exception& error) {
      throw ExpressionError(stage, text_, token.position, error.what());
    }
    if (!std::isfinite(result)) {
      throw ExpressionError(stage, text_, token.position,
                            "Результат вне диапазона double.");
    }
    values.push({"", Constant, token.position, result});
  }

  if (values.size() != 1) {
    throw ExpressionError(stage, text_, 1, "Некорректная польская запись.");
  }
  return values.top().value;
}
