// Copyright 2026 Unjiin
#include "Parser.h"

#include <charconv>
#include <cstddef>
#include <string>
#include <system_error>

#include "Series.h"

namespace {
enum class State { Start, Integer, LeadingPoint, Fraction, Name };

bool isLetter(char c) {
  return ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
}

bool isDigit(char c) { return '0' <= c && c <= '9'; }

Lexem readName(const std::string& text, std::size_t start, std::size_t end) {
  const std::string name = text.substr(start, end - start);
  if (name.size() == 1) return {name, Variable, start + 1};

  Lexem token{name, Function, start + 1};
  if (name == "sin") {
    token.function = series::sine;
  } else if (name == "cos") {
    token.function = series::cosine;
  } else if (name == "tg") {
    token.function = series::tangent;
  } else if (name == "ctg") {
    token.function = series::cotangent;
  } else if (name == "abs") {
    token.function = series::absolute;
  } else {
    throw ExpressionError("Parser::parse()", text, start + 1,
                          "Неизвестное имя '" + name +
                          "'. Переменная задаётся одной буквой.");
  }
  return token;
}

Lexem readNumber(const std::string& text, std::size_t start, std::size_t end) {
  Lexem token{text.substr(start, end - start), Constant, start + 1};
  const char* first = text.data() + start;
  const char* last = text.data() + end;
  const auto result = std::from_chars(first, last, token.value);
  if (result.ec != std::errc() || result.ptr != last) {
    throw ExpressionError("Parser::parse()", text, start + 1,
                          "Число вне диапазона double.");
  }
  return token;
}

Lexem readSymbol(const std::string& text, std::size_t index,
                 const List<Lexem>& tokens) {
  const char c = text[index];
  if (c == '(') return {"(", OpenBrecket, index + 1};
  if (c == ')') return {")", ClosedBrecket, index + 1};
  if (c == '-' && (tokens.empty() || tokens.back().type == OpenBrecket)) {
    return {"-", UnOperator, index + 1};
  }
  if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
    return {std::string(1, c), Operator, index + 1};
  }
  throw ExpressionError("Parser::parse()", text, index + 1,
                        c == '|' ? "Для модуля используйте abs(...)."
                                 : "Недопустимый символ в выражении.");
}
}  // namespace

List<Lexem> Parser::parse(const std::string& text) {
  List<Lexem> tokens;
  State state = State::Start;
  std::size_t start = 0;
  std::size_t i = 0;

  // Пробел за концом строки завершает последнюю лексему.
  while (i <= text.size()) {
    const char c = i == text.size() ? ' ' : text[i];
    switch (state) {
      case State::Start:
        start = i;
        if (isDigit(c)) {
          state = State::Integer;
        } else if (c == '.') {
          state = State::LeadingPoint;
        } else if (isLetter(c)) {
          state = State::Name;
        } else if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
          tokens.push_back(readSymbol(text, i, tokens));
        }
        ++i;
        break;

      case State::LeadingPoint:
        if (!isDigit(c)) {
          throw ExpressionError("Parser::parse()", text, start + 1,
                                "После начальной точки нужна цифра.");
        }
        state = State::Fraction;
        ++i;
        break;

      case State::Integer:
      case State::Fraction:
        if (isDigit(c)) {
          ++i;
        } else if (c == '.') {
          if (state == State::Fraction) {
            throw ExpressionError("Parser::parse()", text, i + 1,
                                  "Вторая точка в числе.");
          }
          state = State::Fraction;
          ++i;
        } else {
          tokens.push_back(readNumber(text, start, i));
          state = State::Start;  // Разделитель ещё предстоит разобрать.
        }
        break;

      case State::Name:
        if (isLetter(c)) {
          ++i;
        } else if (isDigit(c) || c == '_') {
          throw ExpressionError("Parser::parse()", text, i + 1,
                                "В имени нельзя писать цифры и '_'.");
        } else {
          tokens.push_back(readName(text, start, i));
          state = State::Start;
        }
        break;
    }
  }
  return tokens;
}
