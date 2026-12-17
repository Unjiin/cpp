#include "BitField.h"

#include <gtest/gtest.h>

#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

TEST(BitFieldTest, SetsResetsAndReadsAcrossWordBoundary) {
    BitField bits(65);
    bits.set(0);
    bits.set(31);
    bits.set(32);
    bits.set(64);
    EXPECT_TRUE(bits.get(0));
    EXPECT_TRUE(bits.get(31));
    EXPECT_TRUE(bits.get(32));
    EXPECT_TRUE(bits.get(64));
    bits.reset(32);
    EXPECT_FALSE(bits.get(32));
    EXPECT_THROW(bits.set(65), std::out_of_range);
    EXPECT_THROW(static_cast<void>(bits.get(65)), std::out_of_range);
}

TEST(BitFieldTest, PerformsBitwiseOperationsAndMasksUnusedBits) {
    BitField left(35);
    BitField right(35);
    left.set(0);
    left.set(34);
    right.set(0);
    right.set(32);
    EXPECT_TRUE((left & right).get(0));
    EXPECT_FALSE((left & right).get(34));
    EXPECT_TRUE((left | right).get(32));
    EXPECT_TRUE((~left).get(32));
    EXPECT_FALSE((~left).get(34));
    EXPECT_EQ((~(~left)), left);
    EXPECT_THROW(static_cast<void>(left | BitField(34)), std::invalid_argument);
}

TEST(BitFieldTest, ComplementMatchesExplicitBitsForEmptyFullAndPartialWords) {
    const std::size_t width = std::numeric_limits<unsigned int>::digits;
    for (std::size_t length : {std::size_t{0}, width - 1, width, width + 1}) {
        BitField expected(length);
        for (std::size_t index = 0; index < length; ++index) {
            expected.set(index);
        }
        EXPECT_EQ(~BitField(length), expected) << "length = " << length;
    }
}

TEST(BitFieldTest, InvalidAccessAndSizeMismatchDoNotChangeBits) {
    BitField bits(2);
    bits.set(1);
    const BitField original = bits;
    EXPECT_THROW(bits.reset(2), std::out_of_range);
    EXPECT_THROW(bits &= BitField(1), std::invalid_argument);
    EXPECT_THROW(bits |= BitField(3), std::invalid_argument);
    EXPECT_EQ(bits, original);
}

TEST(BitFieldTest, SupportsCompoundOperationsAndCopies) {
    BitField bits(3);
    bits.set(1);
    BitField copy = bits;
    copy.set(2);
    EXPECT_FALSE(bits.get(2));
    copy &= bits;
    EXPECT_EQ(copy, bits);
    copy |= ~bits;
    EXPECT_EQ(copy, BitField(3) | ~BitField(3));
}

TEST(BitFieldTest, SupportsMoveConstructionAndAssignment) {
    BitField original(3);
    original.set(2);
    BitField moved(std::move(original));
    EXPECT_EQ(original.size(), 0);
    EXPECT_TRUE(moved.get(2));
    BitField assigned;
    assigned = std::move(moved);
    EXPECT_EQ(moved.size(), 0);
    EXPECT_TRUE(assigned.get(2));
}

TEST(BitFieldTest, ReadsAndWritesBinaryFormat) {
    const std::string sample = "01110101010011000010010101000010101111";
    std::istringstream input(sample);
    BitField bits;
    input >> bits;
    ASSERT_TRUE(input);
    EXPECT_EQ(bits.size(), sample.size());
    std::ostringstream output;
    output << bits;
    EXPECT_EQ(output.str(), sample);
}

TEST(BitFieldTest, RejectsInvalidInputWithoutChangingValue) {
    BitField bits(2);
    bits.set(0);
    std::istringstream input("01x");
    input >> bits;
    EXPECT_TRUE(input.fail());
    EXPECT_EQ(bits.size(), 2);
    EXPECT_TRUE(bits.get(0));
}
