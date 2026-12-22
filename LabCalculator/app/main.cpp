// Copyright 2026 Unjiin
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Calculator.h"

int main() {
#ifdef _WIN32
  const auto previous = GetConsoleOutputCP();
  SetConsoleOutputCP(CP_UTF8);
#endif

  runCalculator(std::cin, std::cout);

#ifdef _WIN32
  if (previous != 0) SetConsoleOutputCP(previous);
#endif
}
