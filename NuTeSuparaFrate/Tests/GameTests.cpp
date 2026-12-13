#include "pch.h"

#include "Board.h"
#include "BoardConstants.h"
#include "Game.h"
#include "MockDice.h"
#include "MockListener.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <memory>
#include <optional>
#include <stdexcept>
#include <tuple>
#include <vector>

using namespace BoardConstants;

namespace
{
    constexpr int kDiceValueWithoutExtraTurn = 3;
    constexpr int kDiceValueForExtraTurn = 6;

    const PieceId kRed0{ EColor::Red, 0 };
    const PieceId kRed1{ EColor::Red, 1 };
    const PieceId kBlue0{ EColor::Blue, 0 };

    constexpr int kBlueProgressBeforeCapture = 1;
    constexpr int kCapturingDiceValue = 6;
    constexpr int kRedProgressBeforeCapture = GetStartSquare(EColor::Blue) + kBlueProgressBeforeCapture - kCapturingDiceValue;

    class UnsubscribingListener : public MockListener
    {
    public:
        explicit UnsubscribingListener(IGame& game)
            : m_game(game)
            , m_listenerToRemove(this)
        {
        }

        void SetListenerToRemove(IGameListener* listener)
        {
            m_listenerToRemove = listener;
        }

        void OnDiceRolled(EColor player, int diceValue) override
        {
            MockListener::OnDiceRolled(player, diceValue);
            m_game.RemoveListener(m_listenerToRemove);
        }

    private:
        IGame& m_game;
        IGameListener* m_listenerToRemove;
    };

    class CurrentPlayerRecorder : public MockListener
    {
    public:
        explicit CurrentPlayerRecorder(const IGame& game)
            : m_game(game)
        {
        }

        void OnTurnChanged(EColor newPlayer) override
        {
            MockListener::OnTurnChanged(newPlayer);
            currentPlayerWhenNotified = m_game.GetCurrentPlayer();
        }

        std::optional<EColor> currentPlayerWhenNotified;

    private:
        const IGame& m_game;
    };
}

class GameTest : public ::testing::Test
{
protected:
    void RollAndMove(int diceValue, int pieceIndex)
    {
        dice->Enqueue(diceValue);
        game.RollDice();
        ASSERT_TRUE(IsSuccessfulMove(game.MovePiece(pieceIndex)));
    }

    void RollWithoutMove(int diceValue)
    {
        dice->Enqueue(diceValue);
        game.RollDice();
        ASSERT_EQ(game.GetState(), EGameState::WaitingForRoll);
    }

    void PrepareRedToCaptureBlue()
    {
        game.Start(IGame::kMinPlayerCount);
        RollAndMove(kDiceValueToLeaveBase, kRed0.index);
        RollAndMove(kRedProgressBeforeCapture, kRed0.index);
        RollAndMove(kDiceValueToLeaveBase, kBlue0.index);
        RollAndMove(kBlueProgressBeforeCapture, kBlue0.index);
        ASSERT_EQ(game.GetCurrentPlayer(), EColor::Red);
    }

    void PlayUntilRedWins()
    {
        game.Start(IGame::kMinPlayerCount);
        MoveRedPieceHome(0, kLastHomeProgress);
        MoveRedPieceHome(1, kLastHomeProgress - 1);
        MoveRedPieceHome(2, kLastHomeProgress - 2);
        MoveRedPieceHome(3, kFirstHomeProgress);
    }

    std::shared_ptr<MockDice> dice = std::make_shared<MockDice>();
    Game game{ dice, std::make_unique<Board>() };
    MockListener listener;

private:
    void MoveRedPieceHome(int pieceIndex, int homeProgress)
    {
        RollAndMove(kDiceValueToLeaveBase, pieceIndex);

        int remainingSteps = homeProgress - kStartProgress;
        while (remainingSteps > 0)
        {
            const int diceValue = std::min(remainingSteps, kMaxDiceValue);
            RollAndMove(diceValue, pieceIndex);
            remainingSteps -= diceValue;

            if (game.GetState() == EGameState::WaitingForRoll && game.GetCurrentPlayer() == EColor::Blue)
            {
                RollWithoutMove(kDiceValueWithoutExtraTurn);
            }
        }
        ASSERT_EQ(game.GetPiece({ EColor::Red, pieceIndex }).GetProgress(), homeProgress);
    }
};


