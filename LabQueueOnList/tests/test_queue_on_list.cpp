#include "QueueOnList.h"

#include <gtest/gtest.h>
#include <stdexcept>
#include <memory>

TEST(QueueOnListTest, StartsEmpty) {
    const QueueOnList<int> queue;
    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0u);
}

TEST(QueueOnListTest, ReturnsValuesInInsertionOrder) {
    QueueOnList<int> queue;
    queue.push(10);
    queue.push(-5);
    queue.push(10);

    EXPECT_FALSE(queue.empty());
    EXPECT_EQ(queue.size(), 3u);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.front(), 10);
    EXPECT_EQ(queue.size(), 3u);
    queue.pop();
    EXPECT_EQ(queue.front(), -5);
    queue.pop();
    EXPECT_EQ(queue.front(), 10);
    queue.pop();

    EXPECT_TRUE(queue.empty());
    EXPECT_EQ(queue.size(), 0u);
}

TEST(QueueOnListTest, ThrowsWhenAccessingEmptyQueue) {
    QueueOnList<int> queue;
    EXPECT_THROW(queue.front(), std::out_of_range);
    EXPECT_THROW(queue.pop(), std::out_of_range);
    EXPECT_TRUE(queue.empty());
}

TEST(QueueOnListTest, CanBeReusedAfterRemovingLastElement) {
    QueueOnList<int> queue;
    queue.push(1);
    queue.pop();
    queue.push(2);

    EXPECT_EQ(queue.size(), 1u);
    EXPECT_EQ(queue.front(), 2);
}

TEST(QueueOnListTest, PreservesOrderAcrossManyInsertionsAndRemovals) {
    QueueOnList<int> queue;
    for (int value = 0; value < 4; ++value) {
        queue.push(value);
    }
    queue.pop();
    queue.pop();

    for (int value = 4; value < 12; ++value) {
        queue.push(value);
    }
    EXPECT_EQ(queue.size(), 10u);

    for (int value = 2; value < 12; ++value) {
        ASSERT_FALSE(queue.empty());
        EXPECT_EQ(queue.front(), value);
        queue.pop();
    }
    EXPECT_TRUE(queue.empty());
}

TEST(QueueOnListTest, CopiesHaveIndependentNodes) {
    QueueOnList<int> original;
    original.push(1);
    original.push(2);

    QueueOnList<int> copy(original);
    copy.pop();
    copy.push(3);
    EXPECT_EQ(original.front(), 1);
    EXPECT_EQ(original.size(), 2u);
    EXPECT_EQ(copy.front(), 2);
    EXPECT_EQ(copy.size(), 2u);

    QueueOnList<int> assigned;
    assigned = original;
    original.pop();
    EXPECT_EQ(assigned.front(), 1);
    EXPECT_EQ(assigned.size(), 2u);
}

TEST(QueueOnListTest, CanChangeFrontAndReuseAfterClear) {
    QueueOnList<int> queue;
    queue.push(1);
    queue.push(2);
    queue.front() = 9;
    const auto& view = queue;
    EXPECT_EQ(view.front(), 9);
    queue.clear();
    EXPECT_TRUE(queue.empty());
    EXPECT_THROW(view.front(), std::out_of_range);
    queue.push(3);
    EXPECT_EQ(queue.front(), 3);
}

TEST(QueueOnListTest, SupportsMoveOnlyValues) {
    QueueOnList<std::unique_ptr<int>> queue;
    queue.push(std::make_unique<int>(42));
    ASSERT_NE(queue.front(), nullptr);
    EXPECT_EQ(*queue.front(), 42);
    queue.pop();
    EXPECT_TRUE(queue.empty());
}
