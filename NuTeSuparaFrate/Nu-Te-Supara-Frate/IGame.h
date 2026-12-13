#pragma once

#include "BoardConstants.h"
#include "EColor.h"
#include "EGameState.h"
#include "EMoveResult.h"
#include "EPlayerType.h"
#include "IGameListener.h"
#include "IPiece.h"
#include "PieceId.h"

#include <memory>
#include <optional>
#include <vector>

/**
 * @file IGame.h
 * @brief Declares the IGame interface, the entry point of the game logic.
 */

/**
 * @brief A game of "Nu te supara, frate!".
 *
 * This is the only interface the UI uses to play. A game is created with Produce, started
 * with Start, and then played with RollDice and MovePiece by human players, or with
 * PlayComputerTurn by computer players. Every change is sent to the registered
 * IGameListener objects (Observer design pattern).
 *
 * Rules:
 * - the players take turns in the order of EColor;
 * - a piece leaves its base only with a 6;
 * - landing on an opponent's piece sends it back to its base;
 * - a 6 gives the same player an extra turn;
 * - the first player to bring all their pieces home wins.
 */
class IGame
{
public:
    static constexpr int kMinPlayerCount = 2;                         ///< Smallest number of players in a game.
    static constexpr int kMaxPlayerCount = BoardConstants::kColorCount; ///< Largest number of players in a game.

    /**
     * @brief Creates a new game (Factory Method).
     *
     * The caller gets only the interface; the game is built with a real dice and board.
     * @return A game in the EGameState::NotStarted state, with only human players.
     */
    static std::unique_ptr<IGame> Produce();

    /**
     * @brief Virtual destructor, so a game can be destroyed through this interface.
     */
    virtual ~IGame() = default;

    /**
     * @brief Starts a new game, with every piece in its base.
     *
     * The players are the first playerCount colors, in the order of EColor; Red plays first.
     * @param playerCount The number of players, from kMinPlayerCount to kMaxPlayerCount.
     * @throws std::invalid_argument If the number of players is not valid.
     */
    virtual void Start(int playerCount) = 0;

    /**
     * @brief Rolls the dice for the current player.
     *
     * If the player can move a piece, the game waits for the move. Otherwise the turn ends:
     * it passes to the next player, or stays with the same player after a 6.
     * @return The rolled value.
     * @throws std::logic_error If the game is not in the EGameState::WaitingForRoll state.
     * @throws std::out_of_range If the dice returns a value outside 1 to 6.
     */
    virtual int RollDice() = 0;

    /**
     * @brief Moves a piece of the current player with the rolled value.
     *
     * After a successful move the turn ends, or the game finishes if the player brought
     * all their pieces home.
     * @param pieceIndex The index of the piece to move.
     * @return The result of the move; if it is not successful, the game does not change
     *         and the player can choose another piece.
     * @throws std::logic_error If the game is not in the EGameState::WaitingForMove state.
     */
    virtual EMoveResult MovePiece(int pieceIndex) = 0;

    /**
     * @brief Gets the state of the game.
     * @return The current state.
     */
    virtual EGameState GetState() const = 0;

    /**
     * @brief Gets the player whose turn it is.
     * @return The color of the current player.
     * @throws std::logic_error If the game has not started.
     */
    virtual EColor GetCurrentPlayer() const = 0;

    /**
     * @brief Gets the players of the game.
     * @return The colors of the players in turn order; empty before Start.
     */
    virtual std::vector<EColor> GetPlayers() const = 0;

    /**
     * @brief Gets the pieces the current player can move with the rolled value.
     * @return The indexes of the movable pieces; empty if the game is not waiting for a move.
     */
    virtual std::vector<int> GetMovablePieces() const = 0;

    /**
     * @brief Gets the winner.
     * @return The winning player, or nothing if the game is not finished.
     */
    virtual std::optional<EColor> GetWinner() const = 0;

    /**
     * @brief Gets a piece, so it can be drawn.
     * @param id The id of the piece.
     * @return The piece, read only.
     * @throws std::out_of_range If the id does not exist.
     */
    virtual const IPiece& GetPiece(PieceId id) const = 0;

    /**
     * @brief Registers a listener that is notified about every change of the game.
     *
     * The game does not own the listener; it must be removed before it is destroyed.
     * Adding the same listener twice has no effect.
     * @param listener The listener to add.
     * @throws std::invalid_argument If the listener is null.
     */
    virtual void AddListener(IGameListener* listener) = 0;

    /**
     * @brief Unregisters a listener.
     * @param listener The listener to remove; nothing happens if it is not registered.
     */
    virtual void RemoveListener(IGameListener* listener) = 0;

    /**
     * @brief Sets who controls a player.
     *
     * The game creates the move strategy that matches the type (Strategy design pattern),
     * so the caller never sees the strategy classes. The type can be changed at any time,
     * also during a game.
     * @param player The color of the player.
     * @param playerType EPlayerType::Human, EPlayerType::EasyAI or EPlayerType::HardAI.
     * @throws std::invalid_argument If the color or the type is not valid.
     */
    virtual void SetPlayerType(EColor player, EPlayerType playerType) = 0;

    /**
     * @brief Gets who controls a player.
     * @param player The color of the player.
     * @return The type of the player; EPlayerType::Human unless SetPlayerType changed it.
     * @throws std::invalid_argument If the color is not valid.
     */
    virtual EPlayerType GetPlayerType(EColor player) const = 0;

    /**
     * @brief Tells whether the current player is controlled by the computer.
     * @return true if the game is in progress and the current player is a computer player.
     */
    virtual bool IsComputerTurn() const = 0;

    /**
     * @brief Plays the turn of the current computer player.
     *
     * Rolls the dice and, if a piece can move, moves the piece chosen by the player's
     * IMoveStrategy. The listeners are notified in the same way as for a human player.
     * @throws std::logic_error If it is not a computer player's turn, or if the strategy
     *         chooses a piece that cannot move.
     */
    virtual void PlayComputerTurn() = 0;
};
