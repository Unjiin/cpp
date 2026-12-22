#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "List.h"

TEST(ListTest, EmptyList) {
    List<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.size(), 0u);
    EXPECT_EQ(list.begin(), list.end());
    EXPECT_THROW(list.front(), std::out_of_range);
    EXPECT_THROW(list.back(), std::out_of_range);
    EXPECT_THROW(list.pop_front(), std::out_of_range);
}

TEST(ListTest, InsertRemoveAndClear) {
    List<int> list;
    list.push_back(2);
    list.push_front(1);
    list.push_back(3);

    EXPECT_EQ(list.size(), 3u);
    EXPECT_EQ(list.front(), 1);
    EXPECT_EQ(list.back(), 3);

    list.pop_front();
    EXPECT_EQ(list.front(), 2);
    list.pop_front();
    list.pop_front();
    EXPECT_TRUE(list.empty());

    list.push_back(4);
    EXPECT_EQ(list.front(), 4);
    EXPECT_EQ(list.back(), 4);
    list.clear();
    EXPECT_TRUE(list.empty());
    EXPECT_EQ(list.begin(), list.end());
}

TEST(ListTest, IteratorOperators) {
    List<int> list{1, 2, 3};
    auto it = list.begin();
    auto copy = it;

    EXPECT_EQ(it, copy);
    EXPECT_EQ(*it++, 1);
    EXPECT_EQ(*it, 2);
    EXPECT_EQ(*(++it), 3);
    EXPECT_NE(it, list.end());
    EXPECT_EQ(it + 1, list.end());
    EXPECT_EQ(list.begin() + 2, it);

    it = list.begin();
    it += 2;
    EXPECT_EQ(*it, 3);
    ++it;
    EXPECT_EQ(it, list.end());
    EXPECT_THROW(it += 1, std::out_of_range);
}

TEST(ListTest, IteratorCanChangeElements) {
    List<int> list{1, 2, 3};
    *list.begin() = 10;

    std::vector<int> values;
    for (int& value : list) {
        value *= 2;
        values.push_back(value);
    }

    EXPECT_EQ(values, (std::vector<int>{20, 4, 6}));
    EXPECT_EQ(list.front(), 20);
    EXPECT_EQ(list.back(), 6);
}

TEST(ListTest, CopyAndMove) {
    List<std::string> original{"one", "two"};
    List<std::string> copied(original);
    copied.front() = "changed";
    EXPECT_EQ(original.front(), "one");
    EXPECT_EQ(copied.front(), "changed");

    List<std::string> assigned;
    assigned = original;
    EXPECT_EQ(assigned.size(), 2u);
    EXPECT_EQ(assigned.back(), "two");

    List<std::string> moved(std::move(assigned));
    EXPECT_TRUE(assigned.empty());
    EXPECT_EQ(moved.size(), 2u);
    assigned = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(assigned.back(), "two");
}

TEST(ListTest, ConstAccess) {
    const List<std::string> list{"one", "two"};
    EXPECT_EQ(list.front(), "one");
    EXPECT_EQ(list.back(), "two");
    EXPECT_EQ(list.size(), 2u);
}

TEST(ListTest, ConstIteratorReadsValuesWithoutAllowingWrites) {
    const List<std::string> words{"red", "green", "blue"};
    auto it = words.begin();
    static_assert(std::is_same_v<decltype(*it), const std::string&>);
    static_assert(std::is_same_v<decltype(it.operator->()), const std::string*>);

    std::string result;
    for (const auto& word : words) {
        result += word;
    }
    EXPECT_EQ(result, "redgreenblue");
    EXPECT_EQ((it + 1)->size(), 5u);
    EXPECT_EQ(*it++, "red");
    it += 2;
    EXPECT_EQ(it, words.end());
    EXPECT_THROW(*it, std::out_of_range);
    EXPECT_THROW(++it, std::out_of_range);
}

TEST(ListTest, ConstViewOfEmptyListHasNoElements) {
    const List<int> empty;
    EXPECT_EQ(empty.begin(), empty.end());
    EXPECT_THROW(empty.begin() + 1, std::out_of_range);
}

TEST(ListTest, IteratorChecksEndAndSupportsArrow) {
    List<std::string> words{"red", "green"};
    auto it = words.begin();
    EXPECT_EQ(it->size(), 3u);
    EXPECT_EQ((it + 1)->size(), 5u);
    EXPECT_EQ(*it, "red");
    EXPECT_THROW(*words.end(), std::out_of_range);
    EXPECT_THROW(++words.end(), std::out_of_range);
    EXPECT_THROW(it + 3, std::out_of_range);
}

TEST(ListTest, RemovingOnlyNodeResetsBothEnds) {
    List<int> list;
    list.push_front(1);
    EXPECT_EQ(list.back(), 1);
    list.pop_front();
    list.push_back(2);
    list.push_front(3);
    EXPECT_EQ(list.front(), 3);
    EXPECT_EQ(list.back(), 2);
    list.clear();
    const auto& view = list;
    EXPECT_THROW(view.front(), std::out_of_range);
    EXPECT_THROW(view.back(), std::out_of_range);
}

TEST(ListTest, ClearReleasesEveryNode) {
    auto number = std::make_shared<int>(42);
    List<std::shared_ptr<int>> list;
    list.push_front(number);
    list.push_back(number);
    EXPECT_EQ(number.use_count(), 3);
    list.clear();
    EXPECT_EQ(number.use_count(), 1);
}
