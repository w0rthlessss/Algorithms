
#include <string>
#include <utility>

#include <gtest/gtest.h>

#include "../headers/array.hpp"

// Constructors

TEST(ArrayTest, DefaultConstructor) {
    Array<int> array;

    EXPECT_EQ(array.size(), 0);
}

TEST(ArrayTest, CapacityConstructor) {
    Array<int> array(16);

    EXPECT_EQ(array.size(), 0);
}

TEST(ArrayTest, ZeroCapacity) {
    Array<int> array(0);

    array.insert(10);

    ASSERT_EQ(array.size(), 1);
    EXPECT_EQ(array[0], 10);
}

// Insertion

TEST(ArrayTest, InsertAtEnd) {
    Array<int> array;

    EXPECT_EQ(array.insert(10), 0);
    EXPECT_EQ(array.insert(20), 1);
    EXPECT_EQ(array.insert(30), 2);

    ASSERT_EQ(array.size(), 3);

    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array[1], 20);
    EXPECT_EQ(array[2], 30);
}

TEST(ArrayTest, InsertAtBeginning) {
    Array<int> array;

    array.insert(20);
    array.insert(30);

    EXPECT_EQ(array.insert(0, 10), 0);

    ASSERT_EQ(array.size(), 3);

    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array[1], 20);
    EXPECT_EQ(array[2], 30);
}

TEST(ArrayTest, InsertInMiddle) {
    Array<int> array;

    array.insert(10);
    array.insert(30);

    EXPECT_EQ(array.insert(1, 20), 1);

    ASSERT_EQ(array.size(), 3);

    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array[1], 20);
    EXPECT_EQ(array[2], 30);
}

TEST(ArrayTest, InsertAtExplicitEnd) {
    Array<int> array;

    array.insert(10);
    array.insert(20);

    EXPECT_EQ(array.insert(array.size(), 30), 2);

    ASSERT_EQ(array.size(), 3);
    EXPECT_EQ(array[2], 30);
}

// Buffer growth

TEST(ArrayTest, GrowWithIntegers) {
    Array<int> array(1);

    for (int i = 0; i < 100; ++i) {
        array.insert(i);
    }

    ASSERT_EQ(array.size(), 100);

    for (int i = 0; i < array.size(); ++i) {
        EXPECT_EQ(array[i], i);
    }
}

TEST(ArrayTest, GrowWithStrings) {
    Array<std::string> array(1);

    for (int i = 0; i < 26; ++i) {
        array.insert(
            std::string(100, static_cast<char>('a' + i))
        );
    }

    ASSERT_EQ(array.size(), 26);

    for (int i = 0; i < array.size(); ++i) {
        EXPECT_EQ(
            array[i],
            std::string(100, static_cast<char>('a' + i))
        );
    }
}

TEST(ArrayTest, InsertExistingElementWithGrowth) {
    Array<std::string> array(2);

    array.insert("first");
    array.insert("second");

    array.insert(0, array[1]);

    ASSERT_EQ(array.size(), 3);

    EXPECT_EQ(array[0], "second");
    EXPECT_EQ(array[1], "first");
    EXPECT_EQ(array[2], "second");
}

TEST(ArrayTest, InsertExistingElementWithoutGrowth) {
    Array<std::string> array(8);

    array.insert("first");
    array.insert("second");
    array.insert("third");

    array.insert(0, array[2]);

    ASSERT_EQ(array.size(), 4);

    EXPECT_EQ(array[0], "third");
    EXPECT_EQ(array[1], "first");
    EXPECT_EQ(array[2], "second");
    EXPECT_EQ(array[3], "third");
}

// Removal

TEST(ArrayTest, RemoveFirstElement) {
    Array<int> array;

    array.insert(10);
    array.insert(20);
    array.insert(30);

    array.remove(0);

    ASSERT_EQ(array.size(), 2);

    EXPECT_EQ(array[0], 20);
    EXPECT_EQ(array[1], 30);
}

TEST(ArrayTest, RemoveMiddleElement) {
    Array<int> array;

    array.insert(10);
    array.insert(20);
    array.insert(30);

    array.remove(1);

    ASSERT_EQ(array.size(), 2);

    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array[1], 30);
}

TEST(ArrayTest, RemoveLastElement) {
    Array<int> array;

    array.insert(10);
    array.insert(20);
    array.insert(30);

    array.remove(2);

    ASSERT_EQ(array.size(), 2);

    EXPECT_EQ(array[0], 10);
    EXPECT_EQ(array[1], 20);
}