TEST_F(GameTest, NewGameIsNotStarted)
{
    EXPECT_EQ(game.GetState(), EGameState::NotStarted);
    EXPECT_TRUE(game.GetPlayers().empty());
    EXPECT_TRUE(game.GetMovablePieces().empty());
    EXPECT_FALSE(game.GetWinner().has_value());
}

TEST_F(GameTest, CreatingGameWithoutDiceThrows)
{
    EXPECT_THROW((Game{ nullptr, std::make_unique<Board>() }), std::invalid_argument);
}

TEST_F(GameTest, CreatingGameWithoutBoardThrows)
{
    EXPECT_THROW((Game{ std::make_shared<MockDice>(), nullptr }), std::invalid_argument);
}

TEST_F(GameTest, CurrentPlayerBeforeStartThrows)
{
    EXPECT_THROW(game.GetCurrentPlayer(), std::logic_error);
}

TEST_F(GameTest, StartWaitsForFirstPlayerToRoll)
{
    game.Start(IGame::kMaxPlayerCount);

    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
}

TEST_F(GameTest, StartWithInvalidPlayerCountKeepsCurrentGame)
{
    game.Start(IGame::kMaxPlayerCount);
    RollWithoutMove(kDiceValueWithoutExtraTurn);

    EXPECT_THROW(game.Start(IGame::kMaxPlayerCount + 1), std::invalid_argument);

    EXPECT_EQ(game.GetPlayers().size(), static_cast<std::size_t>(IGame::kMaxPlayerCount));
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Blue);
}

TEST_F(GameTest, RestartResetsBoardAndTurn)
{
    game.Start(IGame::kMaxPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed0.index);
    RollAndMove(kDiceValueWithoutExtraTurn, kRed0.index);

    game.Start(IGame::kMinPlayerCount);

    EXPECT_EQ(game.GetPlayers().size(), static_cast<std::size_t>(IGame::kMinPlayerCount));
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
    EXPECT_EQ(game.GetPiece(kRed0).GetState(), EPieceState::InBase);
}

TEST_F(GameTest, GetPieceReturnsPieceFromBoard)
{
    game.Start(IGame::kMaxPlayerCount);

    const IPiece& piece = game.GetPiece({ EColor::Green, 2 });

    EXPECT_EQ(piece.GetColor(), EColor::Green);
    EXPECT_EQ(piece.GetIndex(), 2);
    EXPECT_EQ(piece.GetState(), EPieceState::InBase);
}

TEST_F(GameTest, GetPieceWithInvalidIdThrows)
{
    EXPECT_THROW(game.GetPiece({ EColor::Red, kPiecesPerPlayer }), std::out_of_range);
}


class GameStartTest
    : public GameTest
    , public ::testing::WithParamInterface<std::tuple<int, std::vector<EColor>>>
{
};

TEST_P(GameStartTest, PlayersGetColorsInOrder)
{
    const auto [playerCount, expectedPlayers] = GetParam();

    game.Start(playerCount);

    EXPECT_EQ(game.GetPlayers(), expectedPlayers);
}

INSTANTIATE_TEST_CASE_P(
    ValidPlayerCounts,
    GameStartTest,
    ::testing::Values(
        std::make_tuple(2, std::vector<EColor>{ EColor::Red, EColor::Blue }),
        std::make_tuple(3, std::vector<EColor>{ EColor::Red, EColor::Blue, EColor::Green }),
        std::make_tuple(4, std::vector<EColor>{ EColor::Red, EColor::Blue, EColor::Green, EColor::Yellow })));


class GameInvalidPlayerCountTest
    : public GameTest
    , public ::testing::WithParamInterface<int>
{
};

TEST_P(GameInvalidPlayerCountTest, StartThrowsAndGameStaysNotStarted)
{
    EXPECT_THROW(game.Start(GetParam()), std::invalid_argument);
    EXPECT_EQ(game.GetState(), EGameState::NotStarted);
}

INSTANTIATE_TEST_CASE_P(
    OutOfRange,
    GameInvalidPlayerCountTest,
    ::testing::Values(0, IGame::kMinPlayerCount - 1, IGame::kMaxPlayerCount + 1));


TEST_F(GameTest, RollDiceReturnsValueFromDice)
{
    game.Start(IGame::kMinPlayerCount);
    dice->Enqueue(4);

    EXPECT_EQ(game.RollDice(), 4);
    EXPECT_EQ(dice->GetRollCount(), 1);
}

TEST_F(GameTest, RollDiceBeforeStartThrows)
{
    dice->Enqueue(kDiceValueForExtraTurn);

    EXPECT_THROW(game.RollDice(), std::logic_error);
    EXPECT_EQ(dice->GetRollCount(), 0);
}

