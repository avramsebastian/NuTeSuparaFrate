#pragma once

#include "IBoard.h"
#include "Piece.h"

#include <cstddef>
#include <optional>
#include <vector>

/**
 * @file Board.h
 * @brief Declares the Board class.
 */

/**
 * @brief The board with the pieces of all four colors and the movement rules.
 */
class Board : public IBoard
{
public:
    /**
     * @brief Creates a board with all the pieces of every color in their bases.
     */
    Board();

    const IPiece& GetPiece(PieceId id) const override;
    EMoveResult CheckMove(PieceId id, int diceValue) const override;
    EMoveResult MovePiece(PieceId id, int diceValue, std::optional<PieceId>& capturedPiece) override;
    std::vector<int> GetMovablePieces(EColor color, int diceValue) const override;
    bool AreAllPiecesHome(EColor color) const override;
    void Reset() override;

private:
    /**
     * @brief Tells whether a piece id exists on the board.
     * @param id The id to check.
     * @return true if both the color and the index are valid.
     */
    static bool IsValidPieceId(PieceId id);

    /**
     * @brief Converts a piece id into its position in m_pieces.
     * @param id The id of the piece.
     * @return The position of the piece in m_pieces.
     * @throws std::out_of_range If the id does not exist.
     */
    static std::size_t ToStorageIndex(PieceId id);

    /**
     * @brief Gets a piece that can be changed.
     * @param id The id of the piece.
     * @return The piece.
     * @throws std::out_of_range If the id does not exist.
     */
    Piece& GetPieceRef(PieceId id);

    /**
     * @brief Gets a piece, read only.
     * @param id The id of the piece.
     * @return The piece.
     * @throws std::out_of_range If the id does not exist.
     */
    const Piece& GetPieceRef(PieceId id) const;

    /**
     * @brief Computes where a piece would arrive with a dice value.
     * @param piece The piece to move.
     * @param diceValue The rolled value.
     * @return The start progress for a piece in its base, otherwise its progress plus the dice value.
     */
    static int ComputeTargetProgress(const Piece& piece, int diceValue);

    /**
     * @brief Tells whether a piece of a color already has a progress.
     * @param color The color of the pieces to check.
     * @param targetProgress The progress to look for.
     * @return true if a piece of the color is already there.
     */
    bool IsOccupiedByOwnPiece(EColor color, int targetProgress) const;

    /**
     * @brief Finds an opponent's piece on a track square.
     * @param movingColor The color of the moving piece; its own pieces are ignored.
     * @param trackSquare The track square to look at.
     * @return The id of the opponent's piece, or nothing if the square is free or not on the track.
     */
    std::optional<PieceId> FindOpponentOnTrackSquare(EColor movingColor, int trackSquare) const;

    std::vector<Piece> m_pieces; ///< All the pieces, grouped by color in the order of EColor.
};
