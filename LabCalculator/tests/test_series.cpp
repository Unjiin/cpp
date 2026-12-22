// Copyright 2026 Unjiin
#include "Series.h"

#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <stdexcept>

namespace {
constexpr double kPi = 3.14159265358979323846;

TEST(SeriesTest, SineAndCosineUseRadiansAndReduceAngles) {
  for (double x : {0.0, -0.5, kPi / 2, -kPi, 3 * kPi, 21.7, -1500.2}) {
    SCOPED_TRACE(x);
    EXPECT_NEAR(series::sine(x), std::sin(x), 1e-12);
    EXPECT_NEAR(series::cosine(x), std::cos(x), 1e-12);
  }
}

TEST(SeriesTest, EvaluatesTangentAndCotangent) {
  for (double x : {0.2, -0.75, kPi / 4, 2.8, -8.1}) {
    SCOPED_TRACE(x);
    EXPECT_NEAR(series::tangent(x), std::tan(x), 1e-12);
    EXPECT_NEAR(series::cotangent(x), 1 / std::tan(x), 1e-12);
  }
  EXPECT_DOUBLE_EQ(series::tangent(0), 0);
  EXPECT_NEAR(series::cotangent(kPi / 2), 0, 1e-12);
}

TEST(SeriesTest, RejectsPolesButAllowsNearbyAngles) {
  EXPECT_THROW(series::tangent(kPi / 2), std::domain_error);
  EXPECT_THROW(series::tangent(-3 * kPi / 2), std::domain_error);
  EXPECT_THROW(series::cotangent(0), std::domain_error);
  EXPECT_THROW(series::cotangent(-kPi), std::domain_error);
  EXPECT_GT(series::tangent(kPi / 2 - 1e-6), 999999);
  EXPECT_LT(series::tangent(kPi / 2 + 1e-6), -999999);
}

TEST(SeriesTest, AbsoluteValueAlsoHandlesNegativeZero) {
  EXPECT_DOUBLE_EQ(series::absolute(-4.25), 4.25);
  EXPECT_DOUBLE_EQ(series::absolute(2), 2);
  EXPECT_FALSE(std::signbit(series::absolute(-0.0)));
}

TEST(SeriesTest, ComputesIntegerPowersBySquaring) {
  EXPECT_DOUBLE_EQ(series::power(-2, 5), -32);
  EXPECT_DOUBLE_EQ(series::power(-2, 6), 64);
  EXPECT_DOUBLE_EQ(series::power(-2, -3), -0.125);
  EXPECT_DOUBLE_EQ(series::power(4, 0), 1);
  EXPECT_DOUBLE_EQ(series::power(0, 0.25), 0);
  EXPECT_DOUBLE_EQ(series::power(-1, 1e100), 1);
  EXPECT_DOUBLE_EQ(series::power(2, -1074),
                   std::numeric_limits<double>::denorm_min());
}

TEST(SeriesTest, UsesSeriesForFractionalPowers) {
  for (double base : {0.012, 0.9, 1.0, 2.0, 9.0, 1234.5}) {
    for (double exponent : {-1.25, 0.5, 1.0 / 3, 3.125}) {
      SCOPED_TRACE(base);
      SCOPED_TRACE(exponent);
      const double expected = std::pow(base, exponent);
      EXPECT_NEAR(series::power(base, exponent), expected, expected * 1e-12);
    }
  }
  EXPECT_NEAR(series::power(1e-300, 0.5), 1e-150, 1e-162);
  EXPECT_NEAR(series::power(1e300, -0.5), 1e-150, 1e-162);
}

TEST(SeriesTest, RejectsInvalidPowersAndOverflow) {
  EXPECT_THROW(series::power(0, 0), std::domain_error);
  EXPECT_THROW(series::power(0, -2), std::domain_error);
  EXPECT_THROW(series::power(-3, 0.5), std::domain_error);
  EXPECT_THROW(series::power(10, 400), std::overflow_error);
  EXPECT_THROW(series::power(10, 350.5), std::overflow_error);
  EXPECT_DOUBLE_EQ(series::power(10, -350.5), 0);
}

TEST(SeriesTest, RejectsInvalidFloatingPointArguments) {
  const double infinity = std::numeric_limits<double>::infinity();
  const double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_THROW(series::sine(infinity), std::domain_error);
  EXPECT_THROW(series::cosine(nan), std::domain_error);
  EXPECT_THROW(series::tangent(-infinity), std::domain_error);
  EXPECT_THROW(series::cotangent(nan), std::domain_error);
  EXPECT_THROW(series::absolute(nan), std::domain_error);
  EXPECT_THROW(series::power(infinity, 0), std::domain_error);
  EXPECT_THROW(series::power(2, nan), std::domain_error);
}
}  // namespace
