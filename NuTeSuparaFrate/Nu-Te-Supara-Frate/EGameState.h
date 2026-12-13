#pragma once

#include <cstdint>

/**
 * @file EGameState.h
 * @brief Declares the EGameState enum.
 */

/**
 * @brief The state of a game, which decides what the current player can do.
 */
enum class EGameState : uint8_t
{
    NotStarted,     ///< IGame::Start has not been called yet.
    WaitingForRoll, ///< The current player has to roll the dice.
    WaitingForMove, ///< The dice was rolled and the current player has to choose a piece to move.
    Finished        ///< A player has brought all their pieces home; the game is over.
};
