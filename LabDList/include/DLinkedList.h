#pragma once

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <utility>

template <typename T>
class DLinkedList {
    struct Node {
        T value;
        Node* prev;
        Node* next;
    };

    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;

public:
    class Iterator {
        Node* node_ = nullptr;
        DLinkedList* list_ = nullptr;

        std::ptrdiff_t position() const {
            std::ptrdiff_t index = 0;
            Node* current = list_->head_;
            while (current != node_) {
                if (current == nullptr) {
                    throw std::invalid_argument("Invalid iterator");
                }
                current = current->next;
                ++index;
            }
            return index;
        }

    public:
        Iterator() = default;
        Iterator(Node* node, DLinkedList* list) : node_(node), list_(list) {}

        // Только сам список может менять связи между узлами.
        Iterator insertBefore(DLinkedList& list, T&& value) const {
            if (list_ != &list) {
                throw std::invalid_argument("Foreign iterator");
            }
            return list.insertNode(node_, std::move(value));
        }

        Iterator eraseFrom(DLinkedList& list) const {
            if (list_ != &list || node_ == nullptr) {
                throw std::invalid_argument("Invalid erase position");
            }
            return list.eraseNode(node_);
        }

        T& operator*() const {
            if (node_ == nullptr) {
                throw std::out_of_range("Cannot dereference end iterator");
            }
            return node_->value;
        }

        T* operator->() const {
            return std::addressof(operator*());
        }

        bool operator==(const Iterator& other) const {
            return list_ == other.list_ && node_ == other.node_;
        }

        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }

        Iterator& operator++() {
            if (node_ == nullptr) {
                throw std::out_of_range("Cannot increment end iterator");
            }
            node_ = node_->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator old = *this;
            ++(*this);
            return old;
        }

        Iterator& operator--() {
            if (list_ == nullptr || node_ == list_->head_) {
                throw std::out_of_range("Cannot decrement begin iterator");
            }
            // Из end() можно вернуться на последний узел.
            node_ = node_ == nullptr ? list_->tail_ : node_->prev;
            return *this;
        }

        Iterator operator--(int) {
            Iterator old = *this;
            --(*this);
            return old;
        }

        Iterator& operator+=(std::ptrdiff_t offset) {
            while (offset > 0) {
                ++(*this);
                --offset;
            }
            while (offset < 0) {
                --(*this);
                ++offset;
            }
            return *this;
        }

        Iterator& operator-=(std::ptrdiff_t offset) {
            while (offset > 0) {
                --(*this);
                --offset;
            }
            while (offset < 0) {
                ++(*this);
                ++offset;
            }
            return *this;
        }

        Iterator operator+(std::ptrdiff_t offset) const {
            Iterator result = *this;
            result += offset;
            return result;
        }

        Iterator operator-(std::ptrdiff_t offset) const {
            Iterator result = *this;
            result -= offset;
            return result;
        }

        std::ptrdiff_t operator-(const Iterator& other) const {
            if (list_ != other.list_) {
                throw std::invalid_argument("Iterators belong to different lists");
            }
            if (*this == other) {
                return 0;
            }
            return position() - other.position();
        }
    };

    using iterator = Iterator;

    DLinkedList() = default;

    DLinkedList(const DLinkedList& other) {
        DLinkedList copy;
        for (const Node* node = other.head_; node != nullptr; node = node->next) {
            copy.push_back(node->value);
        }
        swap(copy);
    }

    DLinkedList(DLinkedList&& other) noexcept {
        swap(other);
    }

    DLinkedList& operator=(const DLinkedList& other) {
        if (this != &other) {
            DLinkedList copy(other);
            swap(copy);
        }
        return *this;
    }

    DLinkedList& operator=(DLinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            swap(other);
        }
        return *this;
    }

    ~DLinkedList() {
        clear();
    }

    void swap(DLinkedList& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    iterator begin() { return iterator(head_, this); }
    iterator end() { return iterator(nullptr, this); }

    iterator insert(iterator pos, T value) {
        return pos.insertBefore(*this, std::move(value));
    }

    iterator erase(iterator pos) {
        return pos.eraseFrom(*this);
    }

    void push_front(T value) {
        insertNode(head_, std::move(value));
    }

    void push_back(T value) {
        insertNode(nullptr, std::move(value));
    }

    void pop_front() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        eraseNode(head_);
    }

    void pop_back() {
        if (empty()) {
            throw std::out_of_range("List is empty");
        }
        eraseNode(tail_);
    }

    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

private:
    iterator insertNode(Node* right, T&& value) {
        // Если правого соседа нет, вставляем после хвоста.
        Node* left = right == nullptr ? tail_ : right->prev;
        Node* node = new Node{std::move(value), left, right};

        if (left != nullptr) {
            left->next = node;
        } else {
            head_ = node;
        }

        if (right != nullptr) {
            right->prev = node;
        } else {
            tail_ = node;
        }

        ++size_;
        return iterator(node, this);
    }

    iterator eraseNode(Node* node) {
        Node* left = node->prev;
        Node* right = node->next;

        if (left != nullptr) {
            left->next = right;
        } else {
            head_ = right;
        }

        if (right != nullptr) {
            right->prev = left;
        } else {
            tail_ = left;
        }

        delete node;
        --size_;
        return iterator(right, this);
    }
};
