#pragma once

#include <QWidget>
#include <QPainter>
#include <QPoint>
#include <QPointF>
#include <QMouseEvent>
#include <QString>
#include <array>

#include "BoardConstants.h"
#include "EColor.h"
#include "EMoveResult.h"

class IGame;
class IPiece;

/**
 * @file BoardWidget.h
 * @brief Declares the BoardWidget class.
 */

/**
 * @brief Draws the board, the dice and the pieces, and lets a human player move a piece by clicking it.
 *
 * The widget only reads the game through IGame and sends the clicks to IGame::MovePiece;
 * it contains no game rules. The board is a square grid of 13 x 13 cells that is scaled
 * to the size of the widget.
 */
class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Creates an empty board widget.
     * @param parent The parent widget.
     */
    explicit BoardWidget(QWidget* parent = nullptr);

    /**
     * @brief Sets the game that is drawn and redraws the board.
     * @param game The game; the widget does not own it.
     */
    void setGame(IGame* game);

    /**
     * @brief Sets the dice value drawn in the middle of the board.
     * @param value The rolled value; values outside 1 to 6 are ignored.
     */
    void setDiceValue(int value);

signals:
    /**
     * @brief Sent after a click on the board, with a message for the player.
     * @param message The result of the move, or a hint about what the player can do.
     */
    void moveMessage(const QString& message);

protected:
    /**
     * @brief Draws the board, the dice and the pieces.
     * @param event The paint event.
     */
    void paintEvent(QPaintEvent* event) override;

    /**
     * @brief Moves the clicked piece of the current human player, if it can move.
     *
     * Clicks are ignored while a computer player plays.
     * @param event The mouse event with the position of the click.
     */
    void mousePressEvent(QMouseEvent* event) override;

private:
    /**
     * @brief Draws the bases, the track, the home columns and the center of the board.
     * @param painter The painter of the widget.
     */
    void drawBoard(QPainter& painter);

    /**
     * @brief Draws the last rolled value in the middle of the board.
     * @param painter The painter of the widget.
     */
    void drawDice(QPainter& painter);

    /**
     * @brief Draws the pieces of all the players, highlighting the pieces that can move.
     * @param painter The painter of the widget.
     */
    void drawPieces(QPainter& painter);

    /**
     * @brief Draws one piece.
     * @param painter The painter of the widget.
     * @param position The center of the piece, in pixels.
     * @param color The fill color.
     * @param pieceId The number of the piece, from toPieceId.
     * @param isMovable Whether the piece is highlighted as movable.
     */
    void drawPiece(QPainter& painter, const QPointF& position, const QColor& color, int pieceId, bool isMovable);

    /**
     * @brief Gets the side of the square board, in pixels.
     * @return The smaller of the width and the height of the widget.
     */
    qreal boardSide() const;

    /**
     * @brief Gets the top-left corner of the board, which is centered in the widget.
     * @return The corner, in pixels.
     */
    QPointF boardOrigin() const;

    /**
     * @brief Gets the side of one cell of the grid.
     * @return The side, in pixels.
     */
    qreal cellSize() const;

    /**
     * @brief Gets the radius of a piece.
     * @return The radius, in pixels.
     */
    qreal pieceRadius() const;

    /**
     * @brief Gets where a piece is drawn, from its state.
     * @param piece The piece.
     * @return The center of the piece, in pixels, or (-1, -1) if it cannot be placed.
     */
    QPointF piecePosition(const IPiece& piece) const;

    /**
     * @brief Gets where a piece is drawn inside its base.
     * @param color The color of the piece.
     * @param pieceIndex The index of the piece.
     * @return The center of the piece, in pixels, or (-1, -1) for invalid values.
     */
    QPointF basePiecePosition(EColor color, int pieceIndex) const;

    /**
     * @brief Gets where a piece is drawn in its home column.
     * @param color The color of the piece.
     * @param homeSquare The home square, from 0 to BoardConstants::kHomeLength - 1.
     * @return The center of the piece, in pixels, or (-1, -1) for invalid values.
     */
    QPointF homePiecePosition(EColor color, int homeSquare) const;

    /**
     * @brief Gets the center of a track square.
     * @param square The track square, from 0 to BoardConstants::kTrackLength - 1.
     * @return The center, in pixels, or (-1, -1) for an invalid square.
     */
    QPointF trackPosition(int square) const;

    /**
     * @brief Fills m_trackPositions with the grid cell of every track square.
     */
    void initializeTrackPositions();

    /**
     * @brief Gets the grid cell of a home square.
     * @param color The color of the home column.
     * @param homeSquare The home square.
     * @return The column and the row of the cell.
     */
    static QPoint homeGridCell(EColor color, int homeSquare);

    /**
     * @brief Gets the color used to draw the pieces of a player.
     * @param color The color of the player.
     * @return The fill color.
     */
    static QColor pieceColor(EColor color);

    /**
     * @brief Gives every piece on the board a different number.
     * @param color The color of the piece.
     * @param pieceIndex The index of the piece.
     * @return A number from 0 to 15.
     */
    static int toPieceId(EColor color, int pieceIndex);

    /**
     * @brief Gets the message shown to the player for the result of a move.
     * @param result The result of the move.
     * @return The message, in English.
     */
    static QString moveResultToString(EMoveResult result);

    std::array<QPointF, BoardConstants::kTrackLength> m_trackPositions; ///< The center of every track square, as a fraction of the board side.

    IGame* m_game = nullptr; ///< The game that is drawn; not owned.

    int m_diceValue = 0;      ///< The dice value that is drawn; 0 before the first roll.
    int m_selectedPiece = -1; ///< The number of the last moved piece, or -1 if there is none.
};
