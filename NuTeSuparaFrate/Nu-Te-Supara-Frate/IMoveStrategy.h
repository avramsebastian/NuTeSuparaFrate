#pragma once

#include "EColor.h"
#include "IBoard.h"

#include <vector>

class IMoveStrategy
{
public:
    virtual ~IMoveStrategy() = default;

    virtual int ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces) = 0;
};
