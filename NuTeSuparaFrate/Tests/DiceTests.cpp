#include "pch.h"

#include "BoardConstants.h"
#include "Dice.h"

#include <gtest/gtest.h>

#include <set>

using namespace BoardConstants;

TEST(DiceTest, RollReturnsValueInValidRange)
{
    Dice dice;
    for (int i = 0; i < 100; ++i)
    {
        const int value = dice.Roll();
        EXPECT_GE(value, kMinDiceValue);
        EXPECT_LE(value, kMaxDiceValue);
    }
}

TEST(DiceTest, SeededDiceIsReproducible)
{
    Dice dice1(42);
    Dice dice2(42);
    for (int i = 0; i < 20; ++i)
    {
        EXPECT_EQ(dice1.Roll(), dice2.Roll());
    }
}

TEST(DiceTest, DiceProducesMultipleDistinctValues)
{
    Dice dice(123);
    std::set<int> values;
    for (int i = 0; i < 100; ++i)
    {
        values.insert(dice.Roll());
    }
    EXPECT_GE(values.size(), static_cast<std::size_t>(3));
}
