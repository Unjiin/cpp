// Copyright 2026 Unjiin
#include "Series.h"

#include <cmath>
#include <limits>
#include <stdexcept>

namespace series {
namespace {
constexpr long double kPi = 3.14159265358979323846L;
constexpr long double kLn2 = 0.69314718055994530942L;
constexpr double kPoleTolerance = 1e-14;

void checkFinite(double x) {
  if (!std::isfinite(x)) {
    throw std::domain_error("Аргумент должен быть конечным числом.");
  }
}

// У синуса первая степень 1, у косинуса 0. Далее шаг равен двум.
double trigSeries(double angle, int firstDegree) {
  checkFinite(angle);
  const long double x = std::remainder(angle, 2 * kPi);
  long double term = firstDegree == 1 ? x : 1;
  long double sum = term;
  for (int n = firstDegree + 2; n <= 41; n += 2) {
    term *= -x * x / ((n - 1) * n);
    sum += term;
  }
  return static_cast<double>(sum);
}

long double integerPower(long double base, double exponent) {
  if (exponent < 0) {
    base = 1 / base;
    exponent = -exponent;
  }
  long double result = 1;
  while (exponent > 0) {
    if (std::fmod(exponent, 2) == 1) result *= base;
    exponent = std::floor(exponent / 2);
    if (exponent > 0) base *= base;
  }
  return result;
}

// x = m * 2^k. Чем ближе m к 1, тем быстрее сходится ряд.
long double logarithm(double x) {
  int k;
  long double m = std::frexp(x, &k);
  if (m < 0.75L) {
    m *= 2;
    --k;
  }
  const long double z = (m - 1) / (m + 1);
  long double term = z;
  long double sum = z;
  for (int n = 3; n <= 31; n += 2) {
    term *= z * z;
    sum += term / n;
  }
  return k * kLn2 + 2 * sum;
}

// exp(x) = 2^k * exp(r), где |r| <= ln(2) / 2.
long double exponential(long double x) {
  if (x > 710) throw std::overflow_error("Слишком большая степень.");
  if (x < -750) return 0;
  const int k = static_cast<int>(std::round(x / kLn2));
  const long double r = x - k * kLn2;
  long double term = 1;
  long double sum = 1;
  for (int n = 1; n <= 18; ++n) {
    term *= r / n;
    sum += term;
  }
  return std::ldexp(sum, k);
}
}  // namespace

double sine(double x) {
  return trigSeries(x, 1);
}

double cosine(double x) {
  return trigSeries(x, 0);
}

double tangent(double x) {
  const double denominator = cosine(x);
  if (absolute(denominator) < kPoleTolerance) {
    throw std::domain_error("Тангенс не определён при нулевом косинусе.");
  }
  return sine(x) / denominator;
}

double cotangent(double x) {
  const double denominator = sine(x);
  if (absolute(denominator) < kPoleTolerance) {
    throw std::domain_error("Котангенс не определён при нулевом синусе.");
  }
  return cosine(x) / denominator;
}

double absolute(double x) {
  checkFinite(x);
  if (x == 0) return 0;
  return x < 0 ? -x : x;
}

double power(double base, double exponent) {
  checkFinite(base);
  checkFinite(exponent);
  if (base == 0) {
    if (exponent == 0) throw std::domain_error("Степень 0^0 не определена.");
    if (exponent < 0) {
      throw std::domain_error("Ноль в отрицательной степени недопустим.");
    }
    return 0;
  }

  long double result;
  if (exponent == std::trunc(exponent)) {
    result = integerPower(base, exponent);
  } else {
    if (base < 0) {
      throw std::domain_error("Для отрицательного числа нужна целая степень.");
    }
    result = exponential(exponent * logarithm(base));
  }

  const double limit = std::numeric_limits<double>::max();
  if (!std::isfinite(result) || result > limit || result < -limit) {
    throw std::overflow_error("Результат степени вне диапазона double.");
  }
  return static_cast<double>(result);
}

}  // namespace series
