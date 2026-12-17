#pragma once

#include "List.h"

#include <cstddef>
#include <utility>

template <typename T>
class QueueOnList {
    List<T> items_;

public:
    void push(T value) { items_.push_back(std::move(value)); }
    void pop() { items_.pop_front(); }

    T& front() { return items_.front(); }
    const T& front() const { return items_.front(); }

    bool empty() const noexcept { return items_.empty(); }
    std::size_t size() const noexcept { return items_.size(); }
    void clear() noexcept { items_.clear(); }
};
