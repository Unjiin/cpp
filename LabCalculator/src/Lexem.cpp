// Copyright 2026 Unjiin
#include "Lexem.h"

#include <string>

int Lexem::priority() const {
  if (name == "^") return 4;
  if (type == UnOperator) return 3;
  if (name == "*" || name == "/") return 2;
  return 1;  // Бинарные + и -.
}

namespace {
std::string errorText(const std::string& stage, const std::string& text,
                      std::size_t position, const std::string& message) {
  std::string indent;
  for (std::size_t i = 0; i + 1 < position && i < text.size(); ++i) {
    indent += text[i] == '\t' ? '\t' : ' ';
  }
  return text + "\n" + indent + "^\nОшибка в " + stage + ", символ " +
         std::to_string(position) + ": " + message;
}
}  // namespace

ExpressionError::ExpressionError(const std::string& stage,
                                 const std::string& text,
                                 std::size_t position,
                                 const std::string& message)
    : std::runtime_error(errorText(stage, text, position, message)),
      position(position) {}
