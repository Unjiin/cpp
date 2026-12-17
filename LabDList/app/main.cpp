#include "DLinkedList.h"

#include <iostream>

int main() {
    DLinkedList<int> numbers;
    numbers.push_back(10);
    numbers.push_back(30);
    auto middle = numbers.insert(numbers.begin() + 1, 20);

    std::cout << "Forward:";
    for (int value : numbers) {
        std::cout << ' ' << value;
    }

    std::cout << "\nBackward:";
    auto it = numbers.end();
    while (it != numbers.begin()) {
        --it;
        std::cout << ' ' << *it;
    }

    auto next = numbers.erase(middle);
    std::cout << "\nAfter the removed element: " << *next << '\n';
}
