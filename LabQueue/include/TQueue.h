#pragma once

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T>
class TQueue {
 public:
  TQueue() : buffer_(4) {}
  TQueue(const TQueue&) = default;

  TQueue(TQueue&& other) : TQueue() { swap(other); }

  TQueue& operator=(TQueue other) {
    swap(other);
    return *this;
  }

  [[nodiscard]] bool empty() const noexcept { return size_ == 0; }
  [[nodiscard]] std::size_t size() const noexcept { return size_; }

  void push(T value) {
    if (size_ == buffer_.size()) {
      expand_buffer();
    }
    const std::size_t tail_index = (head_ + size_) % buffer_.size();
    buffer_[tail_index].emplace(std::move(value));
    ++size_;
  }

  T pop() {
    if (empty()) {
      throw std::out_of_range("queue is empty");
    }
    T value = std::move(*buffer_[head_]);
    buffer_[head_].reset();
    head_ = (head_ + 1) % buffer_.size();
    --size_;
    return value;
  }

  T& front() {
    if (empty()) {
      throw std::out_of_range("queue is empty");
    }
    return *buffer_[head_];
  }

  const T& front() const {
    if (empty()) {
      throw std::out_of_range("queue is empty");
    }
    return *buffer_[head_];
  }

  void clear() {
    for (std::size_t i = 0; i < size_; ++i) {
      buffer_[(head_ + i) % buffer_.size()].reset();
    }
    head_ = 0;
    size_ = 0;
  }

 private:
  void swap(TQueue& other) noexcept {
    buffer_.swap(other.buffer_);
    std::swap(head_, other.head_);
    std::swap(size_, other.size_);
  }

  void expand_buffer() {
    std::vector<std::optional<T>> new_buffer(buffer_.size() * 2);
    // Переносим элементы в порядке очереди, даже если начало буфера было в середине.
    for (std::size_t i = 0; i < size_; ++i) {
      auto& element = *buffer_[(head_ + i) % buffer_.size()];
      new_buffer[i].emplace(std::move_if_noexcept(element));
    }
    buffer_ = std::move(new_buffer);
    head_ = 0;
  }

  std::vector<std::optional<T>> buffer_;
  std::size_t head_ = 0;
  std::size_t size_ = 0;
};
