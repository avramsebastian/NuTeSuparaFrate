#pragma once

#include <cstdint>

/**
 * @file EPieceState.h
 * @brief Declares the EPieceState enum.
 */

/**
 * @brief Where a piece is on the board.
 */
enum class EPieceState : uint8_t
{
    InBase,  ///< The piece is in its base and needs a 6 to enter the track.
    OnTrack, ///< The piece is on the common track.
    InHome   ///< The piece reached the home column of its color.
};
