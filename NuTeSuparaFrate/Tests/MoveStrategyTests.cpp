#include "pch.h"

#include "AggressiveMoveStrategy.h"
#include "Board.h"
#include "BoardConstants.h"
#include "Game.h"
#include "MockDice.h"
#include "RandomMoveStrategy.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

using namespace BoardConstants;
using ::testing::_;
using ::testing::Return;

namespace
{
    class GMockMoveStrategy : public IMoveStrategy
    {
    public:
        MOCK_METHOD4(ChoosePiece, int(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces));
    };

    void PlaceOnProgress(Board& board, PieceId id, int targetProgress)
    {
        std::optional<PieceId> capturedPiece;
        ASSERT_TRUE(IsSuccessfulMove(board.MovePiece(id, kDiceValueToLeaveBase, capturedPiece)));

        int remainingSteps = targetProgress;
        while (remainingSteps > 0)
        {
            const int diceValue = std::min(remainingSteps, kMaxDiceValue);
            ASSERT_TRUE(IsSuccessfulMove(board.MovePiece(id, diceValue, capturedPiece)));
            remainingSteps -= diceValue;
        }
    }

    std::shared_ptr<MockDice> DiceWithValues(std::initializer_list<int> values)
    {
        auto dice = std::make_shared<MockDice>();
        dice->EnqueueAll(values);
        return dice;
    }
}

TEST(RandomMoveStrategyTest, ChoosesOnlyMovablePieces)
{
    Board board;
    RandomMoveStrategy strategy(42);
    const std::vector<int> movablePieces = { 1, 3 };

    for (int attempt = 0; attempt < 50; ++attempt)
    {
        const int chosenPiece = strategy.ChoosePiece(board, EColor::Red, kDiceValueToLeaveBase, movablePieces);
        EXPECT_TRUE(chosenPiece == 1 || chosenPiece == 3);
    }
}

TEST(RandomMoveStrategyTest, EventuallyChoosesEveryMovablePiece)
{
    Board board;
    RandomMoveStrategy strategy(7);
    const std::vector<int> movablePieces = { 0, 1, 2, 3 };

    std::set<int> chosenPieces;
    for (int attempt = 0; attempt < 200; ++attempt)
    {
        chosenPieces.insert(strategy.ChoosePiece(board, EColor::Red, kDiceValueToLeaveBase, movablePieces));
    }

    EXPECT_EQ(chosenPieces.size(), movablePieces.size());
}

TEST(RandomMoveStrategyTest, WithoutMovablePiecesThrows)
{
    Board board;
    RandomMoveStrategy strategy(1);

    EXPECT_THROW(strategy.ChoosePiece(board, EColor::Red, 3, {}), std::invalid_argument);
}

TEST(AggressiveMoveStrategyTest, PrefersCapturingAnOpponent)
{
    Board board;
    PlaceOnProgress(board, { EColor::Blue, 0 }, 0);
    PlaceOnProgress(board, { EColor::Red, 0 }, 1);
    PlaceOnProgress(board, { EColor::Red, 1 }, 6);
    AggressiveMoveStrategy strategy;

    const std::vector<int> movablePieces = board.GetMovablePieces(EColor::Red, 4);
    ASSERT_EQ(movablePieces, (std::vector<int>{ 0, 1 }));

    EXPECT_EQ(strategy.ChoosePiece(board, EColor::Red, 4, movablePieces), 1);
}

TEST(AggressiveMoveStrategyTest, LeavesBaseWhenNoCaptureIsPossible)
{
    Board board;
    PlaceOnProgress(board, { EColor::Red, 0 }, 3);
    AggressiveMoveStrategy strategy;

    const std::vector<int> movablePieces = board.GetMovablePieces(EColor::Red, kDiceValueToLeaveBase);

    EXPECT_EQ(strategy.ChoosePiece(board, EColor::Red, kDiceValueToLeaveBase, movablePieces), 1);
}

TEST(AggressiveMoveStrategyTest, OtherwiseMovesTheFirstMovablePiece)
{
    Board board;
    PlaceOnProgress(board, { EColor::Red, 0 }, 3);
    PlaceOnProgress(board, { EColor::Red, 1 }, 10);
    AggressiveMoveStrategy strategy;

    const std::vector<int> movablePieces = board.GetMovablePieces(EColor::Red, 2);
    ASSERT_EQ(movablePieces, (std::vector<int>{ 0, 1 }));

    EXPECT_EQ(strategy.ChoosePiece(board, EColor::Red, 2, movablePieces), 0);
}

TEST(AggressiveMoveStrategyTest, WithoutMovablePiecesThrows)
{
    Board board;
    AggressiveMoveStrategy strategy;

    EXPECT_THROW(strategy.ChoosePiece(board, EColor::Red, 3, {}), std::invalid_argument);
}

TEST(ComputerPlayerTest, NewGameHasOnlyHumanPlayers)
{
    Game game{ DiceWithValues({}), std::make_unique<Board>() };

    for (int colorIndex = 0; colorIndex < kColorCount; ++colorIndex)
    {
        EXPECT_EQ(game.GetPlayerType(static_cast<EColor>(colorIndex)), EPlayerType::Human);
    }
    EXPECT_FALSE(game.IsComputerTurn());
}

