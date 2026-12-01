#include "ChessBoardManager.h"
#include "ChessPieceActor.h"
#include "ChessRules.h"

namespace
{
    FString FormatSquare(FIntPoint Square)
    {
        const TCHAR Column = TEXT('A') + (ChessBoardSize - 1 - Square.Y);
        return FString::Printf(TEXT("%c%d"), Column, ChessBoardSize - Square.X);
    }
}

void AChessBoardManager::ResetGame()
{
    if (PieceActors.Num() != BOARD_SIZE * BOARD_SIZE)
    {
        PieceActors.SetNumZeroed(BOARD_SIZE * BOARD_SIZE);
    }

    for (int32 r = 0; r < BOARD_SIZE; ++r)
    {
        for (int32 c = 0; c < BOARD_SIZE; ++c)
        {
            Grid[r][c] = FSimPiece();
            int32 Idx = GetGridIndex(r, c);
            if (PieceActors[Idx])
            {
                PieceActors[Idx]->Destroy();
                PieceActors[Idx] = nullptr;
            }
        }
    }

    constexpr EPieceType BackRow[] = {
        EPieceType::Rook, EPieceType::Knight, EPieceType::Bishop, EPieceType::Colossus,
        EPieceType::Paladin, EPieceType::Queen, EPieceType::King, EPieceType::Paladin,
        EPieceType::Colossus, EPieceType::Bishop, EPieceType::Knight, EPieceType::Rook
    };

    for (int32 Col = 0; Col < BOARD_SIZE; ++Col)
    {
        SpawnPieceAt(0, Col, BackRow[Col], EPieceColor::Black);
        SpawnPieceAt(1, Col, EPieceType::Pawn, EPieceColor::Black);
        SpawnPieceAt(BOARD_SIZE - 2, Col, EPieceType::Pawn, EPieceColor::White);
        SpawnPieceAt(BOARD_SIZE - 1, Col, BackRow[Col], EPieceColor::White);
    }

    TArray<FIntPoint> CenterSpots = { FIntPoint(5, 3), FIntPoint(5, 8), FIntPoint(6, 3), FIntPoint(6, 8) };
    TArray<EPieceType> NeutralPool = {
        EPieceType::Knight, EPieceType::Bishop, EPieceType::Rook,
        EPieceType::Paladin, EPieceType::Colossus, EPieceType::Queen
    };

    for (const FIntPoint& Spot : CenterSpots)
    {
        EPieceType RandType = NeutralPool[FMath::RandRange(0, NeutralPool.Num() - 1)];
        SpawnPieceAt(Spot.X, Spot.Y, RandType, EPieceColor::Neutral);
    }

    CurrentPlayer = EPieceColor::White;
    bGameOver = false;
    SelectedPos = FIntPoint(-1, -1);
    HighlightedMoves.Reset();
    EventText = TEXT("Атакуйте золотые фигуры в центре, чтобы завербовать их!");
    UpdateTileHighlights();
    UpdateStatus();
}

