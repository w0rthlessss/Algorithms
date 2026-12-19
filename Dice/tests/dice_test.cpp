#include "dice.hpp"
#include "rng.hpp"

#include <gtest/gtest.h>

#include <limits.h>

TEST(DiceTest, EmptySpecificationReturnsZero)
{
    const DiceSpecification specification = {0, 0};
    int result = -1;
    EXPECT_EQ(DiceRoll(&specification, &result), DICE_OK);
    EXPECT_EQ(result, 0);
}

TEST(DiceTest, OneDieStaysWithinItsRange)
{
    RNG::Seed(42);
    const DiceGroup group = {1, 6, 0};
    const DiceSpecification specification = {&group, 1};

    for (int i = 0; i < 1000; ++i) {
        int result = 0;
        ASSERT_EQ(DiceRoll(&specification, &result), DICE_OK);
        EXPECT_GE(result, 1);
        EXPECT_LE(result, 6);
    }
}

TEST(DiceTest, MixedDiceAndModifiersStayWithinExpectedBounds)
{
    RNG::Seed(7);
    const DiceGroup groups[] = {{2, 6, 2}, {3, 10, -1}};
    const DiceSpecification specification = {groups, 2};

    for (int i = 0; i < 1000; ++i) {
        int result = 0;
        ASSERT_EQ(DiceRoll(&specification, &result), DICE_OK);
        EXPECT_GE(result, 4);
        EXPECT_LE(result, 43);
    }
}

TEST(DiceTest, ModifierIsAddedOncePerGroup)
{
    RNG::Seed(11);
    const DiceGroup group = {3, 1, 5};
    const DiceSpecification specification = {&group, 1};
    int result = 0;
    EXPECT_EQ(DiceRoll(&specification, &result), DICE_OK);
    EXPECT_EQ(result, 8);
}

TEST(DiceTest, InvalidSpecificationIsRejected)
{
    const DiceGroup zeroCount = {0, 6, 0};
    const DiceGroup zeroSides = {1, 0, 0};
    const DiceGroup negativeCount = {-1, 6, 0};
    const DiceSpecification invalidCount = {&zeroCount, 1};
    const DiceSpecification invalidSides = {&zeroSides, 1};
    const DiceSpecification invalidNegativeCount = {&negativeCount, 1};
    const DiceSpecification missingGroups = {0, 1};
    int result = 123;

    EXPECT_EQ(DiceRoll(0, &result), DICE_INVALID_ARGUMENT);
    EXPECT_EQ(DiceRoll(&invalidCount, &result), DICE_INVALID_ARGUMENT);
    EXPECT_EQ(DiceRoll(&invalidSides, &result), DICE_INVALID_ARGUMENT);
    EXPECT_EQ(DiceRoll(&invalidNegativeCount, &result), DICE_INVALID_ARGUMENT);
    EXPECT_EQ(DiceRoll(&missingGroups, &result), DICE_INVALID_ARGUMENT);
    EXPECT_EQ(DiceRoll(&invalidCount, 0), DICE_INVALID_ARGUMENT);
}

TEST(DiceTest, ImpossibleIntResultIsRejected)
{
    const DiceGroup tooLargeModifier = {1, 2, INT_MAX};
    const DiceGroup tooManyDice = {INT_MAX, INT_MAX, 0};
    const DiceSpecification first = {&tooLargeModifier, 1};
    const DiceSpecification second = {&tooManyDice, 1};
    int result = 0;
    EXPECT_EQ(DiceRoll(&first, &result), DICE_RESULT_OVERFLOW);
    EXPECT_EQ(DiceRoll(&second, &result), DICE_RESULT_OVERFLOW);
}

TEST(DiceTest, ReseedingProducesSameSequence)
{
    const DiceGroup group = {4, 10, 3};
    const DiceSpecification specification = {&group, 1};
    int firstResults[100] = {};
    RNG::Seed(1234);
    for (int i = 0; i < 100; ++i)
        ASSERT_EQ(DiceRoll(&specification, &firstResults[i]), DICE_OK);

    RNG::Seed(1234);
    for (int i = 0; i < 100; ++i) {
        int result = 0;
        ASSERT_EQ(DiceRoll(&specification, &result), DICE_OK);
        EXPECT_EQ(result, firstResults[i]);
    }
}

TEST(DiceTest, TwoDiceHaveTriangularDistribution)
{
    RNG::Seed(9);
    long frequencies[13] = {};
    const DiceGroup group = {2, 6, 0};
    const DiceSpecification specification = {&group, 1};
    const int trials = 60000;

    for (int i = 0; i < trials; ++i) {
        int result = 0;
        ASSERT_EQ(DiceRoll(&specification, &result), DICE_OK);
        ++frequencies[result];
    }

    EXPECT_NEAR((double)frequencies[7] / frequencies[2], 6.0, 0.9);
}

TEST(DiceTest, ThreeDiceAreMoreConcentratedNearTheirMean)
{
    RNG::Seed(19);
    long frequencies[19] = {};
    const DiceGroup group = {3, 6, 0};
    const DiceSpecification specification = {&group, 1};
    const int trials = 60000;

    for (int i = 0; i < trials; ++i) {
        int result = 0;
        ASSERT_EQ(DiceRoll(&specification, &result), DICE_OK);
        ++frequencies[result];
    }

    EXPECT_GT(frequencies[10], frequencies[3] * 10);
    EXPECT_GT(frequencies[10], frequencies[18] * 10);
}

TEST(DiceTest, NegativeMinimumSumOverflowIsRejected)
{
    const DiceGroup groups[] = {{1, 1, INT_MIN}, {1, 1, INT_MIN}};
    const DiceSpecification specification = {groups, 2};
    int result = 0;
    EXPECT_EQ(DiceRoll(&specification, &result), DICE_RESULT_OVERFLOW);
}

TEST(DiceTest, ResultIsUnchangedOnError)
{
    const DiceGroup group = {0, 6, 0};
    const DiceSpecification specification = {&group, 1};
    int result = 99;
    EXPECT_EQ(DiceRoll(&specification, &result), DICE_INVALID_ARGUMENT);
    EXPECT_EQ(result, 99);
}
