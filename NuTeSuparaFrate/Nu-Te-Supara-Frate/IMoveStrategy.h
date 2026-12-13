#pragma once

#include "EColor.h"
#include "IBoard.h"

#include <vector>

/**
 * @file IMoveStrategy.h
 * @brief Declares the IMoveStrategy interface.
 */

/**
 * @brief Chooses which piece a computer player moves.
 *
 * This is the strategy interface of the Strategy design pattern. Game is the context:
 * it keeps one strategy for each computer player and calls ChoosePiece on that player's turn,
 * without knowing which strategy it uses. A new difficulty level only needs a new class
 * that implements this interface.
 * @see RandomMoveStrategy, AggressiveMoveStrategy, IGame::SetPlayerType
 */
class IMoveStrategy
{
public:
    /**
     * @brief Virtual destructor, so a strategy can be destroyed through this interface.
     */
    virtual ~IMoveStrategy() = default;

    /**
     * @brief Chooses the piece to move.
     * @param board The current board, read only.
     * @param player The color of the computer player.
     * @param diceValue The rolled value.
     * @param movablePieces The indexes of the pieces that can move with this dice value.
     * @return The index of the chosen piece, which must be one of movablePieces.
     * @throws std::invalid_argument If movablePieces is empty.
     */
    virtual int ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces) = 0;
};
