#pragma once

#include "CoreMinimal.h"
#include "ChessTypes.generated.h"

UENUM(BlueprintType)
enum class EPieceColor : uint8
{
    White,
    Black,
    Neutral
};

UENUM(BlueprintType)
enum class EPieceType : uint8
{
    Pawn,
    Knight,
    Bishop,
    Rook,
    Queen,
    King,
    Paladin,
    Colossus
};

constexpr int32 ChessBoardSize = 12;

struct FSimPiece
{
    EPieceType Type = EPieceType::Pawn;
    EPieceColor Color = EPieceColor::Neutral;
    bool bEmpty = true;

    FSimPiece() = default;
    FSimPiece(EPieceType InType, EPieceColor InColor) : Type(InType), Color(InColor), bEmpty(false) {}
};

using FChessGrid = FSimPiece[ChessBoardSize][ChessBoardSize];
