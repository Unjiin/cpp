#pragma once

#include "BitField.h"

#include <cstddef>
#include <iosfwd>

// Elements are numbered 1..universe_size; element k is stored in bit k-1.
class Set {
public:
    explicit Set(std::size_t universe_size = 0);
    explicit Set(const BitField& bits);
    explicit Set(BitField&& bits) noexcept;
    Set(const Set&) = default;
    Set(Set&&) noexcept = default;
    Set& operator=(const Set&) = default;
    Set& operator=(Set&&) noexcept = default;

    [[nodiscard]] std::size_t universe_size() const noexcept;
    [[nodiscard]] std::size_t size() const;
    void insert(std::size_t element);
    void erase(std::size_t element);
    [[nodiscard]] bool is_member(std::size_t element) const;

    Set& operator+=(std::size_t element);
    Set& operator-=(std::size_t element);
    Set& operator*=(std::size_t element);
    [[nodiscard]] Set operator+(std::size_t element) const;
    [[nodiscard]] Set operator-(std::size_t element) const;
    [[nodiscard]] Set operator*(std::size_t element) const;

    Set& operator+=(const Set& other);
    Set& operator-=(const Set& other);
    Set& operator*=(const Set& other);
    [[nodiscard]] Set operator+(const Set& other) const;
    [[nodiscard]] Set operator-(const Set& other) const;
    [[nodiscard]] Set operator*(const Set& other) const;
    [[nodiscard]] Set operator-() const;
    [[nodiscard]] bool operator==(const Set& other) const noexcept;

    explicit operator BitField() const;

    friend std::ostream& operator<<(std::ostream& output, const Set& set);
    friend std::istream& operator>>(std::istream& input, Set& set);

private:
    BitField bits_;
    void check_element(std::size_t element) const;
    void check_same_universe(const Set& other) const;
};
