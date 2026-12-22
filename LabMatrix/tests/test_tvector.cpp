#include <gtest/gtest.h>

#include "labmatrix/TVector.h"

#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

TEST(TMemDataTest, CalculatesCapacityByBlocks) {
    EXPECT_EQ(calculate_capacity(0), 15);
    EXPECT_EQ(calculate_capacity(14), 15);
    EXPECT_EQ(calculate_capacity(15), 30);
}

TEST(TMemDataTest, RejectsCapacityOverflow) {
    const auto maximum = std::numeric_limits<std::size_t>::max();
    EXPECT_THROW(static_cast<void>(calculate_capacity(maximum)), std::length_error);
}

TEST(TMemDataTest, ChecksArrayAndResetsStorage) {
    EXPECT_THROW((TMemData<int>(nullptr, 2)), std::invalid_argument);
    const int values[] = {4, 5};
    TMemData<int> data(values, 2);
    data.get_data_changeable()[0] = 9;
    EXPECT_EQ(data.get_data_const()[0], 9);
    EXPECT_EQ(values[0], 4);
    EXPECT_THROW(data.set_size(data.get_capacity() + 1), std::invalid_argument);
    data.clear_memory();
    EXPECT_TRUE(data.is_empty());
    EXPECT_EQ(data.get_capacity(), MEM_STEP);
}

TEST(TVectorTest, CreatesFromInitializerList) {
    const TVector<int> vector{1, 2, 3};

    EXPECT_EQ(vector.get_size(), 3);
    EXPECT_EQ(vector.get_capacity(), 15);
    EXPECT_EQ(vector[0], 1);
    EXPECT_EQ(vector[2], 3);
}

TEST(TVectorTest, SupportsPushInsertAndErase) {
    TVector<int> vector{2, 4};

    vector.push_front(1);
    vector.insert(3, 2);
    vector.push_back(5);
    vector.erase(1);

    EXPECT_EQ(vector, (TVector<int>{1, 3, 4, 5}));
}

TEST(TVectorTest, IncreasesCapacityWhenFull) {
    TVector<int> vector;
    for (int value = 0; value < 16; ++value) {
        vector.push_back(value);
    }

    EXPECT_EQ(vector.get_size(), 16);
    EXPECT_EQ(vector.get_capacity(), 30);
}

TEST(TVectorTest, ThrowsForInvalidAccess) {
    TVector<int> vector;

    EXPECT_THROW(static_cast<void>(vector.get_front()), std::logic_error);
    EXPECT_THROW(vector.pop_back(), std::logic_error);
    EXPECT_THROW(static_cast<void>(vector.at(0)), std::out_of_range);
    EXPECT_THROW(static_cast<void>(vector[0]), std::out_of_range);
    EXPECT_THROW(vector.insert(1, 1), std::out_of_range);
    vector.push_back(1);
    EXPECT_THROW(vector.erase(1), std::out_of_range);
}

TEST(TVectorTest, InsertsOwnElementsBeforeShiftingOrReallocating) {
    TVector<std::string> words{"a", "b", "c"};
    words.insert(words[1], 0);
    EXPECT_EQ(words, (TVector<std::string>{"b", "a", "b", "c"}));
    words.shrink_to_fit();
    words.push_back(words[1]);
    EXPECT_EQ(words.get_back(), "a");
}

TEST(TVectorTest, CanReuseSourceAfterMove) {
    TVector<int> source{3, 5};
    TVector<int> target(std::move(source));
    ASSERT_TRUE(source.is_empty());
    source.push_back(9);
    EXPECT_EQ(source.get_front(), 9);
    source = std::move(target);
    EXPECT_EQ(source, (TVector<int>{3, 5}));
    ASSERT_TRUE(target.is_empty());
    target.push_back(1);
    EXPECT_EQ(target.get_back(), 1);
}

TEST(TVectorTest, UpdatesBothEndsAndReusesReservedStorage) {
    TVector<int> values{1, 2, 3};
    values.front_ref() = 4;
    values.back_ref() = 5;
    EXPECT_EQ(values, (TVector<int>{4, 2, 5}));
    values.pop_front();
    EXPECT_EQ(values.get_front(), 2);
    const auto capacity = values.get_capacity();
    values.clear();
    EXPECT_TRUE(values.is_empty());
    EXPECT_EQ(values.get_capacity(), capacity);
}

TEST(TVectorTest, ReadsAndWritesStream) {
    TVector<int> vector;
    std::istringstream input("3 10 20 30");
    input >> vector;

    std::ostringstream output;
    output << vector;

    EXPECT_EQ(output.str(), "{ 10, 20, 30 }");
}

TEST(TVectorTest, InvalidInputKeepsOldValues) {
    TVector<int> vector{7, 8};
    std::istringstream negative("-1");
    EXPECT_THROW(negative >> vector, std::invalid_argument);
    std::istringstream incomplete("3 10 20");
    EXPECT_THROW(incomplete >> vector, std::invalid_argument);
    EXPECT_EQ(vector, (TVector<int>{7, 8}));
}

TEST(TVectorTest, SizeMustBeASeparateInteger) {
    TVector<double> vector{7.0};
    std::istringstream fractional("1.5 2");
    EXPECT_FALSE(fractional >> vector);
    EXPECT_EQ(vector, (TVector<double>{7.0}));

    std::istringstream valid("1\t.5 0");
    ASSERT_TRUE(valid >> vector);
    EXPECT_EQ(vector, (TVector<double>{0.5}));
    ASSERT_TRUE(valid >> vector);
    EXPECT_TRUE(vector.is_empty());
}

TEST(TVectorTest, CopiesIndependently) {
    TVector<int> original{1, 2, 3};
    TVector<int> copy = original;
    copy[0] = 99;

    EXPECT_EQ(original[0], 1);
    EXPECT_EQ(copy[0], 99);
}

TEST(TVectorTest, ShrinksCapacityAndKeepsElements) {
    TVector<int> vector;
    for (int value = 0; value < 16; ++value) {
        vector.push_back(value);
    }
    for (int i = 0; i < 6; ++i) {
        vector.pop_back();
    }

    ASSERT_EQ(vector.get_capacity(), 30);
    vector.shrink_to_fit();

    EXPECT_EQ(vector.get_size(), 10);
    EXPECT_EQ(vector.get_capacity(), 10);
    for (int value = 0; value < 10; ++value) {
        EXPECT_EQ(vector[value], value);
    }
}

TEST(TVectorTest, ShrinksEmptyVectorToZeroCapacity) {
    TVector<int> vector;

    vector.shrink_to_fit();

    EXPECT_EQ(vector.get_size(), 0);
    EXPECT_EQ(vector.get_capacity(), 0);
    vector.push_back(42);
    EXPECT_EQ(vector[0], 42);
}