TEST_F(GameTest, RollDiceWhileMoveIsPendingThrows)
{
    game.Start(IGame::kMinPlayerCount);
    dice->EnqueueAll({ kDiceValueForExtraTurn, kDiceValueForExtraTurn });
    game.RollDice();

    EXPECT_THROW(game.RollDice(), std::logic_error);
    EXPECT_EQ(dice->GetRollCount(), 1);
}

TEST_F(GameTest, RollWithMovablePiecesWaitsForMove)
{
    game.Start(IGame::kMinPlayerCount);
    dice->Enqueue(kDiceValueToLeaveBase);

    game.RollDice();

    EXPECT_EQ(game.GetState(), EGameState::WaitingForMove);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
}

TEST_F(GameTest, RollWithoutMovablePiecesPassesTurn)
{
    game.Start(IGame::kMinPlayerCount);

    RollWithoutMove(kDiceValueWithoutExtraTurn);

    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Blue);
}

TEST_F(GameTest, TurnsFollowPlayerOrderAndWrapAround)
{
    game.Start(3);

    for (const EColor expectedPlayer : { EColor::Blue, EColor::Green, EColor::Red })
    {
        RollWithoutMove(kDiceValueWithoutExtraTurn);
        EXPECT_EQ(game.GetCurrentPlayer(), expectedPlayer);
    }
}


class GameInvalidDiceValueTest
    : public GameTest
    , public ::testing::WithParamInterface<int>
{
};

TEST_P(GameInvalidDiceValueTest, RollDiceThrowsAndKeepsWaitingForRoll)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);
    dice->Enqueue(GetParam());

    EXPECT_THROW(game.RollDice(), std::out_of_range);

    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
    EXPECT_EQ(listener.GetEventCount(), 0);
}

INSTANTIATE_TEST_CASE_P(
    OutOfRange,
    GameInvalidDiceValueTest,
    ::testing::Values(kMinDiceValue - 1, kMaxDiceValue + 1));


TEST_F(GameTest, NoMovablePiecesBeforeRoll)
{
    game.Start(IGame::kMinPlayerCount);

    EXPECT_TRUE(game.GetMovablePieces().empty());
}

TEST_F(GameTest, AllPiecesCanLeaveBaseWithSix)
{
    game.Start(IGame::kMinPlayerCount);
    dice->Enqueue(kDiceValueToLeaveBase);

    game.RollDice();

    EXPECT_EQ(game.GetMovablePieces(), (std::vector<int>{ 0, 1, 2, 3 }));
}

TEST_F(GameTest, OnlyPiecesOnTrackCanMoveWithoutSix)
{
    game.Start(IGame::kMinPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed1.index);
    dice->Enqueue(kDiceValueWithoutExtraTurn);

    game.RollDice();

    EXPECT_EQ(game.GetMovablePieces(), (std::vector<int>{ kRed1.index }));
}


TEST_F(GameTest, MovePieceBeforeStartThrows)
{
    EXPECT_THROW(game.MovePiece(kRed0.index), std::logic_error);
}

TEST_F(GameTest, MovePieceBeforeRollThrows)
{
    game.Start(IGame::kMinPlayerCount);

    EXPECT_THROW(game.MovePiece(kRed0.index), std::logic_error);
}

TEST_F(GameTest, MovePieceMovesPieceOfCurrentPlayer)
{
    game.Start(IGame::kMinPlayerCount);
    dice->Enqueue(kDiceValueToLeaveBase);
    game.RollDice();

    EXPECT_EQ(game.MovePiece(kRed1.index), EMoveResult::Moved);

    EXPECT_EQ(game.GetPiece(kRed1).GetState(), EPieceState::OnTrack);
    EXPECT_EQ(game.GetPiece(kRed1).GetProgress(), kStartProgress);
}

TEST_F(GameTest, MovingWithSixGivesAnotherTurn)
{
    game.Start(IGame::kMinPlayerCount);

    RollAndMove(kDiceValueForExtraTurn, kRed0.index);

    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
}

TEST_F(GameTest, MovingWithoutSixPassesTurn)
{
    game.Start(IGame::kMinPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed0.index);

    RollAndMove(kDiceValueWithoutExtraTurn, kRed0.index);

    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Blue);
    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
}

