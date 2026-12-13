#pragma once

#include "EColor.h"

/**
 * @file BoardConstants.h
 * @brief Declares the BoardConstants namespace.
 */

/**
 * @brief The dimensions of the board and the rules that convert piece positions.
 *
 * The position of a piece is stored as its @e progress: the number of squares it has
 * advanced from the start square of its color.
 * - kBaseProgress (-1): the piece is in its base;
 * - kStartProgress to kLastTrackProgress (0 to 39): the piece is on the track;
 * - kFirstHomeProgress to kLastHomeProgress (40 to 43): the piece is in its home column.
 */
namespace BoardConstants
{
    constexpr int kColorCount = 4;      ///< Number of colors on the board, which is also the maximum number of players.
    constexpr int kPiecesPerPlayer = 4; ///< Number of pieces of each color.

    constexpr int kTrackLength = 40;                                  ///< Number of squares on the common track.
    constexpr int kHomeLength = 4;                                    ///< Number of squares in the home column of each color.
    constexpr int kSquaresBetweenStarts = kTrackLength / kColorCount; ///< Distance between the start squares of two consecutive colors.

    constexpr int kMinDiceValue = 1;         ///< Smallest dice value.
    constexpr int kMaxDiceValue = 6;         ///< Largest dice value; it also gives the player an extra turn.
    constexpr int kDiceValueToLeaveBase = 6; ///< Dice value needed to move a piece out of its base.

    constexpr int kBaseProgress = -1;                                ///< Progress of a piece in its base.
    constexpr int kStartProgress = 0;                                ///< Progress of a piece on the start square of its color.
    constexpr int kLastTrackProgress = kTrackLength - 1;             ///< Progress of a piece on the last track square before its home.
    constexpr int kFirstHomeProgress = kTrackLength;                 ///< Progress of a piece on the first home square.
    constexpr int kLastHomeProgress = kTrackLength + kHomeLength - 1; ///< Progress of a piece on the last home square.

    constexpr int kNoSquare = -1; ///< Returned when a piece is not on the kind of square that was asked for.

    /**
     * @brief Tells whether a value can be rolled with the dice.
     * @param diceValue The value to check.
     * @return true if the value is between kMinDiceValue and kMaxDiceValue.
     */
    constexpr bool IsValidDiceValue(int diceValue)
    {
        return diceValue >= kMinDiceValue && diceValue <= kMaxDiceValue;
    }

    /**
     * @brief Gets the track square where the pieces of a color enter the track.
     * @param color The color of the pieces.
     * @return The start square, from 0 to kTrackLength - 1.
     */
    constexpr int GetStartSquare(EColor color)
    {
        return static_cast<int>(color) * kSquaresBetweenStarts;
    }

    /**
     * @brief Converts the progress of a piece into a square of the common track.
     * @param color The color of the piece.
     * @param progress The progress of the piece.
     * @return The track square, from 0 to kTrackLength - 1, or kNoSquare if the piece is not on the track.
     */
    constexpr int ProgressToTrackSquare(EColor color, int progress)
    {
        if (progress < kStartProgress || progress > kLastTrackProgress)
        {
            return kNoSquare;
        }
        return (GetStartSquare(color) + progress) % kTrackLength;
    }

    /**
     * @brief Converts the progress of a piece into a square of its home column.
     * @param progress The progress of the piece.
     * @return The home square, from 0 to kHomeLength - 1, or kNoSquare if the piece is not in its home column.
     */
    constexpr int ProgressToHomeSquare(int progress)
    {
        if (progress < kFirstHomeProgress || progress > kLastHomeProgress)
        {
            return kNoSquare;
        }
        return progress - kFirstHomeProgress;
    }
}
