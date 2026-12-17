#include "sieve.h"

Set sieve_of_eratosthenes(std::size_t limit) {
    Set primes(limit);
    // У элемента 1 индекс 0. Пропускаем его и добавляем числа от 2 до limit.
    for (std::size_t index = 1; index < limit; ++index) {
        primes.insert(index + 1);
    }

    for (std::size_t prime = 2; prime <= limit / prime; ++prime) {
        if (!primes.is_member(prime)) {
            continue;
        }
        for (std::size_t composite = prime * prime; composite <= limit;) {
            primes.erase(composite);
            if (composite > limit - prime) {
                break;
            }
            composite += prime;
        }
    }
    return primes;
}
