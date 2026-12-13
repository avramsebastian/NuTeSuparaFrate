#pragma once

#include "EColor.h"
#include "PieceId.h"

/**
 * @file IGameListener.h
 * @brief Declares the IGameListener interface.
 */

/**
 * @brief Receives the events of a game.
 *
 * This is the observer interface of the Observer design pattern. A listener is registered
 * with IGame::AddListener and is notified after every change of the game, so the UI never
 * has to ask the game whether something changed.
 */
class IGameListener
{
public:
    /**
     * @brief Virtual destructor, so a listener can be destroyed through this interface.
     */
    virtual ~IGameListener() = default;

    /**
     * @brief Called after a player rolls the dice.
     * @param player The player who rolled.
     * @param diceValue The rolled value.
     */
    virtual void OnDiceRolled(EColor player, int diceValue) = 0;

    /**
     * @brief Called after a piece moves.
     * @param id The id of the piece that moved.
     * @param newProgress The progress of the piece after the move.
     */
    virtual void OnPieceMoved(PieceId id, int newProgress) = 0;

    /**
     * @brief Called after a piece is captured and sent back to its base, right after OnPieceMoved.
     * @param capturedId The id of the captured piece.
     */
    virtual void OnPieceCaptured(PieceId capturedId) = 0;

    /**
     * @brief Called when the turn passes to another player.
     *
     * It is not called when the same player gets an extra turn after rolling a 6.
     * @param newPlayer The player whose turn begins.
     */
    virtual void OnTurnChanged(EColor newPlayer) = 0;

    /**
     * @brief Called when a player brings all their pieces home and wins.
     * @param winner The winning player.
     */
    virtual void OnGameOver(EColor winner) = 0;
};
