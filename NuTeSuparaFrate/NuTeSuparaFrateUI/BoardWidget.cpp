#include "BoardWidget.h"

#include <QPaintEvent>
#include <QMouseEvent>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QRectF>
#include <QPolygonF>
#include <QLineF>

#include "IGame.h"
#include "IPiece.h"
#include "PieceId.h"
#include "EPieceState.h"

#include <algorithm>

using namespace BoardConstants;

namespace
{
    constexpr int kGridCellCount = 13;
    constexpr int kBaseCellCount = 5;
    constexpr int kBaseInnerCellCount = 4;
    constexpr qreal kPieceRadiusFactor = 0.28;
    constexpr qreal kClickRadiusFactor = 1.8;

    const std::array<QColor, kColorCount> kPieceColors = {
        QColor(220, 40, 40),
        QColor(40, 100, 220),
        QColor(40, 170, 70),
        QColor(245, 210, 40)
    };

    const std::array<QPoint, kColorCount> kBaseCorners = {
        QPoint(0, 0),
        QPoint(8, 0),
        QPoint(8, 8),
        QPoint(0, 8)
    };

    const std::array<QPoint, kColorCount> kStartCells = {
        QPoint(1, 5),
        QPoint(7, 1),
        QPoint(11, 7),
        QPoint(5, 11)
    };

    struct CenterTriangle
    {
        EColor color;
        QPointF firstCorner;
        QPointF secondCorner;
    };

    const std::array<CenterTriangle, kColorCount> kCenterTriangles = { {
        { EColor::Blue, QPointF(5, 5), QPointF(8, 5) },
        { EColor::Green, QPointF(8, 5), QPointF(8, 8) },
        { EColor::Yellow, QPointF(8, 8), QPointF(5, 8) },
        { EColor::Red, QPointF(5, 8), QPointF(5, 5) }
    } };

    const QPointF kInvalidPosition(-1, -1);

    bool IsValidColor(EColor color)
    {
        const int colorIndex = static_cast<int>(color);
        return colorIndex >= 0 && colorIndex < kColorCount;
    }
}

BoardWidget::BoardWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(500, 500);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    initializeTrackPositions();
}

void BoardWidget::initializeTrackPositions()
{
    const std::array<QPoint, kTrackLength> gridPositions = { {
            { 5, 1 },
            { 5, 2 },
            { 5, 3 },
            { 5, 4 },
            { 4, 5 },
            { 3, 5 },
            { 2, 5 },
            { 1, 5 },
            { 0, 5 },
            { 0, 7 },
            { 1, 7 },
            { 2, 7 },
            { 3, 7 },
            { 4, 7 },
            { 5, 8 },
            { 5, 9 },
            { 5, 10 },
            { 5, 11 },
            { 5, 12 },
            { 7, 12 },
            { 7, 11 },
            { 7, 10 },
            { 7, 9 },
            { 7, 8 },
            { 8, 7 },
            { 9, 7 },
            { 10, 7 },
            { 11, 7 },
            { 12, 7 },
            { 12, 5 },
            { 11, 5 },
            { 10, 5 },
            { 9, 5 },
            { 8, 5 },
            { 7, 4 },
            { 7, 3 },
            { 7, 2 },
            { 7, 1 },
            { 7, 0 },
            { 5, 0 }
        } };

    for (int square = 0; square < kTrackLength; ++square)
    {
        const int row = gridPositions[square].x();
        const int col = gridPositions[square].y();

        m_trackPositions[square] = QPointF(
            (col + 0.5) / kGridCellCount,
            (row + 0.5) / kGridCellCount
        );
    }
}

qreal BoardWidget::boardSide() const
{
    return qMin(width(), height());
}

QPointF BoardWidget::boardOrigin() const
{
    const qreal side = boardSide();
    return QPointF((width() - side) / 2.0, (height() - side) / 2.0);
}

qreal BoardWidget::cellSize() const
{
    return boardSide() / kGridCellCount;
}

qreal BoardWidget::pieceRadius() const
{
    return cellSize() * kPieceRadiusFactor;
}

