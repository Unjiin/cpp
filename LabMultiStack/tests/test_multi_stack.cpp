#include "MultiStack.h"

#include <gtest/gtest.h>
#include <stdexcept>

TEST(MultiStackTest, RejectsInvalidDimensions) {
    EXPECT_THROW(MultiStack(0, 5), std::invalid_argument);
    EXPECT_THROW(MultiStack(-1, 5), std::invalid_argument);
    EXPECT_THROW(MultiStack(2, 0), std::invalid_argument);
    EXPECT_THROW(MultiStack(2, -1), std::invalid_argument);
}

TEST(MultiStackTest, ChecksIndicesAndEmptyStacks) {
    MultiStack stacks(2, 4);
    EXPECT_FALSE(stacks.full());
    EXPECT_TRUE(stacks.empty(0));
    EXPECT_EQ(stacks.size(1), 0);
    EXPECT_THROW(stacks.push(-1, 1), std::out_of_range);
    EXPECT_THROW(stacks.pop(2), std::out_of_range);
    EXPECT_THROW(stacks.size(2), std::out_of_range);
    EXPECT_THROW(stacks.clear(-1), std::out_of_range);
    EXPECT_THROW(stacks.top(0), std::out_of_range);
    EXPECT_THROW(stacks.pop(1), std::out_of_range);
}

TEST(MultiStackTest, KeepsSeparateLifoOrders) {
    MultiStack stacks(2, 4);
    stacks.push(0, 10);
    stacks.push(1, 20);
    stacks.push(0, 30);
    EXPECT_EQ(stacks.top(0), 30);
    EXPECT_EQ(stacks.size(0), 2);
    EXPECT_EQ(stacks.size(1), 1);
    EXPECT_EQ(stacks.pop(0), 30);
    EXPECT_EQ(stacks.pop(1), 20);
    EXPECT_EQ(stacks.pop(0), 10);
    EXPECT_TRUE(stacks.empty(1));
}

TEST(MultiStackTest, OneStackMayUseAllCells) {
    MultiStack stacks(3, 2);
    stacks.push(2, 0);
    stacks.push(2, -1);
    EXPECT_TRUE(stacks.full());
    EXPECT_THROW(stacks.push(0, 42), std::overflow_error);
    EXPECT_TRUE(stacks.empty(0));
    EXPECT_EQ(stacks.pop(2), -1);
    EXPECT_FALSE(stacks.full());
    stacks.push(0, 42);
    EXPECT_TRUE(stacks.full());
    EXPECT_EQ(stacks.pop(2), 0);
    EXPECT_EQ(stacks.pop(0), 42);
}

TEST(MultiStackTest, ReusesSingleCellAcrossStacks) {
    MultiStack stacks(2, 1);
    for (int i = 0; i < 10; ++i) {
        stacks.push(i % 2, i);
        EXPECT_TRUE(stacks.full());
        EXPECT_EQ(stacks.pop(i % 2), i);
        EXPECT_FALSE(stacks.full());
    }
}

TEST(MultiStackTest, ClearAffectsOnlySelectedStackAndLeavesCopyIntact) {
    MultiStack stacks(2, 3);
    stacks.push(0, 1);
    stacks.push(1, 2);
    stacks.push(0, 3);
    MultiStack copy = stacks;
    stacks.clear(0);
    EXPECT_TRUE(stacks.empty(0));
    stacks.push(1, 4);
    stacks.push(1, 5);
    EXPECT_EQ(stacks.pop(1), 5);
    EXPECT_EQ(stacks.pop(1), 4);
    EXPECT_EQ(stacks.pop(1), 2);
    EXPECT_TRUE(copy.full());
    EXPECT_EQ(copy.pop(0), 3);
    EXPECT_EQ(copy.pop(0), 1);
}
