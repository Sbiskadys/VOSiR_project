#pragma once

#include "ChessTypes.h"

class FChessMoveGenerator
{
public:
    static TArray<FIntPoint> GetMoves(const FChessGrid& Grid, FIntPoint From);

private:
    static bool IsValidCoord(int32 Row, int32 Col);
    static bool IsTargetFreeOrEnemy(const FChessGrid& Grid, int32 Row, int32 Col, EPieceColor MyColor);
};
