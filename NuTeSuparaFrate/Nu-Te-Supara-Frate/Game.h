#pragma once

#include "IBoard.h"
#include "IDice.h"
#include "IGame.h"

#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

class Game : public IGame
{
public:
    Game(std::shared_ptr<IDice> dice, std::unique_ptr<IBoard> board);

    void Start(int playerCount) override;
    int RollDice() override;
    EMoveResult MovePiece(int pieceIndex) override;

    EGameState GetState() const override;
    EColor GetCurrentPlayer() const override;
    std::vector<EColor> GetPlayers() const override;
    std::vector<int> GetMovablePieces() const override;
    std::optional<EColor> GetWinner() const override;
    const IPiece& GetPiece(PieceId id) const override;

    void AddListener(IGameListener* listener) override;
    void RemoveListener(IGameListener* listener) override;

private:
    static bool IsValidPlayerCount(int playerCount);

    void ThrowIfNotStarted() const;
    void ThrowIfStateIsNot(EGameState expectedState, const char* errorMessage) const;

    bool HasExtraTurn() const;
    void EndTurn();
    void FinishGame(EColor winner);

    bool IsRegistered(const IGameListener* listener) const;
    void NotifyListeners(const std::function<void(IGameListener&)>& notify) const;
    void NotifyDiceRolled(EColor player, int diceValue, bool canMove) const;
    void NotifyPieceMoved(EColor player, PieceId movedPieceId, std::optional<PieceId> capturedPieceId) const;
    void NotifyEndOfTurn(EColor playerWhoPlayed) const;

    std::shared_ptr<IDice> m_dice;
    std::unique_ptr<IBoard> m_board;
    std::vector<EColor> m_players;
    std::size_t m_currentPlayerIndex = 0;
    EGameState m_state = EGameState::NotStarted;
    int m_diceValue = 0;
    std::optional<EColor> m_winner;
    std::vector<IGameListener*> m_listeners;
};
