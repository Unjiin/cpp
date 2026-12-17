#include "StackOnList.h"

#include <gtest/gtest.h>

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

TEST(StackOnListTest, RemovesLastPushedItemFirst) {
    StackOnList<int> stack;
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.size(), 0u);

    stack.push(10);
    stack.push(20);
    stack.push(30);
    EXPECT_EQ(stack.size(), 3u);
    EXPECT_EQ(stack.top(), 30);

    stack.pop();
    EXPECT_EQ(stack.top(), 20);
    stack.pop();
    EXPECT_EQ(stack.top(), 10);
    stack.pop();
    EXPECT_TRUE(stack.empty());
    EXPECT_EQ(stack.size(), 0u);
}

TEST(StackOnListTest, RejectsAccessToEmptyStack) {
    const StackOnList<int> empty_stack;
    EXPECT_THROW(empty_stack.top(), std::out_of_range);

    StackOnList<int> stack;
    EXPECT_THROW(stack.pop(), std::out_of_range);
}

TEST(StackOnListTest, CanPushAgainAfterRemovingAllItems) {
    StackOnList<std::string> stack;
    stack.push("first");
    stack.pop();
    stack.push("second");
    EXPECT_EQ(stack.size(), 1u);
    EXPECT_EQ(stack.top(), "second");
}

TEST(StackOnListTest, CopyHasIndependentContents) {
    StackOnList<std::string> original;
    original.push("bottom");
    original.push("top");

    StackOnList<std::string> copy = original;
    copy.pop();
    EXPECT_EQ(original.top(), "top");
    EXPECT_EQ(copy.top(), "bottom");

    StackOnList<std::string> assigned;
    assigned = original;
    original.pop();
    EXPECT_EQ(assigned.top(), "top");
}

TEST(StackOnListTest, SupportsMoveOnlyValues) {
    StackOnList<std::unique_ptr<int>> stack;
    stack.push(std::make_unique<int>(42));
    ASSERT_EQ(stack.size(), 1u);
    ASSERT_NE(stack.top(), nullptr);
    EXPECT_EQ(*stack.top(), 42);
    stack.pop();
    EXPECT_TRUE(stack.empty());
}

TEST(StackOnListTest, CanChangeTopAndReuseAfterClear) {
    StackOnList<int> stack;
    stack.push(1);
    stack.push(2);
    stack.top() = 9;
    const auto& view = stack;
    EXPECT_EQ(view.top(), 9);
    stack.clear();
    EXPECT_TRUE(stack.empty());
    EXPECT_THROW(view.top(), std::out_of_range);
    stack.push(3);
    EXPECT_EQ(stack.top(), 3);
}
