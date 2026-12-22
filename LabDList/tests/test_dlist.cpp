#include "DLinkedList.h"

#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

TEST(DLinkedListTest, EmptyListAndBothEnds) {
    DLinkedList<int> list;
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);
    EXPECT_EQ(list.begin(), list.end());

    list.push_back(2);
    list.push_front(1);
    list.push_back(3);
    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(*list.begin(), 1);
    EXPECT_EQ(*(list.begin() + 1), 2);
    EXPECT_EQ(*(list.end() - 1), 3);

    list.pop_front();
    list.pop_back();
    EXPECT_EQ(*list.begin(), 2);
    EXPECT_EQ(*(list.end() - 1), 2);
}

TEST(DLinkedListTest, InsertAndEraseRestoreBothLinks) {
    DLinkedList<int> list;
    auto last = list.insert(list.end(), 30);
    auto first = list.insert(list.begin(), 10);
    auto middle = list.insert(last, 20);
    EXPECT_EQ(*middle, 20);
    EXPECT_EQ(first + 1, middle);
    EXPECT_EQ(last - 1, middle);

    EXPECT_EQ(list.erase(middle), last);
    EXPECT_EQ(first + 1, last);
    EXPECT_EQ(last - 1, first);
    EXPECT_EQ(list.erase(last), list.end());
    EXPECT_EQ(list.size(), 1u);
    EXPECT_EQ(list.erase(first), list.end());
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

TEST(DLinkedListTest, CanReuseListAfterClearingAndRemovingLastNode) {
    DLinkedList<int> list;
    list.push_front(5);
    list.pop_back();
    list.push_back(6);
    list.pop_front();
    EXPECT_TRUE(list.empty());

    list.push_back(7);
    list.push_back(8);
    list.clear();
    list.clear();
    EXPECT_EQ(list.size(), 0u);
    EXPECT_EQ(list.begin(), list.end());
    list.push_front(9);
    EXPECT_EQ(*(list.end() - 1), 9);
}

TEST(DLinkedListTest, CopiesHaveIndependentNodes) {
    DLinkedList<int> original;
    original.push_back(1);
    original.push_back(2);
    DLinkedList<int> copy(original);
    *copy.begin() = 10;
    EXPECT_EQ(*original.begin(), 1);

    DLinkedList<int> assigned;
    assigned.push_back(0);
    assigned = original;
    assigned.pop_back();
    EXPECT_EQ(assigned.size(), 1u);
    EXPECT_EQ(original.size(), 2u);
    auto& alias = assigned;
    assigned = alias;
    EXPECT_EQ(*assigned.begin(), 1);
}

TEST(DLinkedListTest, MoveTransfersNodesAndEmptiesSource) {
    DLinkedList<std::unique_ptr<int>> original;
    original.push_back(std::make_unique<int>(42));
    DLinkedList<std::unique_ptr<int>> moved(std::move(original));
    EXPECT_TRUE(original.empty());
    EXPECT_EQ(**moved.begin(), 42);

    DLinkedList<std::unique_ptr<int>> assigned;
    assigned.push_front(std::make_unique<int>(10));
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(assigned.size(), 1u);
    EXPECT_EQ(**assigned.begin(), 42);
}

TEST(DListIteratorTest, DereferenceAndArrowModifyStoredValue) {
    DLinkedList<std::string> list;
    list.push_back("a");
    auto it = list.end();
    it = list.begin();
    EXPECT_NE(it, list.end());
    *it = "ab";
    it->push_back('c');
    EXPECT_EQ(*list.begin(), "abc");
}

TEST(DListIteratorTest, PrefixAndPostfixWorkInBothDirections) {
    DLinkedList<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    auto it = list.begin();
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*++it, 3);
    EXPECT_EQ(*it--, 3);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*--it, 1);
    EXPECT_EQ(*--list.end(), 3);
}

TEST(DListIteratorTest, OffsetsAndSignedDistance) {
    DLinkedList<int> list;
    for (int value : {1, 2, 3, 4}) {
        list.push_back(value);
    }

    auto it = list.begin();
    it += 2;
    EXPECT_EQ(*it, 3);
    EXPECT_EQ(*(it + 1), 4);
    it -= 1;
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*(it - 1), 1);
    EXPECT_EQ(*(it + (-1)), 1);
    EXPECT_EQ(*(it - (-1)), 3);
    EXPECT_EQ(it - it, 0);
    EXPECT_EQ(it - list.begin(), 1);
    EXPECT_EQ(it - list.end(), -3);
    EXPECT_EQ(list.end() - list.begin(), 4);
    EXPECT_EQ(list.begin() - list.end(), -4);
}

TEST(DListIteratorTest, RejectsInvalidStepsAndEmptyOperations) {
    DLinkedList<int> list;
    EXPECT_THROW(list.pop_front(), std::out_of_range);
    EXPECT_THROW(list.pop_back(), std::out_of_range);
    EXPECT_THROW(--list.end(), std::out_of_range);
    list.push_back(1);
    EXPECT_THROW(*list.end(), std::out_of_range);
    EXPECT_THROW(++list.end(), std::out_of_range);
    EXPECT_THROW(--list.begin(), std::out_of_range);
    EXPECT_THROW(list.begin() + 2, std::out_of_range);
    EXPECT_THROW(list.erase(list.end()), std::invalid_argument);
}

TEST(DListIteratorTest, RejectsIteratorsFromAnotherList) {
    DLinkedList<int> list;
    DLinkedList<int> other;
    other.push_back(7);
    EXPECT_NE(list.end(), other.end());
    EXPECT_THROW(list.end() - other.begin(), std::invalid_argument);
    EXPECT_THROW(list.insert(other.end(), 1), std::invalid_argument);
    EXPECT_THROW(list.insert(other.begin(), 1), std::invalid_argument);
    EXPECT_THROW(list.erase(other.begin()), std::invalid_argument);
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(*other.begin(), 7);
}

TEST(DListIteratorTest, RejectsUnboundPositionsWithoutChangingList) {
    DLinkedList<int> list;
    list.push_back(5);
    DLinkedList<int>::Iterator unbound;
    EXPECT_THROW(list.insert(unbound, 1), std::invalid_argument);
    EXPECT_THROW(list.erase(unbound), std::invalid_argument);
    EXPECT_EQ(list.size(), 1u);
    EXPECT_EQ(*list.begin(), 5);
}
