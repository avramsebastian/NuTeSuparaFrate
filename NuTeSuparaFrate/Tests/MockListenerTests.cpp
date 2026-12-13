#include "pch.h"

#include "MockListener.h"

#include <gtest/gtest.h>

TEST(MockListenerTest, StartsWithZeroCounts)
{
    MockListener listener;

    EXPECT_EQ(listener.GetEventCount(), 0);
    EXPECT_EQ(listener.GetDiceRolledCount(), 0);
    EXPECT_EQ(listener.GetPieceMovedCount(), 0);
    EXPECT_EQ(listener.GetPieceCapturedCount(), 0);
    EXPECT_EQ(listener.GetTurnChangedCount(), 0);
    EXPECT_EQ(listener.GetGameOverCount(), 0);
}

TEST(MockListenerTest, RecordsDiceRolledEvent)
{
    MockListener listener;

    listener.OnDiceRolled(EColor::Blue, 4);

    ASSERT_EQ(listener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEvents()[0].type, "DiceRolled");
    EXPECT_EQ(listener.GetEvents()[0].color, EColor::Blue);
    EXPECT_EQ(listener.GetEvents()[0].intValue, 4);
    EXPECT_EQ(listener.GetDiceRolledCount(), 1);
}

TEST(MockListenerTest, RecordsPieceMovedEvent)
{
    MockListener listener;

    listener.OnPieceMoved({ EColor::Red, 2 }, 15);

    ASSERT_EQ(listener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEvents()[0].type, "PieceMoved");
    EXPECT_EQ(listener.GetEvents()[0].pieceId, (PieceId{ EColor::Red, 2 }));
    EXPECT_EQ(listener.GetEvents()[0].intValue, 15);
}

TEST(MockListenerTest, RecordsPieceCapturedEvent)
{
    MockListener listener;

    listener.OnPieceCaptured({ EColor::Green, 1 });

    ASSERT_EQ(listener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEvents()[0].type, "PieceCaptured");
    EXPECT_EQ(listener.GetEvents()[0].pieceId, (PieceId{ EColor::Green, 1 }));
}

TEST(MockListenerTest, RecordsTurnChangedEvent)
{
    MockListener listener;

    listener.OnTurnChanged(EColor::Yellow);

    ASSERT_EQ(listener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEvents()[0].type, "TurnChanged");
    EXPECT_EQ(listener.GetEvents()[0].color, EColor::Yellow);
}

TEST(MockListenerTest, RecordsGameOverEvent)
{
    MockListener listener;

    listener.OnGameOver(EColor::Red);

    ASSERT_EQ(listener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEvents()[0].type, "GameOver");
    EXPECT_EQ(listener.GetEvents()[0].color, EColor::Red);
}

TEST(MockListenerTest, RecordsMultipleEventsInOrder)
{
    MockListener listener;

    listener.OnDiceRolled(EColor::Red, 6);
    listener.OnPieceMoved({ EColor::Red, 0 }, 0);
    listener.OnTurnChanged(EColor::Blue);

    ASSERT_EQ(listener.GetEventCount(), 3);
    EXPECT_EQ(listener.GetEvents()[0].type, "DiceRolled");
    EXPECT_EQ(listener.GetEvents()[1].type, "PieceMoved");
    EXPECT_EQ(listener.GetEvents()[2].type, "TurnChanged");
}
