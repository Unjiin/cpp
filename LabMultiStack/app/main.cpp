#include "MultiStack.h"

#include <iostream>

int main() {
    MultiStack stacks(2, 3);
    stacks.push(0, 10);
    stacks.push(1, 20);
    stacks.push(0, 30);

    std::cout << stacks.pop(0) << ' ';
    stacks.push(1, 40);
    std::cout << stacks.pop(1) << ' ';
    std::cout << stacks.pop(1) << ' ';
    std::cout << stacks.pop(0) << '\n';
}
