#include "TQueue.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

TEST(QueueTest, StartsEmptyAndRejectsAccess) {
  TQueue<int> queue;
  const auto& view = queue;
  EXPECT_TRUE(queue.empty());
  EXPECT_EQ(queue.size(), 0u);
  EXPECT_THROW(queue.pop(), std::out_of_range);
  EXPECT_THROW(queue.front(), std::out_of_range);
  EXPECT_THROW(view.front(), std::out_of_range);
}

TEST(QueueTest, ExpandsBufferAfterWrappingAround) {
  TQueue<int> queue;
  for (int value = 0; value < 4; ++value) {
    queue.push(value);
  }
  EXPECT_EQ(queue.pop(), 0);
  EXPECT_EQ(queue.pop(), 1);
  queue.push(4);
  queue.push(5);
  queue.push(6);
  const auto& view = queue;
  EXPECT_EQ(view.front(), 2);
  EXPECT_EQ(queue.size(), 5u);
  for (int value = 2; value <= 6; ++value) {
    EXPECT_EQ(queue.pop(), value);
  }
  EXPECT_TRUE(queue.empty());
}

TEST(QueueTest, CopiesFrontBeforeBufferExpansion) {
  TQueue<std::string> queue;
  for (const char* word : {"first", "second", "third", "fourth"}) {
    queue.push(word);
  }
  queue.push(queue.front());
  queue.front() = "changed";
  EXPECT_EQ(queue.pop(), "changed");
  EXPECT_EQ(queue.pop(), "second");
  EXPECT_EQ(queue.pop(), "third");
  EXPECT_EQ(queue.pop(), "fourth");
  EXPECT_EQ(queue.pop(), "first");
}

TEST(QueueTest, ClearsWrappedBufferWithoutChangingCopy) {
  TQueue<int> queue;
  for (int i = 0; i < 4; ++i) {
    queue.push(i);
  }
  queue.pop();
  queue.push(4);
  auto copy = queue;
  TQueue<int> assigned;
  assigned = queue;
  queue.clear();
  EXPECT_TRUE(queue.empty());
  queue.push(10);
  EXPECT_EQ(queue.pop(), 10);
  for (int i = 1; i <= 4; ++i) {
    EXPECT_EQ(copy.pop(), i);
    EXPECT_EQ(assigned.pop(), i);
  }
}

TEST(QueueTest, ReusesSourceAfterMoveConstructionAndAssignment) {
  TQueue<int> source;
  source.push(1);
  source.push(2);
  source.pop();
  TQueue<int> moved(std::move(source));
  EXPECT_TRUE(source.empty());
  source.push(3);
  EXPECT_EQ(source.pop(), 3);
  source = std::move(moved);
  EXPECT_EQ(source.pop(), 2);
  EXPECT_TRUE(moved.empty());
  moved.push(4);
  EXPECT_EQ(moved.pop(), 4);
}

TEST(QueueTest, ExpandsBufferWithMoveOnlyElements) {
  TQueue<std::unique_ptr<int>> queue;
  for (int i = 0; i < 10; ++i) {
    queue.push(std::make_unique<int>(i));
  }
  for (int i = 0; i < 10; ++i) {
    auto item = queue.pop();
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(*item, i);
  }
}