TEST_F(GameTest, RejectedMoveLetsPlayerChooseAnotherPiece)
{
    game.Start(IGame::kMinPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed0.index);
    dice->Enqueue(kDiceValueToLeaveBase);
    game.RollDice();

    EXPECT_EQ(game.MovePiece(kRed1.index), EMoveResult::BlockedByOwnPiece);
    EXPECT_EQ(game.GetState(), EGameState::WaitingForMove);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);

    EXPECT_EQ(game.MovePiece(kRed0.index), EMoveResult::Moved);
}

TEST_F(GameTest, MoveWithInvalidPieceIndexIsRejected)
{
    game.Start(IGame::kMinPlayerCount);
    dice->Enqueue(kDiceValueToLeaveBase);
    game.RollDice();

    EXPECT_EQ(game.MovePiece(kPiecesPerPlayer), EMoveResult::InvalidPieceId);
    EXPECT_EQ(game.GetState(), EGameState::WaitingForMove);
}

TEST_F(GameTest, CapturedPieceReturnsToBase)
{
    PrepareRedToCaptureBlue();
    dice->Enqueue(kCapturingDiceValue);
    game.RollDice();

    EXPECT_EQ(game.MovePiece(kRed0.index), EMoveResult::Captured);

    EXPECT_EQ(game.GetPiece(kBlue0).GetState(), EPieceState::InBase);
    EXPECT_EQ(game.GetPiece(kRed0).GetTrackSquare(), GetStartSquare(EColor::Blue) + kBlueProgressBeforeCapture);
}


TEST_F(GameTest, NoWinnerWhileGameIsInProgress)
{
    game.Start(IGame::kMinPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed0.index);

    EXPECT_FALSE(game.GetWinner().has_value());
}

TEST_F(GameTest, PlayerWithAllPiecesHomeWins)
{
    PlayUntilRedWins();

    EXPECT_EQ(game.GetState(), EGameState::Finished);
    EXPECT_EQ(game.GetWinner(), EColor::Red);
}

TEST_F(GameTest, NoMoreRollsAfterGameIsFinished)
{
    PlayUntilRedWins();
    dice->Enqueue(kDiceValueForExtraTurn);

    EXPECT_THROW(game.RollDice(), std::logic_error);
    EXPECT_TRUE(game.GetMovablePieces().empty());
}

TEST_F(GameTest, RestartClearsWinner)
{
    PlayUntilRedWins();

    game.Start(IGame::kMinPlayerCount);

    EXPECT_FALSE(game.GetWinner().has_value());
    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
}


TEST_F(GameTest, AddNullListenerThrows)
{
    EXPECT_THROW(game.AddListener(nullptr), std::invalid_argument);
}

TEST_F(GameTest, ListenerIsNotifiedWhenDiceIsRolled)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);
    dice->Enqueue(kDiceValueToLeaveBase);

    game.RollDice();

    ASSERT_EQ(listener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEvents()[0].type, "DiceRolled");
    EXPECT_EQ(listener.GetEvents()[0].color, EColor::Red);
    EXPECT_EQ(listener.GetEvents()[0].intValue, kDiceValueToLeaveBase);
}

TEST_F(GameTest, ListenerIsNotifiedWhenPieceIsMoved)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);

    RollAndMove(kDiceValueToLeaveBase, kRed1.index);

    ASSERT_EQ(listener.GetEventCount(), 2);
    EXPECT_EQ(listener.GetEvents()[1].type, "PieceMoved");
    EXPECT_EQ(listener.GetEvents()[1].pieceId, kRed1);
    EXPECT_EQ(listener.GetEvents()[1].intValue, kStartProgress);
}

TEST_F(GameTest, ListenerIsNotifiedWhenTurnPassesAfterRoll)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);

    RollWithoutMove(kDiceValueWithoutExtraTurn);

    ASSERT_EQ(listener.GetEventCount(), 2);
    EXPECT_EQ(listener.GetEvents()[0].type, "DiceRolled");
    EXPECT_EQ(listener.GetEvents()[1].type, "TurnChanged");
    EXPECT_EQ(listener.GetEvents()[1].color, EColor::Blue);
}

TEST_F(GameTest, ListenerIsNotifiedWhenTurnPassesAfterMove)
{
    game.Start(IGame::kMinPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed0.index);
    game.AddListener(&listener);

    RollAndMove(kDiceValueWithoutExtraTurn, kRed0.index);

    ASSERT_EQ(listener.GetEventCount(), 3);
    EXPECT_EQ(listener.GetEvents()[2].type, "TurnChanged");
    EXPECT_EQ(listener.GetEvents()[2].color, EColor::Blue);
}

