#pragma once

#include <cstdint>

/**
 * @file EColor.h
 * @brief Declares the EColor enum.
 */

/**
 * @brief The color of a player and of their pieces.
 *
 * The order of the values is the order in which players join a game and take turns,
 * and the order of their start squares on the track.
 */
enum class EColor : uint8_t
{
    Red,    ///< First player; starts on track square 0.
    Blue,   ///< Second player; starts on track square 10.
    Green,  ///< Third player; starts on track square 20.
    Yellow  ///< Fourth player; starts on track square 30.
};
