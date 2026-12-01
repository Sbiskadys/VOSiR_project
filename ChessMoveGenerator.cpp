#include "ChessMoveGenerator.h"

bool FChessMoveGenerator::IsValidCoord(int32 Row, int32 Col)
{
    return Row >= 0 && Row < ChessBoardSize && Col >= 0 && Col < ChessBoardSize;
}

bool FChessMoveGenerator::IsTargetFreeOrEnemy(const FChessGrid& InGrid, int32 R, int32 C, EPieceColor MyColor)
{
    if (!IsValidCoord(R, C)) return false;
    if (!InGrid[R][C].bEmpty && InGrid[R][C].Color == MyColor) return false;
    return true;
}

TArray<FIntPoint> FChessMoveGenerator::GetMoves(const FChessGrid& InGrid, FIntPoint From)
{
    TArray<FIntPoint> Moves;
    const int32 R = From.X;
    const int32 C = From.Y;
    if (!IsValidCoord(R, C)) return Moves;

    const FSimPiece& P = InGrid[R][C];
    if (P.bEmpty || P.Color == EPieceColor::Neutral) return Moves;

    auto AddSlideMoves = [&](const int32* Dr, const int32* Dc, int32 DirCount)
        {
            for (int32 i = 0; i < DirCount; ++i)
            {
                for (int32 Step = 1; Step < ChessBoardSize; ++Step)
                {
                    int32 Nr = R + Dr[i] * Step;
                    int32 Nc = C + Dc[i] * Step;
                    if (!IsValidCoord(Nr, Nc)) break;
                    if (!InGrid[Nr][Nc].bEmpty)
                    {
                        if (InGrid[Nr][Nc].Color != P.Color) Moves.Add(FIntPoint(Nr, Nc));
                        break;
                    }
                    Moves.Add(FIntPoint(Nr, Nc));
                }
            }
        };

    auto AddKnightMoves = [&]()
        {
            const int32 Dr[] = { -2, -2, -1, -1, 1, 1, 2, 2 };
            const int32 Dc[] = { -1, 1, -2, 2, -2, 2, -1, 1 };
            for (int32 i = 0; i < 8; ++i)
                if (IsTargetFreeOrEnemy(InGrid, R + Dr[i], C + Dc[i], P.Color))
                    Moves.Add(FIntPoint(R + Dr[i], C + Dc[i]));
        };

    auto AddKingMoves = [&]()
        {
            const int32 Dr[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
            const int32 Dc[] = { -1, 0, 1, -1, 1, -1, 0, 1 };
            for (int32 i = 0; i < 8; ++i)
                if (IsTargetFreeOrEnemy(InGrid, R + Dr[i], C + Dc[i], P.Color))
                    Moves.Add(FIntPoint(R + Dr[i], C + Dc[i]));
        };

    switch (P.Type)
    {
    case EPieceType::Pawn:
    {
        int32 Dir = (P.Color == EPieceColor::White) ? -1 : 1;
        int32 StartRow = (P.Color == EPieceColor::White) ? (ChessBoardSize - 2) : 1;
        if (IsValidCoord(R + Dir, C) && InGrid[R + Dir][C].bEmpty)
        {
            Moves.Add(FIntPoint(R + Dir, C));
            if (R == StartRow && IsValidCoord(R + 2 * Dir, C) && InGrid[R + 2 * Dir][C].bEmpty)
                Moves.Add(FIntPoint(R + 2 * Dir, C));
        }
        for (int32 Dc : {-1, 1})
        {
            if (IsValidCoord(R + Dir, C + Dc) && !InGrid[R + Dir][C + Dc].bEmpty && InGrid[R + Dir][C + Dc].Color != P.Color)
                Moves.Add(FIntPoint(R + Dir, C + Dc));
        }
        break;
    }
    case EPieceType::Knight:
        AddKnightMoves();
        break;
    case EPieceType::Bishop:
    {
        const int32 Dr[] = { -1, -1, 1, 1 }, Dc[] = { -1, 1, -1, 1 };
        AddSlideMoves(Dr, Dc, 4);
        break;
    }
    case EPieceType::Rook:
    {
        const int32 Dr[] = { -1, 1, 0, 0 }, Dc[] = { 0, 0, -1, 1 };
        AddSlideMoves(Dr, Dc, 4);
        break;
    }
    case EPieceType::Queen:
    {
        const int32 Dr[] = { -1, -1, -1, 0, 0, 1, 1, 1 }, Dc[] = { -1, 0, 1, -1, 1, -1, 0, 1 };
        AddSlideMoves(Dr, Dc, 8);
        break;
    }
    case EPieceType::King:
        AddKingMoves();
        break;
    case EPieceType::Paladin:
    {
        const int32 Dr[] = { -1, -1, 1, 1 }, Dc[] = { -1, 1, -1, 1 };
        AddSlideMoves(Dr, Dc, 4);
        AddKnightMoves();
        break;
    }
    case EPieceType::Colossus:
    {
        AddKingMoves();
        const int32 Dr[] = { -1, 1, 0, 0 }, Dc[] = { 0, 0, -1, 1 };
        for (int32 i = 0; i < 4; ++i)
            for (int32 Jump : {2, 3})
                if (IsTargetFreeOrEnemy(InGrid, R + Dr[i] * Jump, C + Dc[i] * Jump, P.Color))
                    Moves.Add(FIntPoint(R + Dr[i] * Jump, C + Dc[i] * Jump));
        break;
    }
    }
    return Moves;
}
