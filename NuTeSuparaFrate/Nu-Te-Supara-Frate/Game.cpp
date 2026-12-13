#include "Game.h"

#include "AggressiveMoveStrategy.h"
#include "Board.h"
#include "BoardConstants.h"
#include "Dice.h"
#include "RandomMoveStrategy.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace
{
    constexpr int kDiceValueForExtraTurn = BoardConstants::kMaxDiceValue;
}

std::unique_ptr<IGame> IGame::Produce()
{
    return std::make_unique<Game>(std::make_shared<Dice>(), std::make_unique<Board>());
}

Game::Game(std::shared_ptr<IDice> dice, std::unique_ptr<IBoard> board)
    : m_dice(std::move(dice))
    , m_board(std::move(board))
{
    if (!m_dice)
    {
        throw std::invalid_argument("Game: a dice is required");
    }
    if (!m_board)
    {
        throw std::invalid_argument("Game: a board is required");
    }
}

void Game::Start(int playerCount)
{
    if (!IsValidPlayerCount(playerCount))
    {
        throw std::invalid_argument("Game: invalid player count");
    }

    m_board->Reset();
    m_players.clear();
    for (int colorIndex = 0; colorIndex < playerCount; ++colorIndex)
    {
        m_players.push_back(static_cast<EColor>(colorIndex));
    }
    m_currentPlayerIndex = 0;
    m_winner.reset();
    m_state = EGameState::WaitingForRoll;
}

int Game::RollDice()
{
    ThrowIfStateIsNot(EGameState::WaitingForRoll, "Game: the dice cannot be rolled now");

    const int diceValue = m_dice->Roll();
    if (!BoardConstants::IsValidDiceValue(diceValue))
    {
        throw std::out_of_range("Game: the dice returned an invalid value");
    }

    const EColor player = GetCurrentPlayer();
    m_diceValue = diceValue;
    const bool canMove = !m_board->GetMovablePieces(player, diceValue).empty();
    if (canMove)
    {
        m_state = EGameState::WaitingForMove;
    }
    else
    {
        EndTurn();
    }

    NotifyDiceRolled(player, diceValue, canMove);
    return diceValue;
}

EMoveResult Game::MovePiece(int pieceIndex)
{
    ThrowIfStateIsNot(EGameState::WaitingForMove, "Game: no piece can be moved now");

    const EColor player = GetCurrentPlayer();
    const PieceId movedPieceId{ player, pieceIndex };
    std::optional<PieceId> capturedPieceId;
    const EMoveResult result = m_board->MovePiece(movedPieceId, m_diceValue, capturedPieceId);
    if (!IsSuccessfulMove(result))
    {
        return result;
    }

    if (m_board->AreAllPiecesHome(player))
    {
        FinishGame(player);
    }
    else
    {
        EndTurn();
    }

    NotifyPieceMoved(player, movedPieceId, capturedPieceId);
    return result;
}

EGameState Game::GetState() const
{
    return m_state;
}

EColor Game::GetCurrentPlayer() const
{
    ThrowIfNotStarted();
    return m_players[m_currentPlayerIndex];
}

std::vector<EColor> Game::GetPlayers() const
{
    return m_players;
}

std::vector<int> Game::GetMovablePieces() const
{
    if (m_state != EGameState::WaitingForMove)
    {
        return {};
    }
    return m_board->GetMovablePieces(GetCurrentPlayer(), m_diceValue);
}

std::optional<EColor> Game::GetWinner() const
{
    return m_winner;
}

const IPiece& Game::GetPiece(PieceId id) const
{
    return m_board->GetPiece(id);
}

void Game::AddListener(IGameListener* listener)
{
    if (listener == nullptr)
    {
        throw std::invalid_argument("Game: invalid listener");
    }
    if (!IsRegistered(listener))
    {
        m_listeners.push_back(listener);
    }
}

void Game::RemoveListener(IGameListener* listener)
{
    std::erase(m_listeners, listener);
}

void Game::SetPlayerType(EColor player, EPlayerType playerType)
{
    SetPlayerStrategy(player, playerType, CreateMoveStrategy(playerType));
}

EPlayerType Game::GetPlayerType(EColor player) const
{
    return m_playerTypes[ToColorIndex(player)];
}

bool Game::IsComputerTurn() const
{
    if (m_state == EGameState::NotStarted || m_state == EGameState::Finished)
    {
        return false;
    }
    return m_moveStrategies[ToColorIndex(GetCurrentPlayer())] != nullptr;
}

