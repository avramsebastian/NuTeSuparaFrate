#include "RandomMoveStrategy.h"

#include <cstddef>
#include <stdexcept>

RandomMoveStrategy::RandomMoveStrategy()
    : m_engine(std::random_device{}())
{
}

RandomMoveStrategy::RandomMoveStrategy(unsigned int seed)
    : m_engine(seed)
{
}

int RandomMoveStrategy::ChoosePiece(const IBoard&, EColor, int, const std::vector<int>& movablePieces)
{
    if (movablePieces.empty())
    {
        throw std::invalid_argument("RandomMoveStrategy: there is no piece to move");
    }

    std::uniform_int_distribution<std::size_t> pickIndex(0, movablePieces.size() - 1);
    return movablePieces[pickIndex(m_engine)];
}
