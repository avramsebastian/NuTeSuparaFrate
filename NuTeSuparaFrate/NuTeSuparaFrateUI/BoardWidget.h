
#pragma once

#include <QWidget>
#include <QPainter>
#include <QPointF>
#include <QMouseEvent>
#include <QString>
#include <array>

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
    void drawTrack(QPainter& painter);
    void drawPawns(QPainter& painter);

    void drawPawn(
        QPainter& painter,
        const QPointF& position,
        const QColor& color,
        int pawnId,
        qreal radius,
        bool movable
    );

    QPointF basePawnPosition(int colorIndex, int pawnIndex) const;
    QPointF homePawnPosition(int colorIndex, int homeSquare) const;
    QPointF getPiecePosition(
        const IPiece& piece,
        int colorIndex,
        int pawnIndex
    ) const;

    QColor getPawnColor(int colorIndex) const;
    QString moveResultToString(EMoveResult result) const;

    void initializeTrackPositions();
    QPointF trackPosition(int square) const;

    std::array<QPointF, 40> m_trackPositions;

    IGame* m_game = nullptr;

    int m_diceValue = 0;
    int m_selectedPawn = -1;

    void drawDice(QPainter& painter);
};
