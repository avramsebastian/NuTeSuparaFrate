#pragma once

#include "IBoard.h"
#include "IDice.h"
#include "IGame.h"
#include "IMoveStrategy.h"

#include <array>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <vector>

/**
 * @file Game.h
 * @brief Declares the Game class.
 */

/**
 * @brief The implementation of IGame: turns, rules, notifications and computer players.
 *
 * Game uses three design patterns:
 * - @b Observer: it is the subject and notifies the registered IGameListener objects;
 * - @b Factory: IGame::Produce creates it, so the UI only knows the interface;
 * - @b Strategy: it is the context that keeps one IMoveStrategy for each computer player.
 *
 * The dice and the board are received through the constructor (dependency injection),
 * so tests can use mock objects.
 */
class Game : public IGame
{
public:
    /**
     * @brief Creates a game that is not started, with only human players.
     * @param dice The dice used on every turn; it can be shared with the caller.
     * @param board The board; the game becomes its owner.
     * @throws std::invalid_argument If the dice or the board is null.
     */
    Game(std::shared_ptr<IDice> dice, std::unique_ptr<IBoard> board);

    void Start(int playerCount) override;
    int RollDice() override;
    EMoveResult MovePiece(int pieceIndex) override;

    EGameState GetState() const override;
    EColor GetCurrentPlayer() const override;
    std::vector<EColor> GetPlayers() const override;
    std::vector<int> GetMovablePieces() const override;
    std::optional<EColor> GetWinner() const override;
    const IPiece& GetPiece(PieceId id) const override;

    void AddListener(IGameListener* listener) override;
    void RemoveListener(IGameListener* listener) override;

    void SetPlayerType(EColor player, EPlayerType playerType) override;
    EPlayerType GetPlayerType(EColor player) const override;
    bool IsComputerTurn() const override;
    void PlayComputerTurn() override;

    /**
     * @brief Sets who controls a player and the strategy used for it.
     *
     * Unlike SetPlayerType, the strategy is given by the caller; tests use it to inject
     * a mock strategy. It is not part of IGame, so the UI cannot use it.
     * @param player The color of the player.
     * @param playerType The type of the player.
     * @param strategy The strategy of a computer player; null for a human player.
     * @throws std::invalid_argument If the color is not valid, or if a human player gets
     *         a strategy or a computer player gets none.
     */
    void SetPlayerStrategy(EColor player, EPlayerType playerType, std::unique_ptr<IMoveStrategy> strategy);

private:
    /**
     * @brief Tells whether a game can be played with a number of players.
     * @param playerCount The number of players.
     * @return true if it is between kMinPlayerCount and kMaxPlayerCount.
     */
    static bool IsValidPlayerCount(int playerCount);

    /**
     * @brief Converts a color into a position in m_playerTypes and m_moveStrategies.
     * @param player The color.
     * @return A value from 0 to BoardConstants::kColorCount - 1.
     * @throws std::invalid_argument If the color is not valid.
     */
    static std::size_t ToColorIndex(EColor player);

    /**
     * @brief Creates the move strategy for a type of player.
     *
     * The only place that knows the concrete strategy classes.
     * @param playerType The type of the player.
     * @return Null for EPlayerType::Human, a RandomMoveStrategy for EPlayerType::EasyAI
     *         and an AggressiveMoveStrategy for EPlayerType::HardAI.
     * @throws std::invalid_argument If the type is not valid.
     */
    static std::unique_ptr<IMoveStrategy> CreateMoveStrategy(EPlayerType playerType);

    /**
     * @brief Checks that the game has started.
     * @throws std::logic_error If the game is in the EGameState::NotStarted state.
     */
    void ThrowIfNotStarted() const;

    /**
     * @brief Checks that the game is in a state.
     * @param expectedState The state the game must be in.
     * @param errorMessage The message of the exception.
     * @throws std::logic_error If the game is in another state.
     */
    void ThrowIfStateIsNot(EGameState expectedState, const char* errorMessage) const;

    /**
     * @brief Tells whether the current player plays again.
     * @return true if the last rolled value is 6.
     */
    bool HasExtraTurn() const;

    /**
     * @brief Ends the turn: the game waits for a roll, from the next player or, after a 6, from the same player.
     */
    void EndTurn();

    /**
     * @brief Ends the game.
     * @param winner The player who brought all their pieces home.
     */
    void FinishGame(EColor winner);

    /**
     * @brief Tells whether a listener is registered.
     * @param listener The listener to look for.
     * @return true if it is in m_listeners.
     */
    bool IsRegistered(const IGameListener* listener) const;

    /**
     * @brief Calls a notification on every registered listener.
     *
     * A listener removed during the notification is not called anymore.
     * @param notify The notification to send to each listener.
     */
    void NotifyListeners(const std::function<void(IGameListener&)>& notify) const;

    /**
     * @brief Sends the notifications of a dice roll.
     * @param player The player who rolled.
     * @param diceValue The rolled value.
     * @param canMove Whether the player can move a piece; if not, the end of the turn is also notified.
     */
    void NotifyDiceRolled(EColor player, int diceValue, bool canMove) const;

    /**
     * @brief Sends the notifications of a move: the move, the capture and the end of the turn.
     * @param player The player who moved.
     * @param movedPieceId The id of the piece that moved.
     * @param capturedPieceId The id of the captured piece, if there is one.
     */
    void NotifyPieceMoved(EColor player, PieceId movedPieceId, std::optional<PieceId> capturedPieceId) const;

    /**
     * @brief Notifies the end of a turn: the winner, or the next player if the turn changed.
     * @param playerWhoPlayed The player whose turn ended.
     */
    void NotifyEndOfTurn(EColor playerWhoPlayed) const;

    std::shared_ptr<IDice> m_dice;                ///< The dice rolled on every turn.
    std::unique_ptr<IBoard> m_board;              ///< The board with all the pieces.
    std::vector<EColor> m_players;                ///< The players in turn order.
    std::size_t m_currentPlayerIndex = 0;         ///< The position of the current player in m_players.
    EGameState m_state = EGameState::NotStarted;  ///< The state of the game.
    int m_diceValue = 0;                          ///< The last rolled value.
    std::optional<EColor> m_winner;               ///< The winner, once the game is finished.
    std::vector<IGameListener*> m_listeners;      ///< The registered listeners, which the game does not own.
    std::array<EPlayerType, BoardConstants::kColorCount> m_playerTypes{};                 ///< The type of each player, by color.
    std::array<std::unique_ptr<IMoveStrategy>, BoardConstants::kColorCount> m_moveStrategies; ///< The strategy of each computer player, by color; null for human players.
};
