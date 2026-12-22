#include "BitField.h"

#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

BitField::BitField(std::size_t bit_count)
    : words_(bit_count / bits_per_word + (bit_count % bits_per_word != 0), 0u),
      bit_count_(bit_count) {}

BitField::BitField(BitField&& other) noexcept
    : words_(std::move(other.words_)),
      bit_count_(std::exchange(other.bit_count_, 0)) {}

BitField& BitField::operator=(BitField&& other) noexcept {
    if (this != &other) {
        words_ = std::move(other.words_);
        bit_count_ = std::exchange(other.bit_count_, 0);
    }
    return *this;
}

std::size_t BitField::size() const noexcept {
    return bit_count_;
}

void BitField::check_index(std::size_t index) const {
    if (index >= bit_count_) {
        throw std::out_of_range("bit index is out of range");
    }
}

void BitField::check_same_size(const BitField& other) const {
    if (bit_count_ != other.bit_count_) {
        throw std::invalid_argument("bit fields must have equal sizes");
    }
}

void BitField::set(std::size_t index) {
    check_index(index);
    words_[index / bits_per_word] |= 1u << (index % bits_per_word);
}

void BitField::reset(std::size_t index) {
    check_index(index);
    words_[index / bits_per_word] &= ~(1u << (index % bits_per_word));
}

bool BitField::get(std::size_t index) const {
    check_index(index);
    return (words_[index / bits_per_word] & (1u << (index % bits_per_word))) != 0;
}

BitField& BitField::operator&=(const BitField& other) {
    check_same_size(other);
    for (std::size_t i = 0; i < words_.size(); ++i) {
        words_[i] &= other.words_[i];
    }
    return *this;
}

BitField& BitField::operator|=(const BitField& other) {
    check_same_size(other);
    for (std::size_t i = 0; i < words_.size(); ++i) {
        words_[i] |= other.words_[i];
    }
    return *this;
}

BitField BitField::operator&(const BitField& other) const {
    BitField result(*this);
    result &= other;
    return result;
}

BitField BitField::operator|(const BitField& other) const {
    BitField result(*this);
    result |= other;
    return result;
}

void BitField::clear_unused_bits() noexcept {
    const std::size_t used_bits = bit_count_ % bits_per_word;
    if (used_bits != 0) {
        words_.back() &= (1u << used_bits) - 1u;
    }
}

BitField BitField::operator~() const {
    BitField result(*this);
    for (unsigned int& word : result.words_) {
        word = ~word;
    }
    result.clear_unused_bits();
    return result;
}

bool BitField::operator==(const BitField& other) const noexcept {
    return bit_count_ == other.bit_count_ && words_ == other.words_;
}

std::ostream& operator<<(std::ostream& output, const BitField& field) {
    for (std::size_t index = 0; index < field.size(); ++index) {
        output << (field.get(index) ? '1' : '0');
    }
    return output;
}

std::istream& operator>>(std::istream& input, BitField& field) {
    std::string digits;
    if (!(input >> digits)) {
        return input;
    }
    BitField parsed(digits.size());
    for (std::size_t index = 0; index < digits.size(); ++index) {
        if (digits[index] != '0' && digits[index] != '1') {
            input.setstate(std::ios::failbit);
            return input;
        }
        if (digits[index] == '1') {
            parsed.set(index);
        }
    }
    field = std::move(parsed);
    return input;
}
