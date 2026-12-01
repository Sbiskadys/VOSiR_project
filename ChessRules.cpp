#include "ChessRules.h"
#include "ChessMoveGenerator.h"

TArray<FIntPoint> FChessRules::GetLegalMoves(const FChessGrid& Grid, FIntPoint From)
{
    const TArray<FIntPoint> Candidates = FChessMoveGenerator::GetMoves(Grid, From);
    TArray<FIntPoint> Legal;
    if (Candidates.IsEmpty()) return Legal;

    const EPieceColor Color = Grid[From.X][From.Y].Color;
    for (FIntPoint To : Candidates)
    {
        const FSimPiece& Target = Grid[To.X][To.Y];
        if (!Target.bEmpty && Target.Type == EPieceType::King) continue;

        FChessGrid Simulation;
        FMemory::Memcpy(Simulation, Grid, sizeof(Grid));
        ApplyMove(Simulation, From, To);
        if (!IsKingInCheck(Simulation, Color))
        {
            Legal.Add(To);
        }
    }
    return Legal;
}

bool FChessRules::IsSquareAttacked(const FChessGrid& Grid, FIntPoint Target, EPieceColor ByColor)
{
    for (int32 Row = 0; Row < ChessBoardSize; ++Row)
    {
        for (int32 Col = 0; Col < ChessBoardSize; ++Col)
        {
            const FSimPiece& Piece = Grid[Row][Col];
            if (!Piece.bEmpty && Piece.Color == ByColor && FChessMoveGenerator::GetMoves(Grid, FIntPoint(Row, Col)).Contains(Target))
            {
                return true;
            }
        }
    }
    return false;
}

FIntPoint FChessRules::FindKing(const FChessGrid& Grid, EPieceColor Color)
{
    for (int32 Row = 0; Row < ChessBoardSize; ++Row)
    {
        for (int32 Col = 0; Col < ChessBoardSize; ++Col)
        {
            const FSimPiece& Piece = Grid[Row][Col];
            if (!Piece.bEmpty && Piece.Color == Color && Piece.Type == EPieceType::King)
            {
                return FIntPoint(Row, Col);
            }
        }
    }
    return FIntPoint(-1, -1);
}

bool FChessRules::IsKingInCheck(const FChessGrid& Grid, EPieceColor Color)
{
    const FIntPoint King = FindKing(Grid, Color);
    const EPieceColor Opponent = Color == EPieceColor::White ? EPieceColor::Black : EPieceColor::White;
    return King.X < 0 || IsSquareAttacked(Grid, King, Opponent);
}

bool FChessRules::HasAnyLegalMoves(const FChessGrid& Grid, EPieceColor Color)
{
    for (int32 Row = 0; Row < ChessBoardSize; ++Row)
    {
        for (int32 Col = 0; Col < ChessBoardSize; ++Col)
        {
            const FSimPiece& Piece = Grid[Row][Col];
            if (!Piece.bEmpty && Piece.Color == Color && !GetLegalMoves(Grid, FIntPoint(Row, Col)).IsEmpty())
            {
                return true;
            }
        }
    }
    return false;
}

void FChessRules::ApplyMove(FChessGrid& Grid, FIntPoint From, FIntPoint To)
{
    FSimPiece& Target = Grid[To.X][To.Y];
    const FSimPiece& Moving = Grid[From.X][From.Y];
    if (!Target.bEmpty && Target.Color == EPieceColor::Neutral)
    {
        Target.Color = Moving.Color;
        return;
    }

    Target = Moving;
    Grid[From.X][From.Y] = FSimPiece();

    FSimPiece& Moved = Grid[To.X][To.Y];
    if (Moved.Type == EPieceType::Pawn && (To.X == 0 || To.X == ChessBoardSize - 1))
    {
        Moved.Type = EPieceType::Queen;
    }
}
