#include "Board.h"

#include "BoardConstants.h"

#include <cstddef>
#include <stdexcept>

using namespace BoardConstants;

Board::Board()
{
    m_pieces.reserve(kColorCount * kPiecesPerPlayer);
    for (int colorIndex = 0; colorIndex < kColorCount; ++colorIndex)
    {
        for (int pieceIndex = 0; pieceIndex < kPiecesPerPlayer; ++pieceIndex)
        {
            m_pieces.emplace_back(static_cast<EColor>(colorIndex), pieceIndex);
        }
    }
}

const IPiece& Board::GetPiece(PieceId id) const
{
    return GetPieceRef(id);
}

EMoveResult Board::CheckMove(PieceId id, int diceValue) const
{
    if (!IsValidPieceId(id))
    {
        return EMoveResult::InvalidPieceId;
    }
    if (!IsValidDiceValue(diceValue))
    {
        return EMoveResult::InvalidDiceValue;
    }

    const Piece& piece = GetPieceRef(id);
    if (piece.GetState() == EPieceState::InBase && diceValue != kDiceValueToLeaveBase)
    {
        return EMoveResult::NeedsSixToLeaveBase;
    }

    const int targetProgress = ComputeTargetProgress(piece, diceValue);
    if (targetProgress > kLastHomeProgress)
    {
        return EMoveResult::OvershootsHome;
    }
    if (IsOccupiedByOwnPiece(id.color, targetProgress))
    {
        return EMoveResult::BlockedByOwnPiece;
    }

    const int targetSquare = ProgressToTrackSquare(id.color, targetProgress);
    if (FindOpponentOnTrackSquare(id.color, targetSquare).has_value())
    {
        return EMoveResult::Captured;
    }
    return EMoveResult::Moved;
}

EMoveResult Board::MovePiece(PieceId id, int diceValue, std::optional<PieceId>& capturedPiece)
{
    capturedPiece.reset();
    const EMoveResult result = CheckMove(id, diceValue);
    if (!IsSuccessfulMove(result))
    {
        return result;
    }

    Piece& piece = GetPieceRef(id);
    const int targetProgress = ComputeTargetProgress(piece, diceValue);

    if (result == EMoveResult::Captured)
    {
        const int targetSquare = ProgressToTrackSquare(id.color, targetProgress);
        capturedPiece = FindOpponentOnTrackSquare(id.color, targetSquare);
        GetPieceRef(*capturedPiece).ReturnToBase();
    }

    piece.SetProgress(targetProgress);
    return result;
}

std::vector<int> Board::GetMovablePieces(EColor color, int diceValue) const
{
    std::vector<int> movablePieces;
    for (int pieceIndex = 0; pieceIndex < kPiecesPerPlayer; ++pieceIndex)
    {
        if (IsSuccessfulMove(CheckMove({ color, pieceIndex }, diceValue)))
        {
            movablePieces.push_back(pieceIndex);
        }
    }
    return movablePieces;
}

bool Board::AreAllPiecesHome(EColor color) const
{
    if (!IsValidPieceId({ color, 0 }))
    {
        return false;
    }
    for (int pieceIndex = 0; pieceIndex < kPiecesPerPlayer; ++pieceIndex)
    {
        if (GetPieceRef({ color, pieceIndex }).GetState() != EPieceState::InHome)
        {
            return false;
        }
    }
    return true;
}

void Board::Reset()
{
    for (Piece& piece : m_pieces)
    {
        piece.ReturnToBase();
    }
}

bool Board::IsValidPieceId(PieceId id)
{
    const int colorIndex = static_cast<int>(id.color);
    return colorIndex >= 0 && colorIndex < kColorCount
        && id.index >= 0 && id.index < kPiecesPerPlayer;
}

std::size_t Board::ToStorageIndex(PieceId id)
{
    if (!IsValidPieceId(id))
    {
        throw std::out_of_range("Board: invalid piece id");
    }
    return static_cast<std::size_t>(static_cast<int>(id.color) * kPiecesPerPlayer + id.index);
}

Piece& Board::GetPieceRef(PieceId id)
{
    return m_pieces[ToStorageIndex(id)];
}

const Piece& Board::GetPieceRef(PieceId id) const
{
    return m_pieces[ToStorageIndex(id)];
}

int Board::ComputeTargetProgress(const Piece& piece, int diceValue)
{
    if (piece.GetState() == EPieceState::InBase)
    {
        return kStartProgress;
    }
    return piece.GetProgress() + diceValue;
}

bool Board::IsOccupiedByOwnPiece(EColor color, int targetProgress) const
{
    for (int pieceIndex = 0; pieceIndex < kPiecesPerPlayer; ++pieceIndex)
    {
        if (GetPieceRef({ color, pieceIndex }).GetProgress() == targetProgress)
        {
            return true;
        }
    }
    return false;
}

std::optional<PieceId> Board::FindOpponentOnTrackSquare(EColor movingColor, int trackSquare) const
{
    if (trackSquare == kNoSquare)
    {
        return std::nullopt;
    }
    for (const Piece& piece : m_pieces)
    {
        if (piece.GetColor() != movingColor && piece.GetTrackSquare() == trackSquare)
        {
            return PieceId{ piece.GetColor(), piece.GetIndex() };
        }
    }
    return std::nullopt;
}
