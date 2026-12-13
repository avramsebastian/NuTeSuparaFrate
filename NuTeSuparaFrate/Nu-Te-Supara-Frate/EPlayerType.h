#pragma once

#include <cstdint>

/**
 * @file EPlayerType.h
 * @brief Declares the EPlayerType enum.
 */

/**
 * @brief Who controls a player.
 *
 * Each computer type is played with its own IMoveStrategy, chosen by the game logic.
 * @see IGame::SetPlayerType
 */
enum class EPlayerType : uint8_t
{
    Human,  ///< A person who plays through the UI.
    EasyAI, ///< A computer player that moves a random piece (RandomMoveStrategy).
    HardAI  ///< A computer player that prefers captures (AggressiveMoveStrategy).
};
