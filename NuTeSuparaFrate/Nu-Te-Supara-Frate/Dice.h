#pragma once

#include "IDice.h"

#include <random>

/**
 * @file Dice.h
 * @brief Declares the Dice class.
 */

/**
 * @brief A six-sided dice that returns random values from 1 to 6.
 */
class Dice : public IDice
{
public:
    /**
     * @brief Creates a dice with a random seed, so every game is different.
     */
    Dice();

    /**
     * @brief Creates a dice with a fixed seed, so the rolls can be repeated.
     * @param seed The seed of the random number generator.
     */
    explicit Dice(unsigned int seed);

    int Roll() override;

private:
    std::mt19937 m_engine;                             ///< The random number generator.
    std::uniform_int_distribution<int> m_distribution; ///< Turns the generated numbers into values from 1 to 6.
};