QPointF BoardWidget::trackPosition(int square) const
{
    if (square < 0 || square >= kTrackLength)
    {
        return kInvalidPosition;
    }

    const qreal side = boardSide();
    return boardOrigin() + QPointF(
        m_trackPositions[square].x() * side,
        m_trackPositions[square].y() * side
    );
}

void BoardWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBoard(painter);
    drawDice(painter);
    drawPieces(painter);
}

void BoardWidget::drawBoard(QPainter& painter)
{
    painter.save();

    const qreal side = boardSide();
    const qreal cell = cellSize();

    painter.translate(boardOrigin());

    painter.fillRect(
        QRectF(0, 0, side, side),
        QColor(245, 245, 245)
    );

    for (int colorIndex = 0; colorIndex < kColorCount; ++colorIndex)
    {
        const QPoint corner = kBaseCorners[colorIndex];

        painter.setBrush(kPieceColors[colorIndex]);
        painter.setPen(QPen(Qt::black, 1.5));
        painter.drawRect(QRectF(
            corner.x() * cell,
            corner.y() * cell,
            cell * kBaseCellCount,
            cell * kBaseCellCount
        ));

        painter.setBrush(Qt::white);
        painter.setPen(QPen(Qt::black, 1.5));
        painter.drawRoundedRect(QRectF(
            (corner.x() + 1) * cell,
            (corner.y() + 1) * cell,
            cell * kBaseInnerCellCount,
            cell * kBaseInnerCellCount
        ), 5, 5);
    }

    auto drawCell = [&](int row, int col, const QColor& color)
        {
            painter.setBrush(color);
            painter.setPen(QPen(Qt::black, 1));
            painter.drawRect(QRectF(col * cell, row * cell, cell, cell));
        };

    for (int row = 0; row <= 4; ++row)
    {
        drawCell(row, 5, Qt::white);
        drawCell(row, 7, Qt::white);
    }

    for (int col = 0; col <= 4; ++col)
    {
        drawCell(5, col, Qt::white);
        drawCell(7, col, Qt::white);
    }

    for (int col = 8; col <= 12; ++col)
    {
        drawCell(5, col, Qt::white);
        drawCell(7, col, Qt::white);
    }

    for (int row = 8; row <= 12; ++row)
    {
        drawCell(row, 5, Qt::white);
        drawCell(row, 7, Qt::white);
    }

    drawCell(0, 6, Qt::white);
    drawCell(6, 0, Qt::white);
    drawCell(6, 12, Qt::white);
    drawCell(12, 6, Qt::white);

    for (int colorIndex = 0; colorIndex < kColorCount; ++colorIndex)
    {
        const QPoint startCell = kStartCells[colorIndex];
        drawCell(startCell.y(), startCell.x(), kPieceColors[colorIndex]);
    }

    for (int colorIndex = 0; colorIndex < kColorCount; ++colorIndex)
    {
        for (int homeSquare = 0; homeSquare < kHomeLength; ++homeSquare)
        {
            const QPoint homeCell = homeGridCell(static_cast<EColor>(colorIndex), homeSquare);
            drawCell(homeCell.y(), homeCell.x(), kPieceColors[colorIndex]);
        }
    }

    painter.setPen(QPen(Qt::black, 1));
    const QPointF center(6.5 * cell, 6.5 * cell);
    for (const CenterTriangle& triangle : kCenterTriangles)
    {
        QPolygonF polygon;
        polygon << triangle.firstCorner * cell << triangle.secondCorner * cell << center;

        painter.setBrush(pieceColor(triangle.color));
        painter.drawPolygon(polygon);
    }

    painter.restore();
}

void BoardWidget::setGame(IGame* game)
{
    m_game = game;
    m_selectedPiece = -1;
    update();
}

QColor BoardWidget::pieceColor(EColor color)
{
    if (!IsValidColor(color))
    {
        return Qt::black;
    }
    return kPieceColors[static_cast<int>(color)];
}

int BoardWidget::toPieceId(EColor color, int pieceIndex)
{
    return static_cast<int>(color) * kPiecesPerPlayer + pieceIndex;
}

