// Copyright 2026 Unjiin
#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>

enum TypeLexem {
  Constant,
  Variable,
  OpenBrecket,
  ClosedBrecket,
  Function,
  Operator,
  UnOperator
};

struct Lexem {
  std::string name;
  TypeLexem type;
  std::size_t position;  // Номер символа в исходной строке, начиная с 1.
  double value = 0;
  double (*function)(double) = nullptr;

  int priority() const;
};

class ExpressionError : public std::runtime_error {
 public:
  ExpressionError(const std::string& stage, const std::string& text,
                  std::size_t position, const std::string& message);

  const std::size_t position;
};
