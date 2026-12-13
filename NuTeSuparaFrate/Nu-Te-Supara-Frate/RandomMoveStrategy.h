#pragma once

#include "IMoveStrategy.h"

#include <random>

/**
 * @file RandomMoveStrategy.h
 * @brief Declares the RandomMoveStrategy class.
 */

/**
 * @brief Strategy of the easy computer player: moves a random piece.
 *
 * A concrete strategy of the Strategy design pattern, used for EPlayerType::EasyAI.
 */
class RandomMoveStrategy : public IMoveStrategy
{
public:
    /**
     * @brief Creates the strategy with a random seed.
     */
    RandomMoveStrategy();

    /**
     * @brief Creates the strategy with a fixed seed, so the choices can be repeated in tests.
     * @param seed The seed of the random number generator.
     */
    explicit RandomMoveStrategy(unsigned int seed);

    /**
     * @brief Chooses a random piece from the movable pieces.
     * @copydetails IMoveStrategy::ChoosePiece
     */
    int ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces) override;

private:
    std::mt19937 m_engine; ///< The random number generator.
};
