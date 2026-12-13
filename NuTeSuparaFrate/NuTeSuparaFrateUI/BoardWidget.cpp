#include "BoardWidget.h"

#include <QPaintEvent>
#include <QMouseEvent>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QRectF>
#include <QPoint>
#include <QPolygonF>
#include <QLineF>
#include <QFont>

#include "IGame.h"
#include "IPiece.h"
#include "PieceId.h"
#include "EColor.h"
#include "EPieceState.h"


namespace
{
    const QColor red(220, 40, 40);
    const QColor green(40, 170, 70);
    const QColor blue(40, 100, 220);
    const QColor yellow(245, 210, 40);

    constexpr int BOARD_SIZE = 13;
    constexpr int TRACK_LENGTH = 40;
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

    const std::array<QPoint, TRACK_LENGTH> gridPositions = { {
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

    for (int i = 0; i < TRACK_LENGTH; ++i)
    {
        const int row = gridPositions[i].x();
        const int col = gridPositions[i].y();

        m_trackPositions[i] = QPointF(
            (col + 0.5) / BOARD_SIZE,
            (row + 0.5) / BOARD_SIZE
        );
    }
}




QPointF BoardWidget::trackPosition(int square) const
{
    if (square < 0 || square >= TRACK_LENGTH)
        return QPointF(-1, -1);

    const qreal size = qMin(width(), height());

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    return QPointF(
        offsetX + m_trackPositions[square].x() * size,
        offsetY + m_trackPositions[square].y() * size
    );
}



void BoardWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBoard(painter);
    drawDice(painter);
    drawPawns(painter);
}



void BoardWidget::drawBoard(QPainter& painter)
{
    painter.save();

    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    painter.translate(offsetX, offsetY);

    painter.fillRect(
        QRectF(0, 0, size, size),
        QColor(245, 245, 245)
    );


    auto drawBase = [&](int col, int row, const QColor& color)
        {
            QRectF base(
                col * cell,
                row * cell,
                cell * 5,
                cell * 5
            );

            painter.setBrush(color);
            painter.setPen(QPen(Qt::black, 1.5));
            painter.drawRect(base);

            QRectF inner(
                (col + 1) * cell,
                (row + 1) * cell,
                cell * 4,
                cell * 4
            );

            painter.setBrush(Qt::white);
            painter.setPen(QPen(Qt::black, 1.5));
            painter.drawRoundedRect(inner, 5, 5);
        };

    drawBase(0, 0, red);
    drawBase(8, 0, blue);
    drawBase(8, 8, green);
    drawBase(0, 8, yellow);



    auto drawCell = [&](int row, int col, const QColor& color)
        {
            QRectF square(
                col * cell,
                row * cell,
                cell,
                cell
            );

            painter.setBrush(color);
            painter.setPen(QPen(Qt::black, 1));
            painter.drawRect(square);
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



    drawCell(5, 1, red);
    drawCell(1, 7, blue);
    drawCell(7, 11, green);
    drawCell(11, 5, yellow);

    for (int col = 1; col <= 4; ++col)
        drawCell(6, col, red);

    for (int row = 1; row <= 4; ++row)
        drawCell(row, 6, blue);

    for (int col = 8; col <= 11; ++col)
        drawCell(6, col, green);

    for (int row = 8; row <= 11; ++row)
        drawCell(row, 6, yellow);



    QPolygonF triangle;

    painter.setPen(QPen(Qt::black, 1));

    triangle << QPointF(5 * cell, 5 * cell)
        << QPointF(8 * cell, 5 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(blue);
    painter.drawPolygon(triangle);


    triangle.clear();

    triangle << QPointF(8 * cell, 5 * cell)
        << QPointF(8 * cell, 8 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(green);
    painter.drawPolygon(triangle);

    triangle.clear();

    triangle << QPointF(8 * cell, 8 * cell)
        << QPointF(5 * cell, 8 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(yellow);
    painter.drawPolygon(triangle);

    triangle.clear();

    triangle << QPointF(5 * cell, 8 * cell)
        << QPointF(5 * cell, 5 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(red);
    painter.drawPolygon(triangle);

    painter.restore();
}



void BoardWidget::setGame(IGame* game)
{
    m_game = game;
    update();
}



QColor BoardWidget::getPawnColor(int colorIndex) const
{
    switch (colorIndex)
    {
    case 0:
        return QColor(220, 40, 40);

    case 1:
        return QColor(40, 100, 220);

    case 2:
        return QColor(40, 170, 70);

    case 3:
        return QColor(245, 210, 40);

    default:
        return Qt::black;
    }
}



void BoardWidget::drawPawn(
    QPainter& painter,
    const QPointF& position,
    const QColor& color,
    int pawnId,
    qreal radius,
    bool movable)
{
    painter.save();

    if (movable)
        painter.setPen(QPen(QColor(46, 204, 113), 4));
    else if (m_selectedPawn == pawnId)
        painter.setPen(QPen(Qt::black, 4));
    else
        painter.setPen(QPen(Qt::black, 1.5));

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


QPointF BoardWidget::basePawnPosition(
    int colorIndex,
    int pawnIndex) const
{
    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;


    const int rows[] = { 0, 0, 8, 8 };
    const int cols[] = { 0, 8, 8, 0 };

    if (colorIndex < 0 || colorIndex >= 4 ||
        pawnIndex < 0 || pawnIndex >= 4)
    {
        return QPointF(-1, -1);
    }

    QRectF inner(
        offsetX + (cols[colorIndex] + 1) * cell,
        offsetY + (rows[colorIndex] + 1) * cell,
        cell * 4,
        cell * 4
    );

    const QPointF positions[] = {
        {
            inner.left() + inner.width() * 0.28,
            inner.top() + inner.height() * 0.28
        },
        {
            inner.left() + inner.width() * 0.72,
            inner.top() + inner.height() * 0.28
        },
        {
            inner.left() + inner.width() * 0.28,
            inner.top() + inner.height() * 0.72
        },
        {
            inner.left() + inner.width() * 0.72,
            inner.top() + inner.height() * 0.72
        }
    };

    return positions[pawnIndex];
}


QPointF BoardWidget::homePawnPosition(
    int colorIndex,
    int homeSquare) const
{
    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    if (homeSquare < 0 || homeSquare > 3)
        return QPointF(-1, -1);

    int row = 0;
    int col = 0;

    switch (colorIndex)
    {
    case 0:
        row = 6;
        col = 1 + homeSquare;
        break;

    case 1:
        row = 1 + homeSquare;
        col = 6;
        break;

    case 2:
        row = 6;
        col = 8 + homeSquare;
        break;

    case 3:
        row = 8 + homeSquare;
        col = 6;
        break;

    default:
        return QPointF(-1, -1);
    }

    return QPointF(
        offsetX + (col + 0.5) * cell,
        offsetY + (row + 0.5) * cell
    );
}




void BoardWidget::drawPawns(QPainter& painter)
{
    if (!m_game)
        return;

    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;
    const qreal radius = cell * 0.28;

    const EColor currentPlayer = m_game->GetCurrentPlayer();

    const auto movablePieces = m_game->GetMovablePieces();

    for (int colorIndex = 0; colorIndex < 4; ++colorIndex)
    {
        const QColor color = getPawnColor(colorIndex);
        const EColor pawnColor = static_cast<EColor>(colorIndex);

        for (int pawnIndex = 0; pawnIndex < 4; ++pawnIndex)
        {
            const PieceId id{ pawnColor, pawnIndex };

            const IPiece& piece = m_game->GetPiece(id);

            const int pawnId = colorIndex * 4 + pawnIndex;

            const QPointF position = getPiecePosition(
                piece,
                colorIndex,
                pawnIndex
            );

            if (position.x() < 0 || position.y() < 0)
                continue;

            bool movable = false;

            if (pawnColor == currentPlayer)
            {
                for (int index : movablePieces)
                {
                    if (index == pawnIndex)
                    {
                        movable = true;
                        break;
                    }
                }
            }

            drawPawn(
                painter,
                position,
                color,
                pawnId,
                radius,
                movable
            );
        }
    }
}




void BoardWidget::mousePressEvent(QMouseEvent* event)
{
    if (!m_game)
        return;

    const QPointF click = event->position();

    const EColor currentPlayer = m_game->GetCurrentPlayer();
    const int colorIndex = static_cast<int>(currentPlayer);

    const auto movablePieces = m_game->GetMovablePieces();

    if (movablePieces.empty())
    {
        emit moveMessage(
            "Nu exista pioni disponibili. Arunca zarul."
        );
        return;
    }

    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;
    const qreal radius = cell * 0.28;

    m_selectedPawn = -1;

    for (int pawnIndex : movablePieces)
    {
        if (pawnIndex < 0 || pawnIndex >= 4)
            continue;

        const PieceId id{
            currentPlayer,
            pawnIndex
        };

        const IPiece& piece = m_game->GetPiece(id);

        const QPointF position = getPiecePosition(
            piece,
            colorIndex,
            pawnIndex
        );

        if (position.x() < 0 || position.y() < 0)
            continue;

        const qreal distance = QLineF(click, position).length();

        if (distance <= radius * 1.8)
        {
            m_selectedPawn = colorIndex * 4 + pawnIndex;

            const EMoveResult result =
                m_game->MovePiece(pawnIndex);

            emit moveMessage(moveResultToString(result));

            if (!IsSuccessfulMove(result))
            {
                m_selectedPawn = -1;
            }

            update();
            return;
        }
    }

    emit moveMessage(
        "Selecteaza un pion evidentiat cu verde."
    );

    update();
}

void BoardWidget::setDiceValue(int value)
{
    if (value < 1 || value > 6)
        return;

    m_diceValue = value;
    update();
}


void BoardWidget::drawDice(QPainter& painter)
{
    if (m_diceValue < 1 || m_diceValue > 6)
        return;

    const qreal size = qMin(width(), height());
    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;
    const qreal cell = size / 15.0;

    const qreal diceSize = cell * 1.8;

    const QPointF center(
        offsetX + size / 2.0,
        offsetY + size / 2.0
    );

    QRectF diceRect(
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

    const QPointF topLeft(
        diceRect.left() + margin,
        diceRect.top() + margin
    );

    const QPointF topRight(
        diceRect.right() - margin,
        diceRect.top() + margin
    );

    const QPointF middleLeft(
        diceRect.left() + margin,
        center.y()
    );

    const QPointF middleRight(
        diceRect.right() - margin,
        center.y()
    );

    const QPointF bottomLeft(
        diceRect.left() + margin,
        diceRect.bottom() - margin
    );

    const QPointF bottomRight(
        diceRect.right() - margin,
        diceRect.bottom() - margin
    );

    const QPointF middle(
        center.x(),
        center.y()
    );

    QPointF dots[6];
    int dotCount = 0;

    switch (m_diceValue)
    {
    case 1:
        dots[dotCount++] = middle;
        break;

    case 2:
        dots[dotCount++] = topLeft;
        dots[dotCount++] = bottomRight;
        break;

    case 3:
        dots[dotCount++] = topLeft;
        dots[dotCount++] = middle;
        dots[dotCount++] = bottomRight;
        break;

    case 4:
        dots[dotCount++] = topLeft;
        dots[dotCount++] = topRight;
        dots[dotCount++] = bottomLeft;
        dots[dotCount++] = bottomRight;
        break;

    case 5:
        dots[dotCount++] = topLeft;
        dots[dotCount++] = topRight;
        dots[dotCount++] = middle;
        dots[dotCount++] = bottomLeft;
        dots[dotCount++] = bottomRight;
        break;

    case 6:
        dots[dotCount++] = topLeft;
        dots[dotCount++] = topRight;
        dots[dotCount++] = middleLeft;
        dots[dotCount++] = middleRight;
        dots[dotCount++] = bottomLeft;
        dots[dotCount++] = bottomRight;
        break;
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::black);

    const qreal dotRadius = diceSize * 0.07;

    for (int i = 0; i < dotCount; ++i)
    {
        painter.drawEllipse(
            dots[i],
            dotRadius,
            dotRadius
        );
    }

    painter.restore();
}


QPointF BoardWidget::getPiecePosition(
    const IPiece& piece,
    int colorIndex,
    int pawnIndex) const
{
    switch (piece.GetState())
    {
    case EPieceState::InBase:
        return basePawnPosition(colorIndex, pawnIndex);

    case EPieceState::OnTrack:
        return trackPosition(piece.GetTrackSquare());

    case EPieceState::InHome:
        return homePawnPosition(
            colorIndex,
            piece.GetHomeSquare()
        );
    }

    return QPointF(-1, -1);
}

QString BoardWidget::moveResultToString(EMoveResult result) const
{
    switch (result)
    {
    case EMoveResult::Moved:
        return "Pionul a fost mutat cu succes!";

    case EMoveResult::Captured:
        return "Mutare reusita! Ai capturat un pion.";

    case EMoveResult::InvalidPieceId:
        return "Mutare respinsa: pion invalid.";

    case EMoveResult::InvalidDiceValue:
        return "Mutare respinsa: valoarea zarului este invalida.";

    case EMoveResult::NeedsSixToLeaveBase:
        return "Mutare respinsa: ai nevoie de 6 pentru a iesi din baza.";

    case EMoveResult::BlockedByOwnPiece:
        return "Mutare respinsa: casuta este blocata de propriul pion.";

    case EMoveResult::OvershootsHome:
        return "Mutare respinsa: trebuie sa obtii valoarea exacta pentru final.";

    default:
        return "Mutare necunoscuta.";
    }
}