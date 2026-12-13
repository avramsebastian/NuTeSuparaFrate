#pragma once

/**
 * @file IDice.h
 * @brief Declares the IDice interface.
 */

/**
 * @brief A dice that the game rolls on every turn.
 *
 * Game receives the dice through its constructor, so tests can replace the real Dice
 * with a dice that returns known values.
 */
class IDice
{
public:
    /**
     * @brief Virtual destructor, so a dice can be destroyed through this interface.
     */
    virtual ~IDice() = default;

    /**
     * @brief Rolls the dice.
     * @return The rolled value; Game accepts only values from 1 to 6.
     */
    virtual int Roll() = 0;
};
