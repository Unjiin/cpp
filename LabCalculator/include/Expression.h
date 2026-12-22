// Copyright 2026 Unjiin
#pragma once

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "Lexem.h"
#include "List.h"

class Expression {
 public:
  using Variables = std::vector<std::pair<char, std::optional<double>>>;

  explicit Expression(const std::string& text);

  const std::string& text() const { return text_; }
  const List<Lexem>& tokens() const { return tokens_; }
  const List<Lexem>& postfix() const { return postfix_; }
  const Variables& variables() const { return variables_; }

  void setVariable(char name, double value);
  double evaluate() const;

 private:
  void buildPostfix();
  double variableValue(const Lexem& token) const;

  std::string text_;
  List<Lexem> tokens_;
  List<Lexem> postfix_;
  Variables variables_;
};
