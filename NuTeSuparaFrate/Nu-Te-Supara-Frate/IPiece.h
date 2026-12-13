#pragma once

#include "EColor.h"
#include "EPieceState.h"

/**
 * @file IPiece.h
 * @brief Declares the IPiece interface.
 */

/**
 * @brief Read-only view of a piece on the board.
 *
 * The position of a piece is described by its progress; see BoardConstants for its values.
 */
class IPiece
{
public:
    /**
     * @brief Virtual destructor, so a piece can be destroyed through this interface.
     */
    virtual ~IPiece() = default;

    /**
     * @brief Gets the color of the piece.
     * @return The color of the player who owns the piece.
     */
    virtual EColor GetColor() const = 0;

    /**
     * @brief Gets the index of the piece within its color.
     * @return A value from 0 to BoardConstants::kPiecesPerPlayer - 1.
     */
    virtual int GetIndex() const = 0;

    /**
     * @brief Gets where the piece is: in its base, on the track or in its home column.
     * @return The state computed from the progress of the piece.
     */
    virtual EPieceState GetState() const = 0;

    /**
     * @brief Gets how far the piece has advanced from the start square of its color.
     * @return BoardConstants::kBaseProgress in the base, otherwise a value from
     *         BoardConstants::kStartProgress to BoardConstants::kLastHomeProgress.
     */
    virtual int GetProgress() const = 0;

    /**
     * @brief Gets the square of the common track the piece is on.
     * @return A square from 0 to BoardConstants::kTrackLength - 1, or BoardConstants::kNoSquare
     *         if the piece is not on the track.
     */
    virtual int GetTrackSquare() const = 0;

    /**
     * @brief Gets the square of its home column the piece is on.
     * @return A square from 0 to BoardConstants::kHomeLength - 1, or BoardConstants::kNoSquare
     *         if the piece is not in its home column.
     */
    virtual int GetHomeSquare() const = 0;
};
