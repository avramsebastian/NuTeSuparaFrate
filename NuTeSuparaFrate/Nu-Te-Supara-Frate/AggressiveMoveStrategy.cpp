#include "AggressiveMoveStrategy.h"

#include "EPieceState.h"

#include <stdexcept>

int AggressiveMoveStrategy::ChoosePiece(const IBoard& board, EColor player, int diceValue, const std::vector<int>& movablePieces)
{
    if (movablePieces.empty())
    {
        throw std::invalid_argument("AggressiveMoveStrategy: there is no piece to move");
    }

    for (int pieceIndex : movablePieces)
    {
        if (board.CheckMove({ player, pieceIndex }, diceValue) == EMoveResult::Captured)
        {
            return pieceIndex;
        }
    }

    for (int pieceIndex : movablePieces)
    {
        if (board.GetPiece({ player, pieceIndex }).GetState() == EPieceState::InBase)
        {
            return pieceIndex;
        }
    }

    return movablePieces.front();
}
