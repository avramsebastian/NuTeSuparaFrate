#pragma once

#include <QtWidgets/QMainWindow>
#include <memory>

#include "ui_NuTeSuparaFrateUI.h"
#include "IGame.h"
#include "IGameListener.h"

class QStackedWidget;
class QLabel;
class BoardWidget;

class NuTeSuparaFrateUI : public QMainWindow, public IGameListener
{
    Q_OBJECT

public:
    NuTeSuparaFrateUI(QWidget* parent = nullptr);
    ~NuTeSuparaFrateUI() override;

    int selectedPlayerCount() const;

    void OnDiceRolled(EColor player, int diceValue) override;
    void OnPieceMoved(PieceId id, int newProgress) override;
    void OnPieceCaptured(PieceId capturedId) override;
    void OnTurnChanged(EColor newPlayer) override;
    void OnGameOver(EColor winner) override;

private:
    Ui::NuTeSuparaFrateUIClass ui;

    QStackedWidget* m_pages = nullptr;
    QLabel* m_gameInfoLabel = nullptr;
    QLabel* m_diceLabel = nullptr;
    QLabel* m_statusLabel = nullptr;

    BoardWidget* m_boardWidget = nullptr;

    std::unique_ptr<IGame> m_game;
    bool m_listenerRegistered = false;

    int m_selectedPlayerCount = 2;

    void createStartMenu();
    void startGame();

    QString colorToString(EColor color) const;
};
