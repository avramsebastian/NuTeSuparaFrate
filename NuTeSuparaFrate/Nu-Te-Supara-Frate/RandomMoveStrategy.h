#pragma once

#include "IMoveStrategy.h"

#include <random>

class RandomMoveStrategy : public IMoveStrategy
{
public:
    RandomMoveStrategy();
    explicit RandomMoveStrategy(unsigned int seed);

    int ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces) override;

private:
    std::mt19937 m_engine;
};
