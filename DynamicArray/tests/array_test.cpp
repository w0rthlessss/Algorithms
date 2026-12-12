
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

TEST(ArrayTest, RemoveSingleElement) {
    Array<int> array;

    array.insert(10);
    array.remove(0);

    EXPECT_EQ(array.size(), 0);
}

TEST(ArrayTest, RemoveString) {
    Array<std::string> array;

    array.insert(std::string(100, 'a'));
    array.insert(std::string(100, 'b'));
    array.insert(std::string(100, 'c'));

    array.remove(1);

    ASSERT_EQ(array.size(), 2);

    EXPECT_EQ(array[0], std::string(100, 'a'));
    EXPECT_EQ(array[1], std::string(100, 'c'));
}

TEST(ArrayTest, InsertAfterRemoval) {
    Array<std::string> array(2);

    array.insert("first");
    array.insert("second");

    array.remove(0);
    array.insert("third");

    ASSERT_EQ(array.size(), 2);

    EXPECT_EQ(array[0], "second");
    EXPECT_EQ(array[1], "third");
}

// Element access

TEST(ArrayTest, ModifyElement) {
    Array<int> array;

    array.insert(10);

    array[0] = 100;

    EXPECT_EQ(array[0], 100);
}

TEST(ArrayTest, ConstElementAccess) {
    Array<int> array;

    array.insert(10);

    const Array<int>& const_array = array;

    EXPECT_EQ(const_array[0], 10);
    EXPECT_EQ(const_array.size(), 1);
}

// Copying

TEST(ArrayTest, CopyConstructor) {
    Array<std::string> original;

    original.insert("first");
    original.insert("second");

    Array<std::string> copy(original);

    ASSERT_EQ(copy.size(), original.size());

    EXPECT_EQ(copy[0], original[0]);
    EXPECT_EQ(copy[1], original[1]);

    copy[0] = "modified";

    EXPECT_EQ(original[0], "first");
    EXPECT_EQ(copy[0], "modified");
}

TEST(ArrayTest, CopyAssignment) {
    Array<std::string> original;

    original.insert("first");
    original.insert("second");

    Array<std::string> copy;
    copy.insert("old value");

    copy = original;

    ASSERT_EQ(copy.size(), original.size());

    EXPECT_EQ(copy[0], "first");
    EXPECT_EQ(copy[1], "second");

    copy[0] = "modified";

    EXPECT_EQ(original[0], "first");
}

TEST(ArrayTest, SelfAssignment) {
    Array<std::string> array;

    array.insert("first");
    array.insert("second");

    array = array;

    ASSERT_EQ(array.size(), 2);

    EXPECT_EQ(array[0], "first");
    EXPECT_EQ(array[1], "second");
}

// Moving

TEST(ArrayTest, MoveConstructor) {
    Array<std::string> original;

    original.insert("first");
    original.insert("second");

    const std::string* old_address = &original[0];

    Array<std::string> moved(std::move(original));

    EXPECT_EQ(original.size(), 0);

    ASSERT_EQ(moved.size(), 2);

    EXPECT_EQ(moved[0], "first");
    EXPECT_EQ(moved[1], "second");

    EXPECT_EQ(&moved[0], old_address);
}

TEST(ArrayTest, MoveAssignment) {
    Array<std::string> original;

    original.insert("first");
    original.insert("second");

    Array<std::string> moved;
    moved.insert("old value");

    const std::string* old_address = &original[0];

    moved = std::move(original);

    EXPECT_EQ(original.size(), 0);

    ASSERT_EQ(moved.size(), 2);

    EXPECT_EQ(moved[0], "first");
    EXPECT_EQ(moved[1], "second");

    EXPECT_EQ(&moved[0], old_address);
}

TEST(ArrayTest, ReuseMovedFromArray) {
    Array<std::string> original;

    original.insert("first");

    Array<std::string> moved(std::move(original));

    original.insert("new value");

    ASSERT_EQ(original.size(), 1);
    EXPECT_EQ(original[0], "new value");

    ASSERT_EQ(moved.size(), 1);
    EXPECT_EQ(moved[0], "first");
}
