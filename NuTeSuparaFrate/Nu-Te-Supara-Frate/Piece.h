#pragma once

#include "IPiece.h"

/**
 * @file Piece.h
 * @brief Declares the Piece class.
 */

/**
 * @brief A piece on the board; only Board changes its position.
 *
 * The piece stores only its progress; its state and its squares are computed from it.
 */
class Piece : public IPiece
{
public:
    /**
     * @brief Creates a piece in its base.
     * @param color The color of the piece.
     * @param index The index of the piece within its color.
     */
    Piece(EColor color, int index);

    EColor GetColor() const override;
    int GetIndex() const override;
    EPieceState GetState() const override;
    int GetProgress() const override;
    int GetTrackSquare() const override;
    int GetHomeSquare() const override;

    /**
     * @brief Moves the piece to a new progress.
     * @param progress The new progress, from BoardConstants::kBaseProgress to BoardConstants::kLastHomeProgress.
     * @throws std::out_of_range If the progress is outside the board.
     */
    void SetProgress(int progress);

    /**
     * @brief Sends the piece back to its base, for example after it is captured.
     */
    void ReturnToBase();

private:
    EColor m_color;  ///< The color of the piece.
    int m_index;     ///< The index of the piece within its color.
    int m_progress;  ///< How far the piece has advanced; see BoardConstants.
};
