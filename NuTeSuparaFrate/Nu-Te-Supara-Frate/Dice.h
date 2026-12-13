#pragma once

#include "IDice.h"

#include <random>

class Dice : public IDice
{
public:
    Dice();

    explicit Dice(unsigned int seed);

    int Roll() override;

private:
    std::mt19937 m_engine;
    std::uniform_int_distribution<int> m_distribution;
};
