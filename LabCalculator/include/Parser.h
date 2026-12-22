// Copyright 2026 Unjiin
#pragma once

#include <string>

#include "Lexem.h"
#include "List.h"

class Parser {
 public:
  static List<Lexem> parse(const std::string& text);
};
