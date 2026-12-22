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
        int top_index = -1;
        int size = 0;
    };

    std::vector<Cell> cells_;
    std::vector<Stack> stacks_;
    int first_free_ = 0;

public:
    MultiStack(int stack_count, int capacity) {
        if (stack_count <= 0 || capacity <= 0) {
            throw std::invalid_argument("Stack count and capacity must be positive");
        }
        stacks_.resize(stack_count);
        cells_.resize(capacity);
        for (int i = 0; i < capacity - 1; ++i) {
            cells_[i].next = i + 1;
        }
    }

    bool full() const { return first_free_ == -1; }
    int size(int stack_id) const { return stacks_.at(stack_id).size; }
    bool empty(int stack_id) const { return size(stack_id) == 0; }

    void push(int stack_id, int value) {
        Stack& stack = stacks_.at(stack_id);
        if (full()) {
            throw std::overflow_error("No free cells");
        }

        // Забираем первую свободную ячейку.
        int index = first_free_;
        first_free_ = cells_[index].next;

        // Ставим её над прежней вершиной.
        cells_[index].value = value;
        cells_[index].next = stack.top_index;
        stack.top_index = index;
        ++stack.size;
    }

    int top(int stack_id) const {
        const Stack& stack = stacks_.at(stack_id);
        if (stack.top_index == -1) {
            throw std::out_of_range("Stack is empty");
        }
        return cells_[stack.top_index].value;
    }

    int pop(int stack_id) {
        int value = top(stack_id);
        Stack& stack = stacks_[stack_id];
        int index = stack.top_index;
        stack.top_index = cells_[index].next;
        --stack.size;

        // Возвращаем ячейку в начало цепочки свободных.
        cells_[index].next = first_free_;
        first_free_ = index;
        return value;
    }

    void clear(int stack_id) {
        while (!empty(stack_id)) {
            pop(stack_id);
        }
    }
};