TEST(ComputerPlayerTest, SetPlayerTypeIsReported)
{
    Game game{ DiceWithValues({}), std::make_unique<Board>() };

    game.SetPlayerType(EColor::Blue, EPlayerType::HardAI);
    game.SetPlayerType(EColor::Green, EPlayerType::EasyAI);

    EXPECT_EQ(game.GetPlayerType(EColor::Red), EPlayerType::Human);
    EXPECT_EQ(game.GetPlayerType(EColor::Blue), EPlayerType::HardAI);
    EXPECT_EQ(game.GetPlayerType(EColor::Green), EPlayerType::EasyAI);
}

TEST(ComputerPlayerTest, IsComputerTurnOnlyOnComputerPlayersTurn)
{
    Game game{ DiceWithValues({ 3 }), std::make_unique<Board>() };
    game.SetPlayerType(EColor::Blue, EPlayerType::EasyAI);
    game.Start(IGame::kMinPlayerCount);

    EXPECT_FALSE(game.IsComputerTurn());

    game.RollDice();

    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Blue);
    EXPECT_TRUE(game.IsComputerTurn());
}

TEST(ComputerPlayerTest, PlayComputerTurnBeforeStartThrows)
{
    Game game{ DiceWithValues({}), std::make_unique<Board>() };
    game.SetPlayerType(EColor::Red, EPlayerType::HardAI);

    EXPECT_THROW(game.PlayComputerTurn(), std::logic_error);
}

TEST(ComputerPlayerTest, PlayComputerTurnOnHumanTurnThrows)
{
    Game game{ DiceWithValues({}), std::make_unique<Board>() };
    game.SetPlayerType(EColor::Blue, EPlayerType::HardAI);
    game.Start(IGame::kMinPlayerCount);

    EXPECT_THROW(game.PlayComputerTurn(), std::logic_error);
}

TEST(ComputerPlayerTest, ComputerMovesThePieceChosenByItsStrategy)
{
    Game game{ DiceWithValues({ 3, 6, 3 }), std::make_unique<Board>() };
    auto strategy = std::make_unique<GMockMoveStrategy>();
    EXPECT_CALL(*strategy, ChoosePiece(_, EColor::Blue, 6, std::vector<int>{ 0, 1, 2, 3 })).WillOnce(Return(2));
    EXPECT_CALL(*strategy, ChoosePiece(_, EColor::Blue, 3, std::vector<int>{ 2 })).WillOnce(Return(2));
    game.SetPlayerStrategy(EColor::Blue, EPlayerType::HardAI, std::move(strategy));
    game.Start(IGame::kMinPlayerCount);
    game.RollDice();

    game.PlayComputerTurn();

    EXPECT_EQ(game.GetPiece({ EColor::Blue, 2 }).GetProgress(), kStartProgress);
    EXPECT_TRUE(game.IsComputerTurn());

    game.PlayComputerTurn();

    EXPECT_EQ(game.GetPiece({ EColor::Blue, 2 }).GetProgress(), 3);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
    EXPECT_FALSE(game.IsComputerTurn());
}

TEST(ComputerPlayerTest, ComputerWithoutMovablePiecesOnlyRollsTheDice)
{
    Game game{ DiceWithValues({ 3, 3 }), std::make_unique<Board>() };
    auto strategy = std::make_unique<GMockMoveStrategy>();
    EXPECT_CALL(*strategy, ChoosePiece(_, _, _, _)).Times(0);
    game.SetPlayerStrategy(EColor::Blue, EPlayerType::EasyAI, std::move(strategy));
    game.Start(IGame::kMinPlayerCount);
    game.RollDice();

    game.PlayComputerTurn();

    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Red);
    EXPECT_EQ(game.GetState(), EGameState::WaitingForRoll);
}

TEST(ComputerPlayerTest, InvalidChoiceOfStrategyThrows)
{
    Game game{ DiceWithValues({ 3, 6 }), std::make_unique<Board>() };
    auto strategy = std::make_unique<GMockMoveStrategy>();
    EXPECT_CALL(*strategy, ChoosePiece(_, _, _, _)).WillOnce(Return(kPiecesPerPlayer));
    game.SetPlayerStrategy(EColor::Blue, EPlayerType::HardAI, std::move(strategy));
    game.Start(IGame::kMinPlayerCount);
    game.RollDice();

    EXPECT_THROW(game.PlayComputerTurn(), std::logic_error);
}

TEST(ComputerPlayerTest, StrategyMustMatchPlayerType)
{
    Game game{ DiceWithValues({}), std::make_unique<Board>() };

    EXPECT_THROW(game.SetPlayerStrategy(EColor::Blue, EPlayerType::Human, std::make_unique<GMockMoveStrategy>()), std::invalid_argument);
    EXPECT_THROW(game.SetPlayerStrategy(EColor::Blue, EPlayerType::EasyAI, nullptr), std::invalid_argument);
}

TEST(ComputerPlayerTest, ComputerPlayerCanBecomeHumanAgain)
{
    Game game{ DiceWithValues({ 3 }), std::make_unique<Board>() };
    game.SetPlayerType(EColor::Blue, EPlayerType::HardAI);
    game.SetPlayerType(EColor::Blue, EPlayerType::Human);
    game.Start(IGame::kMinPlayerCount);
    game.RollDice();

    EXPECT_EQ(game.GetPlayerType(EColor::Blue), EPlayerType::Human);
    EXPECT_EQ(game.GetCurrentPlayer(), EColor::Blue);
    EXPECT_FALSE(game.IsComputerTurn());
}
