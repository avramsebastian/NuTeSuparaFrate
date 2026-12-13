#pragma once

#include "IGameListener.h"

#include <string>
#include <vector>

class MockListener : public IGameListener
{
public:
    struct Event
    {
        std::string type;
        EColor color = EColor::Red;
        PieceId pieceId = { EColor::Red, 0 };
        int intValue = 0;
    };

    void OnDiceRolled(EColor player, int diceValue) override
    {
        m_events.push_back({ "DiceRolled", player, {}, diceValue });
        ++m_diceRolledCount;
    }

    void OnPieceMoved(PieceId id, int newProgress) override
    {
        m_events.push_back({ "PieceMoved", id.color, id, newProgress });
        ++m_pieceMovedCount;
    }

    void OnPieceCaptured(PieceId capturedId) override
    {
        m_events.push_back({ "PieceCaptured", capturedId.color, capturedId, 0 });
        ++m_pieceCapturedCount;
    }

    void OnTurnChanged(EColor newPlayer) override
    {
        m_events.push_back({ "TurnChanged", newPlayer, {}, 0 });
        ++m_turnChangedCount;
    }

    void OnGameOver(EColor winner) override
    {
        m_events.push_back({ "GameOver", winner, {}, 0 });
        ++m_gameOverCount;
    }

    const std::vector<Event>& GetEvents() const { return m_events; }
    int GetEventCount() const { return static_cast<int>(m_events.size()); }

    int GetDiceRolledCount() const { return m_diceRolledCount; }
    int GetPieceMovedCount() const { return m_pieceMovedCount; }
    int GetPieceCapturedCount() const { return m_pieceCapturedCount; }
    int GetTurnChangedCount() const { return m_turnChangedCount; }
    int GetGameOverCount() const { return m_gameOverCount; }

private:
    std::vector<Event> m_events;
    int m_diceRolledCount = 0;
    int m_pieceMovedCount = 0;
    int m_pieceCapturedCount = 0;
    int m_turnChangedCount = 0;
    int m_gameOverCount = 0;
};
