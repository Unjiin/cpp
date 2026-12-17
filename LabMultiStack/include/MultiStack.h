#pragma once

#include <stdexcept>
#include <vector>

// Все стеки делят один массив ячеек. Индекс -1 обозначает конец цепочки.
class MultiStack {
    struct Cell {
        int value = 0;
        int next = -1;
    };

    struct Stack {
        int top = -1;
        int size = 0;
    };

    std::vector<Cell> cells_;
    std::vector<Stack> stacks_;
    int free_ = 0;

public:
    MultiStack(int stackCount, int capacity) {
        if (stackCount <= 0 || capacity <= 0) {
            throw std::invalid_argument("Stack count and capacity must be positive");
        }
        stacks_.resize(stackCount);
        cells_.resize(capacity);
        for (int i = 0; i < capacity - 1; ++i) {
            cells_[i].next = i + 1;
        }
    }

    bool full() const { return free_ == -1; }
    int size(int id) const { return stacks_.at(id).size; }
    bool empty(int id) const { return size(id) == 0; }

    void push(int id, int value) {
        Stack& stack = stacks_.at(id);
        if (full()) {
            throw std::overflow_error("No free cells");
        }

        // Забираем первую свободную ячейку.
        int index = free_;
        free_ = cells_[index].next;

        // Ставим её над прежней вершиной.
        cells_[index].value = value;
        cells_[index].next = stack.top;
        stack.top = index;
        ++stack.size;
    }

    int top(int id) const {
        const Stack& stack = stacks_.at(id);
        if (stack.top == -1) {
            throw std::out_of_range("Stack is empty");
        }
        return cells_[stack.top].value;
    }

    int pop(int id) {
        int value = top(id);
        Stack& stack = stacks_[id];
        int index = stack.top;
        stack.top = cells_[index].next;
        --stack.size;

        // Возвращаем ячейку в начало цепочки свободных.
        cells_[index].next = free_;
        free_ = index;
        return value;
    }

    void clear(int id) {
        while (!empty(id)) {
            pop(id);
        }
    }
};
