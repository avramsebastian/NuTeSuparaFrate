#pragma once

#include "EColor.h"
#include "PieceId.h"

class IGameListener
{
public:
    virtual ~IGameListener() = default;

    virtual void OnDiceRolled(EColor player, int diceValue) = 0;

    virtual void OnPieceMoved(PieceId id, int newProgress) = 0;

    virtual void OnPieceCaptured(PieceId capturedId) = 0;

    virtual void OnTurnChanged(EColor newPlayer) = 0;

    virtual void OnGameOver(EColor winner) = 0;
};
