#include "Set.h"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

TEST(SetTest, InsertsErasesAndChecksElements) {
    Set values(40);
    values.insert(1);
    values.insert(32);
    values.insert(40);
    values.insert(40);
    EXPECT_EQ(values.size(), 3);
    EXPECT_TRUE(values.is_member(32));
    values.erase(32);
    EXPECT_FALSE(values.is_member(32));
    EXPECT_THROW(values.insert(0), std::out_of_range);
    EXPECT_THROW(values.erase(41), std::out_of_range);
}

TEST(SetTest, SupportsElementOperators) {
    const Set empty(5);
    const Set values = empty + 2 + 4;
    EXPECT_TRUE(values.is_member(2));
    EXPECT_EQ((values - 2).size(), 1);
    EXPECT_EQ((values * 4).size(), 1);
    EXPECT_EQ((values * 3).size(), 0);
    Set changed = values;
    changed += 1;
    changed -= 2;
    changed *= 4;
    EXPECT_EQ(changed.size(), 1);
    EXPECT_TRUE(changed.is_member(4));
}

TEST(SetTest, SupportsUnionDifferenceIntersectionAndComplement) {
    Set left(5);
    left += 1;
    left += 3;
    Set right(5);
    right += 3;
    right += 4;
    EXPECT_EQ((left + right).size(), 3);
    EXPECT_TRUE((left - right).is_member(1));
    EXPECT_EQ((left - right).size(), 1);
    EXPECT_TRUE((left * right).is_member(3));
    EXPECT_EQ((left * right).size(), 1);
    EXPECT_TRUE((-left).is_member(2));
    EXPECT_FALSE((-left).is_member(1));
    EXPECT_EQ((-left).size(), 3);

    Set changed = left;
    changed += right;
    EXPECT_EQ(changed, left + right);
    changed -= right;
    EXPECT_EQ(changed, left - right);
    changed = left;
    changed *= right;
    EXPECT_EQ(changed, left * right);
    EXPECT_THROW(static_cast<void>(left + Set(4)), std::invalid_argument);
}

TEST(SetTest, ConvertsToAndFromBitField) {
    BitField bits(38);
    bits.set(1);
    bits.set(37);
    Set values(bits);
    EXPECT_TRUE(values.is_member(2));
    EXPECT_TRUE(values.is_member(38));
    EXPECT_EQ(static_cast<BitField>(values), bits);

    Set moved(std::move(bits));
    EXPECT_EQ(bits.size(), 0);
    EXPECT_EQ(moved, values);
}

TEST(SetTest, ChecksUniverseAndHandlesSelfDifference) {
    Set values = Set(3) + 1 + 3;
    const Set original = values;
    EXPECT_THROW(values *= 0, std::out_of_range);
    EXPECT_THROW(values -= Set(4), std::invalid_argument);
    EXPECT_THROW(values *= Set(2), std::invalid_argument);
    EXPECT_EQ(values, original);
    values -= values;
    EXPECT_EQ(values, Set(3));
    EXPECT_EQ(-Set(), Set());
}

TEST(SetTest, ReadsDuplicatesInfersUniverseAndAcceptsEmptySet) {
    std::istringstream input("{ 7, 2, 7 } {}");
    Set values;
    ASSERT_TRUE(input >> values);
    EXPECT_EQ(values, Set(7) + 2 + 7);
    ASSERT_TRUE(input >> values);
    EXPECT_EQ(values, Set(7));
}

TEST(SetTest, CopiesAndMovesIndependently) {
    Set original(5);
    original.insert(2);
    Set copy = original;
    copy.insert(4);
    EXPECT_FALSE(original.is_member(4));
    Set moved(std::move(copy));
    EXPECT_EQ(copy.universe_size(), 0);
    EXPECT_TRUE(moved.is_member(4));
    Set assigned;
    assigned = std::move(moved);
    EXPECT_EQ(moved.universe_size(), 0);
    EXPECT_TRUE(assigned.is_member(4));
}

TEST(SetTest, ReadsAndWritesExampleFormat) {
    const std::string digits = "01110101010011000010010101000010101111";
    const std::string members =
        "{ 2, 3, 4, 6, 8, 10, 13, 14, 19, 22, 24, 26, 31, 33, 35, 36, 37, 38 }";
    BitField bits;
    std::istringstream bit_input(digits);
    bit_input >> bits;
    Set values(38);
    std::istringstream set_input(members);
    set_input >> values;
    ASSERT_TRUE(set_input);
    EXPECT_EQ(static_cast<BitField>(values), bits);
    std::ostringstream output;
    output << values;
    EXPECT_EQ(output.str(), members);
}

TEST(SetTest, RejectsInvalidInputWithoutChangingValue) {
    const Set original = Set(3) + 2;
    for (const char* text : {"{1, 4}", "{1, }", "{0}", "{-1}", "{1 2}", "{1", "1, 2}"}) {
        Set values = original;
        std::istringstream input(text);
        input >> values;
        EXPECT_TRUE(input.fail()) << text;
        EXPECT_EQ(values, original) << text;
    }
}
