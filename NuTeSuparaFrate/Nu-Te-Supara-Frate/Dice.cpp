#include "Dice.h"

#include "BoardConstants.h"

Dice::Dice()
    : m_engine(std::random_device{}())
    , m_distribution(BoardConstants::kMinDiceValue, BoardConstants::kMaxDiceValue)
{
}

Dice::Dice(unsigned int seed)
    : m_engine(seed)
    , m_distribution(BoardConstants::kMinDiceValue, BoardConstants::kMaxDiceValue)
{
}

int Dice::Roll()
{
    return m_distribution(m_engine);
}
