#include "pch.h"

#include "MockDice.h"

#include <gtest/gtest.h>

#include <stdexcept>

TEST(MockDiceTest, ReturnsEnqueuedValues)
{
    MockDice dice;
    dice.EnqueueAll({ 3, 6, 1, 4 });

    EXPECT_EQ(dice.Roll(), 3);
    EXPECT_EQ(dice.Roll(), 6);
    EXPECT_EQ(dice.Roll(), 1);
    EXPECT_EQ(dice.Roll(), 4);
}

TEST(MockDiceTest, ThrowsWhenQueueIsEmpty)
{
    MockDice dice;
    EXPECT_THROW(dice.Roll(), std::logic_error);
}

TEST(MockDiceTest, CountsRolls)
{
    MockDice dice;
    dice.EnqueueAll({ 1, 2, 3 });

    EXPECT_EQ(dice.GetRollCount(), 0);
    dice.Roll();
    dice.Roll();
    EXPECT_EQ(dice.GetRollCount(), 2);
}

TEST(MockDiceTest, IsEmptyReflectsQueue)
{
    MockDice dice;
    EXPECT_TRUE(dice.IsEmpty());

    dice.Enqueue(5);
    EXPECT_FALSE(dice.IsEmpty());

    dice.Roll();
    EXPECT_TRUE(dice.IsEmpty());
}
