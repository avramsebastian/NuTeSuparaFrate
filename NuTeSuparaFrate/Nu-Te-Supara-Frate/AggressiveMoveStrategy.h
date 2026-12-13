#pragma once

#include "IMoveStrategy.h"

class AggressiveMoveStrategy : public IMoveStrategy
{
public:
    int ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces) override;
};
