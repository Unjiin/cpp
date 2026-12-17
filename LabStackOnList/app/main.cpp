#include "StackOnList.h"

#include <iostream>

int main() {
    StackOnList<int> stack;
    stack.push(10);
    stack.push(20);
    stack.push(30);

    while (!stack.empty()) {
        std::cout << stack.top() << ' ';
        stack.pop();
    }
    std::cout << '\n';
}
