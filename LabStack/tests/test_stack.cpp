#include "TStack.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>

TEST(StackTest, StartsEmptyAndRejectsAccess) {
  TStack<int> stack;
  const auto& view = stack;
  EXPECT_TRUE(stack.empty());
  EXPECT_EQ(stack.size(), 0u);
  EXPECT_THROW(stack.pop(), std::out_of_range);
  EXPECT_THROW(stack.top(), std::out_of_range);
  EXPECT_THROW(view.top(), std::out_of_range);
}

TEST(StackTest, ReadsAndChangesTopBeforePoppingInReverseOrder) {
  TStack<int> stack;
  int first = 1;
  stack.push(first);
  stack.push(2);
  stack.push(3);
  const auto& view = stack;
  EXPECT_EQ(view.top(), 3);
  EXPECT_EQ(stack.size(), 3u);
  stack.top() = 4;
  EXPECT_EQ(stack.pop(), 4);
  EXPECT_EQ(stack.pop(), 2);
  EXPECT_EQ(stack.pop(), 1);
  EXPECT_TRUE(stack.empty());
}

TEST(StackTest, ClearKeepsCopyIntactAndStackReusable) {
  TStack<int> stack;
  stack.push(10);
  auto copy = stack;
  stack.clear();
  EXPECT_TRUE(stack.empty());
  stack.push(20);
  EXPECT_EQ(copy.pop(), 10);
  EXPECT_EQ(stack.pop(), 20);
}

TEST(StackTest, HoldsMoveOnlyValues) {
  TStack<std::unique_ptr<int>> stack;
  stack.push(std::make_unique<int>(42));
  auto value = stack.pop();
  ASSERT_NE(value, nullptr);
  EXPECT_EQ(*value, 42);
}

TEST(StackTest, SupportsPackedBoolElements) {
  TStack<bool> stack;
  stack.push(false);
  stack.top() = true;
  const auto& view = stack;
  EXPECT_TRUE(view.top());
  EXPECT_TRUE(stack.pop());
}
