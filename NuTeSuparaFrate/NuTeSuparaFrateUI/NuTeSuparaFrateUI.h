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
class QVBoxLayout;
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
    QWidget* createModeMenu();
    QWidget* createPlayerCountMenu();
    QWidget* createDifficultyMenu();
    QVBoxLayout* createMenuLayout(QWidget* menuPage, const QString& subtitle);
    QPushButton* createBackButton();
    QWidget* createGamePage();
    QWidget* createInfoPanel();

    void startGame(int playerCount, EPlayerType opponentType);
    void rollDice();
    void playComputerTurn();
    void showPlayers();
    void updateTurnControls();

    QString playerName(EColor player) const;

    static QString colorToString(EColor color);
    static QString playerTypeToString(EPlayerType playerType);

    Ui::NuTeSuparaFrateUIClass ui;

    QStackedWidget* m_pages = nullptr;
    QWidget* m_modeMenu = nullptr;
    QWidget* m_playerCountMenu = nullptr;
    QWidget* m_difficultyMenu = nullptr;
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
    bool m_isComputerTurnScheduled = false;
};
