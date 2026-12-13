#include "pch.h"

#include "Board.h"
#include "BoardConstants.h"
#include "Game.h"
#include "IDice.h"
#include "IGame.h"
#include "IGameListener.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <memory>
#include <vector>

using namespace BoardConstants;
using ::testing::_;
using ::testing::AtLeast;
using ::testing::NiceMock;
using ::testing::Return;

namespace
{
    class GMockDice : public IDice
    {
    public:
        MOCK_METHOD0(Roll, int());
    };

    class GMockListener : public IGameListener
    {
    public:
        MOCK_METHOD2(OnDiceRolled, void(EColor player, int diceValue));
        MOCK_METHOD2(OnPieceMoved, void(PieceId id, int newProgress));
        MOCK_METHOD1(OnPieceCaptured, void(PieceId capturedId));
        MOCK_METHOD1(OnTurnChanged, void(EColor newPlayer));
        MOCK_METHOD1(OnGameOver, void(EColor winner));
    };
}

TEST(GMockGameTest, RollDiceUsesInjectedGMockDiceAndNotifiesGMockListener)
{
    auto mockDice = std::make_shared<GMockDice>();
    NiceMock<GMockListener> mockListener;

    Game concreteGame(mockDice, std::make_unique<Board>());
    IGame& game = concreteGame;

    EXPECT_CALL(*mockDice, Roll())
        .WillOnce(Return(6))
        .WillOnce(Return(3));

    {
        ::testing::InSequence seq;
        EXPECT_CALL(mockListener, OnDiceRolled(EColor::Red, 6));
        EXPECT_CALL(mockListener, OnPieceMoved(PieceId{ EColor::Red, 0 }, kStartProgress));
        EXPECT_CALL(mockListener, OnDiceRolled(EColor::Red, 3));
        EXPECT_CALL(mockListener, OnPieceMoved(PieceId{ EColor::Red, 0 }, 3));
        EXPECT_CALL(mockListener, OnTurnChanged(EColor::Blue));
    }

    game.AddListener(&mockListener);
    game.Start(IGame::kMinPlayerCount);

    EXPECT_EQ(game.RollDice(), 6);
    EXPECT_EQ(game.MovePiece(0), EMoveResult::Moved);
    EXPECT_EQ(game.RollDice(), 3);
    EXPECT_EQ(game.MovePiece(0), EMoveResult::Moved);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Blue);
}

TEST(GMockGameTest, FullGamePlayedThroughIGameWithCaptureAndWinner)
{
    auto mockDice = std::make_shared<NiceMock<GMockDice>>();
    NiceMock<GMockListener> mockListener;

    const std::vector<int> fixedRolls = {
        6, 6, 1,
        6, 1,
        4,
        3,
        6, 6, 6, 6, 6, 2,
        2,
        6, 6, 6, 6, 6, 6, 6, 6,
        6, 6, 6, 6, 6, 6, 6, 5,
        4,
        6, 6, 6, 6, 6, 6, 6, 4
    };

    std::size_t rollIndex = 0;
    ON_CALL(*mockDice, Roll()).WillByDefault([&]() {
        return fixedRolls.at(rollIndex++);
    });

    EXPECT_CALL(*mockDice, Roll()).Times(static_cast<int>(fixedRolls.size()));
    EXPECT_CALL(mockListener, OnPieceCaptured(PieceId{ EColor::Blue, 0 })).Times(1);
    EXPECT_CALL(mockListener, OnPieceMoved(_, _)).Times(AtLeast(1));
    EXPECT_CALL(mockListener, OnGameOver(EColor::Red)).Times(1);

    Game concreteGame(mockDice, std::make_unique<Board>());
    IGame& game = concreteGame;

    game.AddListener(&mockListener);
    game.Start(IGame::kMinPlayerCount);
    ASSERT_EQ(game.GetState(), EGameState::WaitingForRoll);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);

    auto playTurn = [&](int pieceIndex) {
        const int rolled = game.RollDice();
        if (game.GetState() == EGameState::WaitingForMove)
        {
            return game.MovePiece(pieceIndex);
        }
        (void)rolled;
        return EMoveResult::NeedsSixToLeaveBase;
    };

    EXPECT_EQ(playTurn(0), EMoveResult::Moved);
    EXPECT_EQ(playTurn(0), EMoveResult::Moved);
    EXPECT_EQ(playTurn(0), EMoveResult::Moved);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Blue);

    EXPECT_EQ(playTurn(0), EMoveResult::Moved);
    EXPECT_EQ(playTurn(0), EMoveResult::Moved);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);

    EXPECT_EQ(playTurn(0), EMoveResult::Captured);
    EXPECT_EQ(game.GetPiece(PieceId{ EColor::Blue, 0 }).GetState(), EPieceState::InBase);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Blue);

    playTurn(0);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);

    for (int i = 0; i < 6; ++i)
    {
        EXPECT_EQ(playTurn(0), EMoveResult::Moved);
    }
    EXPECT_EQ(game.GetPiece(PieceId{ EColor::Red, 0 }).GetState(), EPieceState::InHome);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Blue);

    playTurn(0);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);

    for (int i = 0; i < 8; ++i)
    {
        EXPECT_EQ(playTurn(1), EMoveResult::Moved);
    }
    EXPECT_EQ(game.GetPiece(PieceId{ EColor::Red, 1 }).GetState(), EPieceState::InHome);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);

    for (int i = 0; i < 8; ++i)
    {
        EXPECT_EQ(playTurn(2), EMoveResult::Moved);
    }
    EXPECT_EQ(game.GetPiece(PieceId{ EColor::Red, 2 }).GetState(), EPieceState::InHome);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Blue);

    playTurn(0);
    ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);

    for (int i = 0; i < 8; ++i)
    {
        EXPECT_EQ(playTurn(3), EMoveResult::Moved);
    }

    EXPECT_EQ(game.GetState(), EGameState::Finished);
    ASSERT_TRUE(game.GetWinner().has_value());
    EXPECT_EQ(*game.GetWinner(), EColor::Red);
    EXPECT_EQ(rollIndex, fixedRolls.size());
}
