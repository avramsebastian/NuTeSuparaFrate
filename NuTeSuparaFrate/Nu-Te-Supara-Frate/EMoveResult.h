#pragma once

#include <cstdint>

/**
 * @file EMoveResult.h
 * @brief Declares the EMoveResult enum and the IsSuccessfulMove function.
 */

/**
 * @brief The result of checking or making a move.
 *
 * Only EMoveResult::Moved and EMoveResult::Captured describe a valid move;
 * every other value explains why the move is not allowed.
 */
enum class EMoveResult : uint8_t
{
    Moved,               ///< The piece moves to a free square.
    Captured,            ///< The piece moves to a square with an opponent's piece and sends it back to its base.
    InvalidPieceId,      ///< The piece id does not exist.
    InvalidDiceValue,    ///< The dice value is not between 1 and 6.
    NeedsSixToLeaveBase, ///< The piece is in its base and the dice value is not 6.
    BlockedByOwnPiece,   ///< The target square is occupied by a piece of the same color.
    OvershootsHome       ///< The move would go past the last home square.
};

/**
 * @brief Tells whether a move result describes a valid move.
 * @param result The result to check.
 * @return true for EMoveResult::Moved and EMoveResult::Captured, false otherwise.
 */
constexpr bool IsSuccessfulMove(EMoveResult result)
{
    return result == EMoveResult::Moved || result == EMoveResult::Captured;
}
