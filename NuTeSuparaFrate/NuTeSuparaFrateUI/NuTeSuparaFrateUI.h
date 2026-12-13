#pragma once

#include <QtWidgets/QMainWindow>
#include <memory>
#include <vector>

#include "ui_NuTeSuparaFrateUI.h"
#include "IGame.h"
#include "IGameListener.h"

class QStackedWidget;
class QLabel;
class QPushButton;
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
    QWidget* createStartMenu();
    QWidget* createGamePage();
    QWidget* createInfoPanel();

    void startGame();
    void rollDice();
    void showPlayers();
    void updateRollDiceButton();

    static QString colorToString(EColor color);

    Ui::NuTeSuparaFrateUIClass ui;

    QStackedWidget* m_pages = nullptr;
    QWidget* m_gamePage = nullptr;
    BoardWidget* m_boardWidget = nullptr;

    QLabel* m_playerCountLabel = nullptr;
    std::vector<QLabel*> m_playerLabels;
    QLabel* m_currentPlayerLabel = nullptr;
    QLabel* m_diceLabel = nullptr;
    QLabel* m_statusLabel = nullptr;
    QPushButton* m_rollDiceButton = nullptr;

    std::unique_ptr<IGame> m_game;

    int m_selectedPlayerCount = IGame::kMinPlayerCount;
};
