#pragma once

#include "ChessTypes.h"

class FChessRules
{
public:
    static TArray<FIntPoint> GetLegalMoves(const FChessGrid& Grid, FIntPoint From);
    static bool IsKingInCheck(const FChessGrid& Grid, EPieceColor Color);
    static bool HasAnyLegalMoves(const FChessGrid& Grid, EPieceColor Color);
    static void ApplyMove(FChessGrid& Grid, FIntPoint From, FIntPoint To);

private:
    static bool IsSquareAttacked(const FChessGrid& Grid, FIntPoint Target, EPieceColor ByColor);
    static FIntPoint FindKing(const FChessGrid& Grid, EPieceColor Color);
};
