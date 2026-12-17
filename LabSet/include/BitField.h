#pragma once

#include <cstddef>
#include <iosfwd>
#include <limits>
#include <vector>

class BitField {
public:
    explicit BitField(std::size_t bit_count = 0);
    BitField(const BitField&) = default;
    BitField(BitField&& other) noexcept;
    BitField& operator=(const BitField&) = default;
    BitField& operator=(BitField&& other) noexcept;

    [[nodiscard]] std::size_t size() const noexcept;
    void set(std::size_t index);
    void reset(std::size_t index);
    [[nodiscard]] bool get(std::size_t index) const;

    BitField& operator&=(const BitField& other);
    BitField& operator|=(const BitField& other);
    [[nodiscard]] BitField operator&(const BitField& other) const;
    [[nodiscard]] BitField operator|(const BitField& other) const;
    [[nodiscard]] BitField operator~() const;
    [[nodiscard]] bool operator==(const BitField& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& output, const BitField& field);
    friend std::istream& operator>>(std::istream& input, BitField& field);

private:
    static constexpr std::size_t bits_per_word = std::numeric_limits<unsigned int>::digits;
    std::vector<unsigned int> words_;
    std::size_t bit_count_{};

    void check_index(std::size_t index) const;
    void check_same_size(const BitField& other) const;
    void clear_unused_bits() noexcept;
};
