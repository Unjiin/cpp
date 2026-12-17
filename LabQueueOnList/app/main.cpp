#include "QueueOnList.h"

#include <iostream>

int main() {
    QueueOnList<int> queue;
    queue.push(10);
    queue.push(20);
    queue.push(30);

    while (!queue.empty()) {
        std::cout << queue.front() << ' ';
        queue.pop();
    }
    std::cout << '\n';
}
