#pragma once

#include "IMoveStrategy.h"

/**
 * @file AggressiveMoveStrategy.h
 * @brief Declares the AggressiveMoveStrategy class.
 */

/**
 * @brief Strategy of the hard computer player: attacks whenever it can.
 *
 * A concrete strategy of the Strategy design pattern, used for EPlayerType::HardAI.
 */
class AggressiveMoveStrategy : public IMoveStrategy
{
public:
    /**
     * @brief Chooses the piece with the best move.
     *
     * The priorities, in order:
     * 1. a piece that captures an opponent's piece;
     * 2. a piece that leaves its base;
     * 3. otherwise, the first movable piece.
     *
     * @copydetails IMoveStrategy::ChoosePiece
     */
    int ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces) override;
};