void Game::PlayComputerTurn()
{
    if (!IsComputerTurn())
    {
        throw std::logic_error("Game: it is not a computer player's turn");
    }

    if (m_state == EGameState::WaitingForRoll)
    {
        RollDice();
        if (m_state != EGameState::WaitingForMove)
        {
            return;
        }
    }

    const EColor player = GetCurrentPlayer();
    IMoveStrategy& strategy = *m_moveStrategies[ToColorIndex(player)];
    const int pieceIndex = strategy.ChoosePiece(*m_board, player, m_diceValue, m_board->GetMovablePieces(player, m_diceValue));
    if (!IsSuccessfulMove(MovePiece(pieceIndex)))
    {
        throw std::logic_error("Game: the move strategy chose a piece that cannot move");
    }
}

void Game::SetPlayerStrategy(EColor player, EPlayerType playerType, std::unique_ptr<IMoveStrategy> strategy)
{
    const std::size_t colorIndex = ToColorIndex(player);
    if ((playerType == EPlayerType::Human) != (strategy == nullptr))
    {
        throw std::invalid_argument("Game: only computer players have a move strategy");
    }
    m_playerTypes[colorIndex] = playerType;
    m_moveStrategies[colorIndex] = std::move(strategy);
}

std::size_t Game::ToColorIndex(EColor player)
{
    const int colorIndex = static_cast<int>(player);
    if (colorIndex < 0 || colorIndex >= BoardConstants::kColorCount)
    {
        throw std::invalid_argument("Game: invalid player color");
    }
    return static_cast<std::size_t>(colorIndex);
}

std::unique_ptr<IMoveStrategy> Game::CreateMoveStrategy(EPlayerType playerType)
{
    switch (playerType)
    {
    case EPlayerType::Human:
        return nullptr;
    case EPlayerType::EasyAI:
        return std::make_unique<RandomMoveStrategy>();
    case EPlayerType::HardAI:
        return std::make_unique<AggressiveMoveStrategy>();
    }
    throw std::invalid_argument("Game: unknown player type");
}

bool Game::IsValidPlayerCount(int playerCount)
{
    return playerCount >= kMinPlayerCount && playerCount <= kMaxPlayerCount;
}

void Game::ThrowIfNotStarted() const
{
    if (m_state == EGameState::NotStarted)
    {
        throw std::logic_error("Game: the game has not started");
    }
}

void Game::ThrowIfStateIsNot(EGameState expectedState, const char* errorMessage) const
{
    if (m_state != expectedState)
    {
        throw std::logic_error(errorMessage);
    }
}

bool Game::HasExtraTurn() const
{
    return m_diceValue == kDiceValueForExtraTurn;
}

void Game::EndTurn()
{
    m_state = EGameState::WaitingForRoll;
    if (!HasExtraTurn())
    {
        m_currentPlayerIndex = (m_currentPlayerIndex + 1) % m_players.size();
    }
}

void Game::FinishGame(EColor winner)
{
    m_winner = winner;
    m_state = EGameState::Finished;
}

bool Game::IsRegistered(const IGameListener* listener) const
{
    return std::find(m_listeners.begin(), m_listeners.end(), listener) != m_listeners.end();
}

void Game::NotifyListeners(const std::function<void(IGameListener&)>& notify) const
{
    const std::vector<IGameListener*> listeners = m_listeners;
    for (IGameListener* listener : listeners)
    {
        if (IsRegistered(listener))
        {
            notify(*listener);
        }
    }
}

void Game::NotifyDiceRolled(EColor player, int diceValue, bool canMove) const
{
    NotifyListeners([player, diceValue](IGameListener& listener) { listener.OnDiceRolled(player, diceValue); });
    if (!canMove)
    {
        NotifyEndOfTurn(player);
    }
}

void Game::NotifyPieceMoved(EColor player, PieceId movedPieceId, std::optional<PieceId> capturedPieceId) const
{
    const int newProgress = m_board->GetPiece(movedPieceId).GetProgress();
    NotifyListeners([movedPieceId, newProgress](IGameListener& listener) { listener.OnPieceMoved(movedPieceId, newProgress); });
    if (capturedPieceId.has_value())
    {
        NotifyListeners([capturedPieceId](IGameListener& listener) { listener.OnPieceCaptured(*capturedPieceId); });
    }
    NotifyEndOfTurn(player);
}

void Game::NotifyEndOfTurn(EColor playerWhoPlayed) const
{
    if (m_winner.has_value())
    {
        NotifyListeners([winner = *m_winner](IGameListener& listener) { listener.OnGameOver(winner); });
        return;
    }

    const EColor currentPlayer = GetCurrentPlayer();
    if (currentPlayer != playerWhoPlayed)
    {
        NotifyListeners([currentPlayer](IGameListener& listener) { listener.OnTurnChanged(currentPlayer); });
    }
}
