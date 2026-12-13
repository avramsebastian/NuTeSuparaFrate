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

class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BoardWidget(QWidget* parent = nullptr);

    void setGame(IGame* game);
    void setDiceValue(int value);

signals:
    void moveMessage(const QString& message);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    void drawBoard(QPainter& painter);
    void drawDice(QPainter& painter);
    void drawPieces(QPainter& painter);
    void drawPiece(QPainter& painter, const QPointF& position, const QColor& color, int pieceId, bool isMovable);

    qreal boardSide() const;
    QPointF boardOrigin() const;
    qreal cellSize() const;
    qreal pieceRadius() const;

    QPointF piecePosition(const IPiece& piece) const;
    QPointF basePiecePosition(EColor color, int pieceIndex) const;
    QPointF homePiecePosition(EColor color, int homeSquare) const;
    QPointF trackPosition(int square) const;
    void initializeTrackPositions();

    static QPoint homeGridCell(EColor color, int homeSquare);
    static QColor pieceColor(EColor color);
    static int toPieceId(EColor color, int pieceIndex);
    static QString moveResultToString(EMoveResult result);

    std::array<QPointF, BoardConstants::kTrackLength> m_trackPositions;

    IGame* m_game = nullptr;

    int m_diceValue = 0;
    int m_selectedPiece = -1;
};
