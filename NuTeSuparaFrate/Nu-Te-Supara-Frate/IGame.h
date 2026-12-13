#pragma once

#include "BoardConstants.h"
#include "EColor.h"
#include "EGameState.h"
#include "EMoveResult.h"
#include "EPlayerType.h"
#include "IGameListener.h"
#include "IPiece.h"
#include "PieceId.h"

#include <memory>
#include <optional>
#include <vector>

class IGame
{
public:
    static constexpr int kMinPlayerCount = 2;
    static constexpr int kMaxPlayerCount = BoardConstants::kColorCount;

    static std::unique_ptr<IGame> Produce();

    virtual ~IGame() = default;

    virtual void Start(int playerCount) = 0;

    virtual int RollDice() = 0;

    virtual EMoveResult MovePiece(int pieceIndex) = 0;

    virtual EGameState GetState() const = 0;

    virtual EColor GetCurrentPlayer() const = 0;

    virtual std::vector<EColor> GetPlayers() const = 0;

    virtual std::vector<int> GetMovablePieces() const = 0;

    virtual std::optional<EColor> GetWinner() const = 0;

    virtual const IPiece& GetPiece(PieceId id) const = 0;

    virtual void AddListener(IGameListener* listener) = 0;

    virtual void RemoveListener(IGameListener* listener) = 0;

    virtual void SetPlayerType(EColor player, EPlayerType playerType) = 0;

    virtual EPlayerType GetPlayerType(EColor player) const = 0;

    virtual bool IsComputerTurn() const = 0;

    virtual void PlayComputerTurn() = 0;
};
