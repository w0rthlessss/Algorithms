
#include <string>
#include <type_traits>

#include <gtest/gtest.h>

#include "../headers/array.hpp"

TEST(ArrayIteratorTest, ForwardIteration) {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i);
    }

    int expected = 0;

    for (auto it = array.iterator(); it.hasNext(); it.next()) {
        ASSERT_LT(expected, array.size());
        EXPECT_EQ(it.get(), expected);

        ++expected;
    }

    EXPECT_EQ(expected, array.size());
}

TEST(ArrayIteratorTest, ReverseIteration) {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i);
    }

    int expected = array.size() - 1;

    for (auto it = array.reverseIterator();
         it.hasNext(); it.next()) {
        ASSERT_GE(expected, 0);
        EXPECT_EQ(it.get(), expected);

        --expected;
    }

    EXPECT_EQ(expected, -1);
}

TEST(ArrayIteratorTest, SetValue) {
    Array<int> array;

    array.insert(10);

    auto it = array.iterator();

    it.set(20);

    EXPECT_EQ(array[0], 20);
    EXPECT_EQ(it.get(), 20);
}

TEST(ArrayIteratorTest, ModifyAllElements) {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i);
    }

    for (auto it = array.iterator(); it.hasNext(); it.next()) {
        it.set(it.get() * 2);
    }

    for (int i = 0; i < array.size(); ++i) {
        EXPECT_EQ(array[i], i * 2);
    }
}

TEST(ArrayIteratorTest, ModifyInReverseOrder) {
    Array<int> array;

    array.insert(10);
    array.insert(20);
    array.insert(30);

    int value = 1;

    for (auto it = array.reverseIterator();
         it.hasNext(); it.next()) {
        it.set(value);
        ++value;
    }

    EXPECT_EQ(array[0], 3);
    EXPECT_EQ(array[1], 2);
    EXPECT_EQ(array[2], 1);
}

TEST(ArrayIteratorTest, ConstForwardIteration) {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i);
    }

    const Array<int>& const_array = array;

    auto it = const_array.iterator();

    static_assert(
        std::is_same_v<decltype(it), Array<int>::ConstIterator>
    );

    int expected = 0;

    for (; it.hasNext(); it.next()) {
        ASSERT_LT(expected, const_array.size());
        EXPECT_EQ(it.get(), expected);

        ++expected;
    }

    EXPECT_EQ(expected, const_array.size());
}

TEST(ArrayIteratorTest, ConstReverseIteration) {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i);
    }

    const Array<int>& const_array = array;

    auto it = const_array.reverseIterator();

    static_assert(
        std::is_same_v<decltype(it), Array<int>::ConstIterator>
    );

    int expected = const_array.size() - 1;

    for (; it.hasNext(); it.next()) {
        ASSERT_GE(expected, 0);
        EXPECT_EQ(it.get(), expected);

        --expected;
    }

    EXPECT_EQ(expected, -1);
}

TEST(ArrayIteratorTest, EmptyArray) {
    Array<int> array;

    EXPECT_FALSE(array.iterator().hasNext());
    EXPECT_FALSE(array.reverseIterator().hasNext());
}

TEST(ArrayIteratorTest, EmptyConstArray) {
    const Array<int> array;

    EXPECT_FALSE(array.iterator().hasNext());
    EXPECT_FALSE(array.reverseIterator().hasNext());
}

TEST(ArrayIteratorTest, SingleElementForward) {
    Array<int> array;

    array.insert(10);

    auto it = array.iterator();

    ASSERT_TRUE(it.hasNext());
    EXPECT_EQ(it.get(), 10);

    it.next();

    EXPECT_FALSE(it.hasNext());
}

TEST(ArrayIteratorTest, SingleElementReverse) {
    Array<int> array;

    array.insert(10);

    auto it = array.reverseIterator();

    ASSERT_TRUE(it.hasNext());
    EXPECT_EQ(it.get(), 10);

    it.next();

    EXPECT_FALSE(it.hasNext());
}

TEST(ArrayIteratorTest, StringIterator) {
    Array<std::string> array;

    array.insert("first");
    array.insert("second");

    auto it = array.iterator();

    ASSERT_TRUE(it.hasNext());
    EXPECT_EQ(it.get(), "first");

    it.set("modified");

    EXPECT_EQ(array[0], "modified");

    it.next();

    ASSERT_TRUE(it.hasNext());
    EXPECT_EQ(it.get(), "second");

    it.next();

    EXPECT_FALSE(it.hasNext());
}

TEST(ArrayIteratorTest, Dereference) {
    Array<int> array;
    array.insert(10);

    auto it = array.iterator();

    EXPECT_EQ(*it, 10);

    *it = 20;

    EXPECT_EQ(array[0], 20);
}

TEST(ArrayIteratorTest, PrefixIncrement) {
    Array<int> array;
    array.insert(10);
    array.insert(20);

    auto it = array.iterator();

    EXPECT_EQ(*(++it), 20);
    EXPECT_EQ(*it, 20);
}

TEST(ArrayIteratorTest, PostfixIncrement) {
    Array<int> array;
    array.insert(10);
    array.insert(20);

    auto it = array.iterator();

    EXPECT_EQ(*(it++), 10);
    EXPECT_EQ(*it, 20);
}

TEST(ArrayIteratorTest, ConstDereference) {
    Array<int> array;
    array.insert(10);

    const auto& const_array = array;

    auto it = const_array.iterator();

    static_assert(
        std::is_same_v<decltype(*it), const int&>
    );

    EXPECT_EQ(*it, 10);
}

TEST(ArrayIteratorTest, ReverseOperatorIteration) {
    Array<int> array;

    for (int i = 0; i < 10; ++i) {
        array.insert(i);
    }

    int expected = 9;

    for (auto it = array.reverseIterator(); it.hasNext(); ++it) {
        ASSERT_GE(expected, 0);
        EXPECT_EQ(*it, expected--);
    }

    EXPECT_EQ(expected, -1);
}
