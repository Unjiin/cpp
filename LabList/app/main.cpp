#include "List.h"

#include <iostream>

int main() {
    List<int> numbers{1, 2, 3};
    for (int& number : numbers) {
        number *= 2;
        std::cout << number << ' ';
    }
    std::cout << '\n';
}
