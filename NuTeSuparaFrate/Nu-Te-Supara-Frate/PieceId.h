#pragma once

#include "EColor.h"

/**
 * @file PieceId.h
 * @brief Declares the PieceId struct.
 */

/**
 * @brief Identifies a piece by its color and its index within that color.
 */
struct PieceId
{
    EColor color; ///< The color of the piece.
    int index;    ///< The index of the piece, from 0 to BoardConstants::kPiecesPerPlayer - 1.

    /**
     * @brief Compares two piece ids.
     * @param other The id to compare with.
     * @return true if both the color and the index are equal.
     */
    bool operator==(const PieceId& other) const
    {
        return color == other.color && index == other.index;
    }

    /**
     * @brief Compares two piece ids.
     * @param other The id to compare with.
     * @return true if the color or the index differs.
     */
    bool operator!=(const PieceId& other) const
    {
        return !(*this == other);
    }
};
