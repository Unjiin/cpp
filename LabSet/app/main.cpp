#include "sieve.h"

#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::cout << "Upper bound (0..10000000): ";
    std::string line;
    std::getline(std::cin, line);
    std::istringstream input(line);
    int limit{};
    char extra{};
    if (!(input >> limit) || limit < 0 || limit > 10000000 || (input >> extra)) {
        std::cerr << "Invalid upper bound\n";
        return 1;
    }

    const Set primes = sieve_of_eratosthenes(static_cast<std::size_t>(limit));
    std::cout << primes << '\n';
    return 0;
}