void BoardWidget::drawPiece(QPainter& painter, const QPointF& position, const QColor& color, int pieceId, bool isMovable)
{
    const qreal radius = pieceRadius();

    painter.save();

    if (isMovable)
    {
        painter.setPen(QPen(QColor(46, 204, 113), 4));
    }
    else if (m_selectedPiece == pieceId)
    {
        painter.setPen(QPen(Qt::black, 4));
    }
    else
    {
        painter.setPen(QPen(Qt::black, 1.5));
    }

    painter.setBrush(color);
    painter.drawEllipse(position, radius, radius);

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(255, 255, 255, 100));

    painter.drawEllipse(
        QPointF(
            position.x() - radius * 0.3,
            position.y() - radius * 0.3
        ),
        radius * 0.25,
        radius * 0.25
    );

    painter.restore();
}

QPointF BoardWidget::basePiecePosition(EColor color, int pieceIndex) const
{
    if (!IsValidColor(color) || pieceIndex < 0 || pieceIndex >= kPiecesPerPlayer)
    {
        return kInvalidPosition;
    }

    const qreal cell = cellSize();
    const QPointF origin = boardOrigin();
    const QPoint corner = kBaseCorners[static_cast<int>(color)];

    const QRectF inner(
        origin.x() + (corner.x() + 1) * cell,
        origin.y() + (corner.y() + 1) * cell,
        cell * kBaseInnerCellCount,
        cell * kBaseInnerCellCount
    );

    const qreal horizontalFactor = pieceIndex % 2 == 0 ? 0.28 : 0.72;
    const qreal verticalFactor = pieceIndex < 2 ? 0.28 : 0.72;

    return QPointF(
        inner.left() + inner.width() * horizontalFactor,
        inner.top() + inner.height() * verticalFactor
    );
}

QPoint BoardWidget::homeGridCell(EColor color, int homeSquare)
{
    switch (color)
    {
    case EColor::Red:
        return QPoint(1 + homeSquare, 6);
    case EColor::Blue:
        return QPoint(6, 1 + homeSquare);
    case EColor::Green:
        return QPoint(8 + homeSquare, 6);
    case EColor::Yellow:
        return QPoint(6, 8 + homeSquare);
    }
    return QPoint(-1, -1);
}

QPointF BoardWidget::homePiecePosition(EColor color, int homeSquare) const
{
    if (!IsValidColor(color) || homeSquare < 0 || homeSquare >= kHomeLength)
    {
        return kInvalidPosition;
    }

    const qreal cell = cellSize();
    const QPoint homeCell = homeGridCell(color, homeSquare);

    return boardOrigin() + QPointF(
        (homeCell.x() + 0.5) * cell,
        (homeCell.y() + 0.5) * cell
    );
}

QPointF BoardWidget::piecePosition(const IPiece& piece) const
{
    switch (piece.GetState())
    {
    case EPieceState::InBase:
        return basePiecePosition(piece.GetColor(), piece.GetIndex());

    case EPieceState::OnTrack:
        return trackPosition(piece.GetTrackSquare());

    case EPieceState::InHome:
        return homePiecePosition(piece.GetColor(), piece.GetHomeSquare());
    }

    return kInvalidPosition;
}

void BoardWidget::drawPieces(QPainter& painter)
{
    if (!m_game)
    {
        return;
    }

    const EColor currentPlayer = m_game->GetCurrentPlayer();
    const std::vector<int> movablePieces = m_game->GetMovablePieces();

    for (int colorIndex = 0; colorIndex < kColorCount; ++colorIndex)
    {
        const EColor color = static_cast<EColor>(colorIndex);

        for (int pieceIndex = 0; pieceIndex < kPiecesPerPlayer; ++pieceIndex)
        {
            const IPiece& piece = m_game->GetPiece({ color, pieceIndex });
            const QPointF position = piecePosition(piece);

            if (position.x() < 0 || position.y() < 0)
            {
                continue;
            }

            const bool isMovable = color == currentPlayer
                && std::find(movablePieces.begin(), movablePieces.end(), pieceIndex) != movablePieces.end();

            drawPiece(painter, position, pieceColor(color), toPieceId(color, pieceIndex), isMovable);
        }
    }
}

