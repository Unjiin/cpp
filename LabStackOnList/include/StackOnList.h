// Copyright 2026 Unjiin
#pragma once

#include <cstddef>
#include <utility>

#include "List.h"

template <typename T>
class StackOnList {
  List<T> items_;

 public:
  void push(T value) { items_.push_front(std::move(value)); }
  void pop() { items_.pop_front(); }

  T& top() { return items_.front(); }
  const T& top() const { return items_.front(); }

  bool empty() const noexcept { return items_.empty(); }
  std::size_t size() const noexcept { return items_.size(); }
  void clear() noexcept { items_.clear(); }
};