void AChessBoardManager::HandleTileClick(int32 Row, int32 Col)
{
    if (bGameOver || !IsValidCoord(Row, Col)) return;

    const FIntPoint Clicked(Row, Col);
    if (HighlightedMoves.Contains(Clicked) && IsValidCoord(SelectedPos.X, SelectedPos.Y))
    {
        const FSimPiece Moving = Grid[SelectedPos.X][SelectedPos.Y];
        const FSimPiece Target = Grid[Row][Col];
        const int32 FromIdx = GetGridIndex(SelectedPos.X, SelectedPos.Y);
        const int32 ToIdx = GetGridIndex(Row, Col);
        const FString Side = CurrentPlayer == EPieceColor::White ? TEXT("Белые") : TEXT("Черные");
        const FString PieceName = GetPieceNameRu(Moving.Type);
        const FString FromText = FormatSquare(SelectedPos);
        const FString ToText = FormatSquare(Clicked);
        const bool bRecruit = !Target.bEmpty && Target.Color == EPieceColor::Neutral;

        FChessRules::ApplyMove(Grid, SelectedPos, Clicked);
        const bool bPromoted = Moving.Type == EPieceType::Pawn && Grid[Row][Col].Type == EPieceType::Queen;

        if (bRecruit)
        {
            if (AChessPieceActor* RecruitedActor = PieceActors[ToIdx])
            {
                const bool bBlack = CurrentPlayer == EPieceColor::Black;
                RecruitedActor->SetColorAndMaterial(CurrentPlayer, bBlack ? BlackPieceMat : WhitePieceMat);
                RecruitedActor->SetActorRotation(bBlack ? FRotator(0.0f, 180.0f, 0.0f) : FRotator::ZeroRotator);
                AlignPieceToCell(RecruitedActor, Row, Col);
            }
            EventText = FString::Printf(TEXT("%s (%s %s -> %s): завербована золотая фигура %s!"),
                *Side, *PieceName, *FromText, *ToText, *GetPieceNameRu(Target.Type));
        }
        else
        {
            if (PieceActors[ToIdx])
            {
                PieceActors[ToIdx]->Destroy();
            }

            PieceActors[ToIdx] = PieceActors[FromIdx];
            PieceActors[FromIdx] = nullptr;
            if (AChessPieceActor* Piece = PieceActors[ToIdx])
            {
                Piece->AddActorWorldOffset(BoardToWorldCoord(Row, Col) - BoardToWorldCoord(SelectedPos.X, SelectedPos.Y));
            }

            EventText = FString::Printf(TEXT("%s: %s (%s -> %s)"), *Side, *PieceName, *FromText, *ToText);
            if (!Target.bEmpty)
            {
                EventText += FString::Printf(TEXT(" | Взята фигура: %s"), *GetPieceNameRu(Target.Type));
            }
            if (bPromoted)
            {
                SpawnPieceAt(Row, Col, EPieceType::Queen, CurrentPlayer);
                EventText += TEXT(" | Пешка превратилась в ферзя!");
            }
        }

        SelectedPos = FIntPoint(-1, -1);
        HighlightedMoves.Reset();
        CurrentPlayer = CurrentPlayer == EPieceColor::White ? EPieceColor::Black : EPieceColor::White;
        UpdateStatus();
    }
    else if (!Grid[Row][Col].bEmpty && Grid[Row][Col].Color == CurrentPlayer)
    {
        SelectedPos = Clicked;
        HighlightedMoves = FChessRules::GetLegalMoves(Grid, Clicked);
    }
    else
    {
        SelectedPos = FIntPoint(-1, -1);
        HighlightedMoves.Reset();
    }
    UpdateTileHighlights();
}

void AChessBoardManager::UpdateStatus()
{
    bool bInCheck = FChessRules::IsKingInCheck(Grid, CurrentPlayer);
    if (!FChessRules::HasAnyLegalMoves(Grid, CurrentPlayer))
    {
        bGameOver = true;
        if (bInCheck)
            StatusText = (CurrentPlayer == EPieceColor::White) ? TEXT("МАТ! Победили ЧЕРНЫЕ") : TEXT("МАТ! Победили БЕЛЫЕ");
        else
            StatusText = TEXT("ПАТ! Ничья");
    }
    else
    {
        StatusText = (CurrentPlayer == EPieceColor::White) ? TEXT("Ход БЕЛЫХ") : TEXT("Ход ЧЕРНЫХ");
        if (bInCheck) StatusText += TEXT(" (ШАХ!)");
    }
}

FString AChessBoardManager::GetPieceNameRu(EPieceType Type) const
{
    switch (Type)
    {
    case EPieceType::Pawn:     return TEXT("Пешка");
    case EPieceType::Knight:   return TEXT("Конь");
    case EPieceType::Bishop:   return TEXT("Слон");
    case EPieceType::Rook:     return TEXT("Ладья");
    case EPieceType::Queen:    return TEXT("Ферзь");
    case EPieceType::King:     return TEXT("Король");
    case EPieceType::Paladin:  return TEXT("Паладин");
    case EPieceType::Colossus: return TEXT("Колосс");
    default:                   return TEXT("");
    }
}