void BoardWidget::mousePressEvent(QMouseEvent* event)
{
    if (!m_game)
    {
        return;
    }

    if (m_game->IsComputerTurn())
    {
        emit moveMessage("Wait for the computer to play.");
        return;
    }

    const std::vector<int> movablePieces = m_game->GetMovablePieces();
    if (movablePieces.empty())
    {
        emit moveMessage("No piece can move. Roll the dice.");
        return;
    }

    const QPointF click = event->position();
    const EColor currentPlayer = m_game->GetCurrentPlayer();
    const qreal clickRadius = pieceRadius() * kClickRadiusFactor;

    m_selectedPiece = -1;

    for (int pieceIndex : movablePieces)
    {
        const IPiece& piece = m_game->GetPiece({ currentPlayer, pieceIndex });
        const QPointF position = piecePosition(piece);

        if (position.x() < 0 || position.y() < 0)
        {
            continue;
        }

        if (QLineF(click, position).length() <= clickRadius)
        {
            m_selectedPiece = toPieceId(currentPlayer, pieceIndex);

            const EMoveResult result = m_game->MovePiece(pieceIndex);
            emit moveMessage(moveResultToString(result));

            if (!IsSuccessfulMove(result))
            {
                m_selectedPiece = -1;
            }

            update();
            return;
        }
    }

    emit moveMessage("Select a piece highlighted in green.");
    update();
}

void BoardWidget::setDiceValue(int value)
{
    if (!IsValidDiceValue(value))
    {
        return;
    }

    m_diceValue = value;
    update();
}

void BoardWidget::drawDice(QPainter& painter)
{
    if (!IsValidDiceValue(m_diceValue))
    {
        return;
    }

    const qreal side = boardSide();
    const qreal diceSize = side / 15.0 * 1.8;
    const QPointF center = boardOrigin() + QPointF(side / 2.0, side / 2.0);

    const QRectF diceRect(
        center.x() - diceSize / 2.0,
        center.y() - diceSize / 2.0,
        diceSize,
        diceSize
    );

    painter.save();

    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(Qt::white);
    painter.drawRoundedRect(diceRect, 8, 8);

    const qreal margin = diceSize * 0.25;

    const QPointF topLeft(diceRect.left() + margin, diceRect.top() + margin);
    const QPointF topRight(diceRect.right() - margin, diceRect.top() + margin);
    const QPointF middleLeft(diceRect.left() + margin, center.y());
    const QPointF middleRight(diceRect.right() - margin, center.y());
    const QPointF bottomLeft(diceRect.left() + margin, diceRect.bottom() - margin);
    const QPointF bottomRight(diceRect.right() - margin, diceRect.bottom() - margin);

    std::vector<QPointF> dots;
    switch (m_diceValue)
    {
    case 1:
        dots = { center };
        break;
    case 2:
        dots = { topLeft, bottomRight };
        break;
    case 3:
        dots = { topLeft, center, bottomRight };
        break;
    case 4:
        dots = { topLeft, topRight, bottomLeft, bottomRight };
        break;
    case 5:
        dots = { topLeft, topRight, center, bottomLeft, bottomRight };
        break;
    case 6:
        dots = { topLeft, topRight, middleLeft, middleRight, bottomLeft, bottomRight };
        break;
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);

    const qreal dotRadius = diceSize * 0.07;
    for (const QPointF& dot : dots)
    {
        painter.drawEllipse(dot, dotRadius, dotRadius);
    }

    painter.restore();
}

QString BoardWidget::moveResultToString(EMoveResult result)
{
    switch (result)
    {
    case EMoveResult::Moved:
        return "The piece was moved.";

    case EMoveResult::Captured:
        return "Nice move! You captured a piece.";

    case EMoveResult::InvalidPieceId:
        return "Move rejected: invalid piece.";

    case EMoveResult::InvalidDiceValue:
        return "Move rejected: the dice value is invalid.";

    case EMoveResult::NeedsSixToLeaveBase:
        return "Move rejected: you need a 6 to leave the base.";

    case EMoveResult::BlockedByOwnPiece:
        return "Move rejected: the square is blocked by your own piece.";

    case EMoveResult::OvershootsHome:
        return "Move rejected: you need the exact value to reach the end.";
    }

    return "Unknown move.";
}
