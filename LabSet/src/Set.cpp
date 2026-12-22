#include "Set.h"

#include <istream>
#include <ostream>
#include <stdexcept>
#include <utility>
#include <vector>

Set::Set(std::size_t universe_size) : bits_(universe_size) {}
Set::Set(const BitField& bits) : bits_(bits) {}
Set::Set(BitField&& bits) noexcept : bits_(std::move(bits)) {}

std::size_t Set::universe_size() const noexcept {
    return bits_.size();
}

std::size_t Set::size() const {
    std::size_t count = 0;
    for (std::size_t index = 0; index < universe_size(); ++index) {
        if (bits_.get(index)) {
            ++count;
        }
    }
    return count;
}

void Set::check_element(std::size_t element) const {
    if (element == 0 || element > universe_size()) {
        throw std::out_of_range("element is outside the universe");
    }
}

void Set::check_same_universe(const Set& other) const {
    if (universe_size() != other.universe_size()) {
        throw std::invalid_argument("sets must have equal universes");
    }
}

void Set::insert(std::size_t element) {
    check_element(element);
    bits_.set(element - 1);
}

void Set::erase(std::size_t element) {
    check_element(element);
    bits_.reset(element - 1);
}

bool Set::is_member(std::size_t element) const {
    check_element(element);
    return bits_.get(element - 1);
}

Set& Set::operator+=(std::size_t element) {
    insert(element);
    return *this;
}

Set& Set::operator-=(std::size_t element) {
    erase(element);
    return *this;
}

Set& Set::operator*=(std::size_t element) {
    const bool was_member = is_member(element);
    bits_ = BitField(universe_size());
    if (was_member) {
        insert(element);
    }
    return *this;
}

Set Set::operator+(std::size_t element) const {
    Set result(*this);
    result += element;
    return result;
}

Set Set::operator-(std::size_t element) const {
    Set result(*this);
    result -= element;
    return result;
}

Set Set::operator*(std::size_t element) const {
    Set result(*this);
    result *= element;
    return result;
}

Set& Set::operator+=(const Set& other) {
    check_same_universe(other);
    bits_ |= other.bits_;
    return *this;
}

Set& Set::operator-=(const Set& other) {
    check_same_universe(other);
    bits_ &= ~other.bits_;
    return *this;
}

Set& Set::operator*=(const Set& other) {
    check_same_universe(other);
    bits_ &= other.bits_;
    return *this;
}

Set Set::operator+(const Set& other) const {
    Set result(*this);
    result += other;
    return result;
}

Set Set::operator-(const Set& other) const {
    Set result(*this);
    result -= other;
    return result;
}

Set Set::operator*(const Set& other) const {
    Set result(*this);
    result *= other;
    return result;
}

Set Set::operator-() const {
    return Set(~bits_);
}

bool Set::operator==(const Set& other) const noexcept {
    return bits_ == other.bits_;
}

Set::operator BitField() const {
    return bits_;
}

std::ostream& operator<<(std::ostream& output, const Set& set) {
    output << "{ ";
    bool first_element = true;
    for (std::size_t index = 0; index < set.universe_size(); ++index) {
        if (set.bits_.get(index)) {
            if (!first_element) {
                output << ", ";
            }
            output << index + 1;
            first_element = false;
        }
    }
    return output << " }";
}

std::istream& operator>>(std::istream& input, Set& set) {
    char symbol{};
    if (!(input >> symbol)) {
        return input;
    }
    if (symbol != '{') {
        input.setstate(std::ios::failbit);
        return input;
    }

    input >> std::ws;
    if (input.peek() == '}') {
        input.get();
        set = Set(set.universe_size());
        return input;
    }

    std::vector<std::size_t> elements;
    std::size_t parsed_universe_size = set.universe_size();
    while (true) {
        input >> std::ws;
        std::size_t value{};
        // Поток может прочитать отрицательное число как большое беззнаковое.
        if (input.peek() == '-' || !(input >> value) || value == 0) {
            input.setstate(std::ios::failbit);
            return input;
        }
        if (set.universe_size() == 0 && value > parsed_universe_size) {
            parsed_universe_size = value;
        }
        if (value > parsed_universe_size) {
            input.setstate(std::ios::failbit);
            return input;
        }
        elements.push_back(value);
        if (!(input >> symbol)) {
            return input;
        }
        if (symbol == '}') {
            break;
        }
        if (symbol != ',') {
            input.setstate(std::ios::failbit);
            return input;
        }
    }

    Set parsed(parsed_universe_size);
    for (std::size_t element : elements) {
        parsed.insert(element);
    }
    set = std::move(parsed);
    return input;
}
