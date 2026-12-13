#pragma once

#include "EColor.h"
#include "EMoveResult.h"
#include "IPiece.h"
#include "PieceId.h"

#include <optional>
#include <vector>

/**
 * @file IBoard.h
 * @brief Declares the IBoard interface.
 */

/**
 * @brief The board with all the pieces and the movement rules.
 *
 * The board knows where every piece is and whether a move is allowed. It does not know
 * whose turn it is; that is the job of Game, which receives the board through its constructor.
 */
class IBoard
{
public:
    /**
     * @brief Virtual destructor, so a board can be destroyed through this interface.
     */
    virtual ~IBoard() = default;

    /**
     * @brief Gets a piece.
     * @param id The id of the piece.
     * @return The piece, read only.
     * @throws std::out_of_range If the id does not exist.
     */
    virtual const IPiece& GetPiece(PieceId id) const = 0;

    /**
     * @brief Checks a move without making it.
     * @param id The id of the piece to move.
     * @param diceValue The rolled value.
     * @return The result the move would have; the board does not change.
     */
    virtual EMoveResult CheckMove(PieceId id, int diceValue) const = 0;

    /**
     * @brief Moves a piece, if the move is allowed.
     *
     * If the piece lands on an opponent's piece, the opponent's piece goes back to its base.
     * @param id The id of the piece to move.
     * @param diceValue The rolled value.
     * @param[out] capturedPiece Receives the id of the captured piece, or is emptied if nothing was captured.
     * @return The result of the move; if it is not successful, the board does not change.
     */
    virtual EMoveResult MovePiece(PieceId id, int diceValue, std::optional<PieceId>& capturedPiece) = 0;

    /**
     * @brief Gets the pieces of a color that can move with a dice value.
     * @param color The color of the pieces.
     * @param diceValue The rolled value.
     * @return The indexes of the pieces that can move, in increasing order; empty if none can move.
     */
    virtual std::vector<int> GetMovablePieces(EColor color, int diceValue) const = 0;

    /**
     * @brief Tells whether all the pieces of a color reached their home column.
     * @param color The color to check.
     * @return true if every piece of the color is home; false otherwise or for an invalid color.
     */
    virtual bool AreAllPiecesHome(EColor color) const = 0;

    /**
     * @brief Sends every piece back to its base.
     */
    virtual void Reset() = 0;
};