TEST_F(GameTest, ExtraTurnDoesNotNotifyTurnChange)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);

    RollAndMove(kDiceValueForExtraTurn, kRed0.index);

    EXPECT_EQ(listener.GetTurnChangedCount(), 0);
}

TEST_F(GameTest, TurnIsAlreadyChangedWhenListenerIsNotified)
{
    CurrentPlayerRecorder recorder(game);
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&recorder);

    RollWithoutMove(kDiceValueWithoutExtraTurn);

    EXPECT_EQ(recorder.currentPlayerWhenNotified, EColor::Blue);
}

TEST_F(GameTest, ListenerIsNotifiedWhenPieceIsCaptured)
{
    PrepareRedToCaptureBlue();
    game.AddListener(&listener);

    RollAndMove(kCapturingDiceValue, kRed0.index);

    ASSERT_EQ(listener.GetEventCount(), 3);
    EXPECT_EQ(listener.GetEvents()[1].type, "PieceMoved");
    EXPECT_EQ(listener.GetEvents()[1].pieceId, kRed0);
    EXPECT_EQ(listener.GetEvents()[2].type, "PieceCaptured");
    EXPECT_EQ(listener.GetEvents()[2].pieceId, kBlue0);
}

TEST_F(GameTest, ListenerIsNotifiedOnceWhenGameIsOver)
{
    game.AddListener(&listener);

    PlayUntilRedWins();

    EXPECT_EQ(listener.GetGameOverCount(), 1);
    EXPECT_EQ(listener.GetEvents().back().type, "GameOver");
    EXPECT_EQ(listener.GetEvents().back().color, EColor::Red);
}

TEST_F(GameTest, RejectedMoveDoesNotNotify)
{
    game.Start(IGame::kMinPlayerCount);
    RollAndMove(kDiceValueToLeaveBase, kRed0.index);
    dice->Enqueue(kDiceValueToLeaveBase);
    game.RollDice();
    game.AddListener(&listener);

    game.MovePiece(kRed1.index);

    EXPECT_EQ(listener.GetEventCount(), 0);
}

TEST_F(GameTest, RemovedListenerIsNotNotified)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);
    game.RemoveListener(&listener);

    RollWithoutMove(kDiceValueWithoutExtraTurn);

    EXPECT_EQ(listener.GetEventCount(), 0);
}

TEST_F(GameTest, ListenerAddedTwiceIsNotifiedOnce)
{
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);
    game.AddListener(&listener);
    dice->Enqueue(kDiceValueToLeaveBase);

    game.RollDice();

    EXPECT_EQ(listener.GetDiceRolledCount(), 1);
}

TEST_F(GameTest, AllListenersAreNotified)
{
    MockListener secondListener;
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&listener);
    game.AddListener(&secondListener);
    dice->Enqueue(kDiceValueToLeaveBase);

    game.RollDice();

    EXPECT_EQ(listener.GetDiceRolledCount(), 1);
    EXPECT_EQ(secondListener.GetDiceRolledCount(), 1);
}

TEST_F(GameTest, ListenerCanUnsubscribeWhileBeingNotified)
{
    UnsubscribingListener unsubscribingListener(game);
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&unsubscribingListener);
    game.AddListener(&listener);

    RollWithoutMove(kDiceValueWithoutExtraTurn);

    EXPECT_EQ(unsubscribingListener.GetEventCount(), 1);
    EXPECT_EQ(listener.GetEventCount(), 2);
}

TEST_F(GameTest, ListenerRemovedDuringNotificationIsNotNotified)
{
    UnsubscribingListener unsubscribingListener(game);
    unsubscribingListener.SetListenerToRemove(&listener);
    game.Start(IGame::kMinPlayerCount);
    game.AddListener(&unsubscribingListener);
    game.AddListener(&listener);
    dice->Enqueue(kDiceValueToLeaveBase);

    game.RollDice();

    EXPECT_EQ(listener.GetEventCount(), 0);
}


TEST(GameProduceTest, ProducedGameIsNotStarted)
{
    const std::unique_ptr<IGame> game = IGame::Produce();

    ASSERT_NE(game, nullptr);
    EXPECT_EQ(game->GetState(), EGameState::NotStarted);
}

TEST(GameProduceTest, ProducedGameRollsRealDice)
{
    const std::unique_ptr<IGame> game = IGame::Produce();
    game->Start(IGame::kMinPlayerCount);

    const int diceValue = game->RollDice();

    EXPECT_GE(diceValue, kMinDiceValue);
    EXPECT_LE(diceValue, kMaxDiceValue);
}
