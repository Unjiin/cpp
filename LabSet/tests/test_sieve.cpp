#include "sieve.h"

#include <gtest/gtest.h>

#include <sstream>

TEST(SieveTest, HandlesSmallBounds) {
    EXPECT_EQ(sieve_of_eratosthenes(0).size(), 0);
    EXPECT_EQ(sieve_of_eratosthenes(1).size(), 0);
    EXPECT_EQ(sieve_of_eratosthenes(2).size(), 1);
    EXPECT_TRUE(sieve_of_eratosthenes(2).is_member(2));
}

TEST(SieveTest, FindsPrimesThroughThirty) {
    const Set primes = sieve_of_eratosthenes(30);
    std::ostringstream output;
    output << primes;
    EXPECT_EQ(output.str(), "{ 2, 3, 5, 7, 11, 13, 17, 19, 23, 29 }");
    EXPECT_EQ(primes.size(), 10);
    EXPECT_FALSE(primes.is_member(1));
    EXPECT_FALSE(primes.is_member(25));
}

TEST(SieveTest, HandlesWordBoundaryAndSquareOfPrime) {
    const Set primes = sieve_of_eratosthenes(49);
    EXPECT_TRUE(primes.is_member(31));
    EXPECT_TRUE(primes.is_member(37));
    EXPECT_TRUE(primes.is_member(47));
    EXPECT_FALSE(primes.is_member(32));
    EXPECT_FALSE(primes.is_member(49));
}

TEST(SieveTest, IncludesPrimeUpperBoundAndCountsPrimesThroughThousand) {
    const Set primes = sieve_of_eratosthenes(97);
    EXPECT_EQ(primes.universe_size(), 97);
    EXPECT_TRUE(primes.is_member(97));
    EXPECT_EQ(sieve_of_eratosthenes(1000).size(), 168);
}
