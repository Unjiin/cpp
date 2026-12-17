#pragma once

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class List {
    struct Node {
        T value;
        Node* next;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

    void checkNotEmpty() const {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
    }

public:
    class Iterator {
        Node* current_ = nullptr;
        explicit Iterator(Node* node) : current_(node) {}
        friend class List;

        void checkPosition() const {
            if (current_ == nullptr) {
                throw std::out_of_range("Iterator is at the end");
            }
        }

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator() = default;

        T& operator*() const {
            checkPosition();
            return current_->value;
        }

        T* operator->() const { return std::addressof(operator*()); }

        Iterator& operator++() {
            checkPosition();
            current_ = current_->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator old = *this;
            ++(*this);
            return old;
        }

        Iterator& operator+=(std::size_t steps) {
            for (std::size_t i = 0; i < steps; ++i) {
                ++(*this);
            }
            return *this;
        }

        Iterator operator+(std::size_t steps) const {
            Iterator result = *this;
            result += steps;
            return result;
        }

        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }
    };

    List() = default;

    List(std::initializer_list<T> values) : List() {
        for (const T& value : values) {
            push_back(value);
        }
    }

    List(const List& other) : List() {
        for (const Node* node = other.head_; node != nullptr; node = node->next) {
            push_back(node->value);
        }
    }

    List(List&& other) noexcept { swap(other); }

    List& operator=(List other) {
        swap(other);
        return *this;
    }

    ~List() { clear(); }

    void swap(List& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

    void push_front(T value) {
        head_ = new Node{std::move(value), head_};
        if (tail_ == nullptr) {
            tail_ = head_;
        }
        ++size_;
    }

    void push_back(T value) {
        Node* node = new Node{std::move(value), nullptr};
        if (empty()) {
            head_ = node;
        } else {
            tail_->next = node;
        }
        tail_ = node;
        ++size_;
    }

    void pop_front() {
        checkNotEmpty();
        Node* old = head_;
        head_ = head_->next;
        delete old;
        --size_;
        if (head_ == nullptr) {
            tail_ = nullptr;
        }
    }

    T& front() {
        checkNotEmpty();
        return head_->value;
    }

    const T& front() const {
        checkNotEmpty();
        return head_->value;
    }

    T& back() {
        checkNotEmpty();
        return tail_->value;
    }

    const T& back() const {
        checkNotEmpty();
        return tail_->value;
    }

    void clear() noexcept {
        while (!empty()) {
            pop_front();
        }
    }

    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }
    Iterator begin() noexcept { return Iterator(head_); }
    Iterator end() noexcept { return Iterator(nullptr); }
};
