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

/**
 * @file NuTeSuparaFrateUI.h
 * @brief Declares the NuTeSuparaFrateUI class, the main window of the application.
 */

/**
 * @brief The main window: the menus, the board and the game information.
 *
 * The window has four pages:
 * - the mode menu: Player vs Player or Player vs AI;
 * - the player count menu, for Player vs Player (2 to 4 players);
 * - the difficulty menu, for Player vs AI (Easy or Hard);
 * - the game page, with the board and the game information.
 *
 * The window uses the game only through IGame and is an IGameListener (Observer design
 * pattern): it updates the labels when the game notifies a change. It also plays the
 * turns of the computer player, after a short delay.
 */
class NuTeSuparaFrateUI : public QMainWindow, public IGameListener
{
    Q_OBJECT

public:
    /**
     * @brief Creates the window and shows the mode menu.
     * @param parent The parent widget.
     */
    NuTeSuparaFrateUI(QWidget* parent = nullptr);

    /**
     * @brief Unregisters the window from the game.
     */
    ~NuTeSuparaFrateUI() override;

    /**
     * @brief Gets the number of players chosen in the player count menu.
     * @return The number of players.
     */
    int selectedPlayerCount() const;

    /**
     * @brief Shows the rolled value on the board and in the game information.
     * @param player The player who rolled.
     * @param diceValue The rolled value.
     */
    void OnDiceRolled(EColor player, int diceValue) override;

    /**
     * @brief Redraws the board after a move.
     * @param id The id of the piece that moved.
     * @param newProgress The progress of the piece after the move.
     */
    void OnPieceMoved(PieceId id, int newProgress) override;

    /**
     * @brief Redraws the board and shows that a piece was captured.
     * @param capturedId The id of the captured piece.
     */
    void OnPieceCaptured(PieceId capturedId) override;

    /**
     * @brief Shows whose turn it is and, for a computer player, schedules its turn.
     * @param newPlayer The player whose turn begins.
     */
    void OnTurnChanged(EColor newPlayer) override;

    /**
     * @brief Shows the winner in the game information and in a message box.
     * @param winner The winning player.
     */
    void OnGameOver(EColor winner) override;

private:
    /**
     * @brief Creates the mode menu, with the Player vs Player and Player vs AI buttons.
     * @return The menu page.
     */
    QWidget* createModeMenu();

    /**
     * @brief Creates the player count menu, which starts a game with only human players.
     * @return The menu page.
     */
    QWidget* createPlayerCountMenu();

    /**
     * @brief Creates the difficulty menu, which starts a game against an easy or a hard computer player.
     * @return The menu page.
     */
    QWidget* createDifficultyMenu();

    /**
     * @brief Sets the style of a menu page and adds the title and a subtitle.
     * @param menuPage The menu page.
     * @param subtitle The text shown under the title.
     * @return The layout of the page, so the menu can add its buttons.
     */
    QVBoxLayout* createMenuLayout(QWidget* menuPage, const QString& subtitle);

    /**
     * @brief Creates a button that goes back to the mode menu.
     * @return The button.
     */
    QPushButton* createBackButton();

    /**
     * @brief Creates the game page, with the board and the information panel.
     * @return The game page.
     */
    QWidget* createGamePage();

    /**
     * @brief Creates the information panel: the players, the current player, the dice, the Roll the dice button and the status.
     * @return The panel.
     */
    QWidget* createInfoPanel();

    /**
     * @brief Creates and starts a new game, then shows the game page.
     *
     * Red is always a human player; Blue is controlled as given by opponentType.
     * @param playerCount The number of players.
     * @param opponentType The type of the Blue player: EPlayerType::Human for Player vs Player,
     *        EPlayerType::EasyAI or EPlayerType::HardAI for Player vs AI.
     */
    void startGame(int playerCount, EPlayerType opponentType);

    /**
     * @brief Rolls the dice for the current human player; called by the Roll the dice button.
     */
    void rollDice();

    /**
     * @brief Plays the turn of the current computer player; called by the timer started in updateTurnControls.
     */
    void playComputerTurn();

    /**
     * @brief Shows the number of players and the name of each player.
     */
    void showPlayers();

    /**
     * @brief Enables the Roll the dice button only on a human player's roll, and schedules the computer player's turn.
     */
    void updateTurnControls();

    /**
     * @brief Gets the name shown for a player, for example "Blue (Hard AI)".
     * @param player The color of the player.
     * @return The color, followed by the difficulty for a computer player.
     */
    QString playerName(EColor player) const;

    /**
     * @brief Gets the name of a color.
     * @param color The color.
     * @return The name, in English.
     */
    static QString colorToString(EColor color);

    /**
     * @brief Gets the name of a type of player.
     * @param playerType The type of player.
     * @return The name, in English.
     */
    static QString playerTypeToString(EPlayerType playerType);

    Ui::NuTeSuparaFrateUIClass ui; ///< The widgets generated from the Qt Designer file.

    QStackedWidget* m_pages = nullptr;         ///< Shows one page at a time.
    QWidget* m_modeMenu = nullptr;             ///< The mode menu page.
    QWidget* m_playerCountMenu = nullptr;      ///< The player count menu page.
    QWidget* m_difficultyMenu = nullptr;       ///< The difficulty menu page.
    QWidget* m_gamePage = nullptr;             ///< The game page.
    BoardWidget* m_boardWidget = nullptr;      ///< The board drawn on the game page.

    QLabel* m_playerCountLabel = nullptr;      ///< Shows the number of players.
    std::vector<QLabel*> m_playerLabels;       ///< One label for each color; only the players of the game are visible.
    QLabel* m_currentPlayerLabel = nullptr;    ///< Shows whose turn it is.
    QLabel* m_diceLabel = nullptr;             ///< Shows the last rolled value.
    QLabel* m_statusLabel = nullptr;           ///< Shows what happened and what the player can do.
    QPushButton* m_rollDiceButton = nullptr;   ///< Rolls the dice for a human player.

    std::unique_ptr<IGame> m_game;             ///< The current game; null before the first game.

    int m_selectedPlayerCount = IGame::kMinPlayerCount; ///< The number of players chosen in the player count menu.
    bool m_isComputerTurnScheduled = false;             ///< Whether a computer turn is already waiting for its timer.
};
