#include "ChessBoardManager.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "ChessPieceActor.h"
#include "Engine/World.h"

namespace
{
    UMaterialInterface* MakeBoardMaterial(UObject* Outer, UMaterialInterface* Base, const FLinearColor& Color)
    {
        if (!Base) return nullptr;

        UMaterialInstanceDynamic* Material = UMaterialInstanceDynamic::Create(Base, Outer);
        Material->SetVectorParameterValue(TEXT("Color"), Color);
        return Material;
    }
}

AChessBoardManager::AChessBoardManager()
{
    PrimaryActorTick.bCanEverTick = false;
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(
        TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    TileMesh = Cube.Object;
    FallbackMesh = Cube.Object;
    FallbackMaterial = ShapeMaterial.Object;
}

void AChessBoardManager::BeginPlay()
{
    Super::BeginPlay();

    if (!LightTileMat) LightTileMat = MakeBoardMaterial(this, FallbackMaterial, FLinearColor(0.65f, 0.59f, 0.48f));
    if (!DarkTileMat) DarkTileMat = MakeBoardMaterial(this, FallbackMaterial, FLinearColor(0.11f, 0.17f, 0.22f));
    if (!HighlightTileMat) HighlightTileMat = MakeBoardMaterial(this, FallbackMaterial, FLinearColor(0.20f, 0.60f, 0.28f));
    if (!WhitePieceMat) WhitePieceMat = MakeBoardMaterial(this, FallbackMaterial, FLinearColor(0.94f, 0.92f, 0.84f));
    if (!BlackPieceMat) BlackPieceMat = MakeBoardMaterial(this, FallbackMaterial, FLinearColor(0.18f, 0.24f, 0.36f));
    if (!NeutralPieceMat) NeutralPieceMat = MakeBoardMaterial(this, FallbackMaterial, FLinearColor(0.87f, 0.52f, 0.07f));

    BuildVisualBoard();
    BuildBoardCoordinates();
    ResetGame();
}

void AChessBoardManager::BuildVisualBoard()
{
    if (!TileMesh) return;
    TileComponents.SetNum(BOARD_SIZE * BOARD_SIZE);

    float TileScale = TileSize / 100.0f;

    for (int32 r = 0; r < BOARD_SIZE; ++r)
    {
        for (int32 c = 0; c < BOARD_SIZE; ++c)
        {
            FName CompName = *FString::Printf(TEXT("Tile_%d_%d"), r, c);
            UStaticMeshComponent* Tile = NewObject<UStaticMeshComponent>(this, CompName);
            Tile->SetupAttachment(RootComponent);
            Tile->SetStaticMesh(TileMesh);
            const bool bUseFallback = TileMesh == FallbackMesh;
            Tile->SetRelativeLocation(FVector(r * TileSize, c * TileSize, bUseFallback ? -10.0f : 0.0f));
            Tile->SetRelativeScale3D(FVector(TileScale, TileScale, bUseFallback ? 0.2f : 1.0f));
            Tile->RegisterComponent();
            Tile->SetCollisionProfileName(TEXT("BlockAll"));

            UMaterialInterface* Mat = ((r + c) % 2 == 0) ? LightTileMat : DarkTileMat;
            if (Mat) Tile->SetMaterial(0, Mat);

            TileComponents[GetGridIndex(r, c)] = Tile;
        }
    }
}

void AChessBoardManager::BuildBoardCoordinates()
{
    float Offset = TileSize * 0.85f;
    float MaxPos = (BOARD_SIZE - 1) * TileSize;
    float ZHeight = 60.0f;

    auto SpawnLabel = [&](const FString& LabelText, const FVector& RelLoc, const FRotator& RelRot)
        {
            UTextRenderComponent* TextComp = NewObject<UTextRenderComponent>(this);
            TextComp->RegisterComponent();
            TextComp->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
            TextComp->SetRelativeLocation(RelLoc);
            TextComp->SetRelativeRotation(RelRot);
            TextComp->SetText(FText::FromString(LabelText));
            TextComp->SetHorizontalAlignment(EHTA_Center);
            TextComp->SetVerticalAlignment(EVRTA_TextCenter);
            TextComp->SetWorldSize(CoordLabelSize);
            TextComp->SetTextRenderColor(CoordLabelColor);
            TextComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        };

    // Буквы A - L слева направо со стороны белых (c = 11 -> A слева, c = 0 -> L справа)
    for (int32 c = 0; c < BOARD_SIZE; ++c)
    {
        TCHAR ColChar = TEXT('A') + (BOARD_SIZE - 1 - c);
        FString Letter = FString::Chr(ColChar);
        float YPos = c * TileSize;

        // Со стороны белых (читается прямо)
        SpawnLabel(Letter, FVector(MaxPos + Offset, YPos, ZHeight), FRotator(90.0f, 0.0f, 0.0f));
        // Со стороны черных (перевернуто на 180 градусов для черных)
        SpawnLabel(Letter, FVector(-Offset, YPos, ZHeight), FRotator(90.0f, 180.0f, 0.0f));
    }

    // Цифры 1 - 12 по левому и правому краю доски
    for (int32 r = 0; r < BOARD_SIZE; ++r)
    {
        int32 RowNum = BOARD_SIZE - r;
        FString NumberStr = FString::FromInt(RowNum);
        float XPos = r * TileSize;

        // Слева от белых (Y = MaxPos + Offset) — обращено к белым
        SpawnLabel(NumberStr, FVector(XPos, MaxPos + Offset, ZHeight), FRotator(90.0f, 0.0f, 0.0f));
        // Справа от белых (Y = -Offset) — зеркально перевернуто на 180 градусов для черных
        SpawnLabel(NumberStr, FVector(XPos, -Offset, ZHeight), FRotator(90.0f, 180.0f, 0.0f));
    }
}

FVector AChessBoardManager::BoardToWorldCoord(int32 Row, int32 Col) const
{
    return GetActorLocation() + FVector(Row * TileSize, Col * TileSize, 0.0f);
}

bool AChessBoardManager::WorldToBoardCoord(const FVector& WorldHitLocation, int32& OutRow, int32& OutCol) const
{
    FVector Local = WorldHitLocation - GetActorLocation();
    OutRow = FMath::RoundToInt(Local.X / TileSize);
    OutCol = FMath::RoundToInt(Local.Y / TileSize);
    return IsValidCoord(OutRow, OutCol);
}

void AChessBoardManager::AlignPieceToCell(AChessPieceActor* Piece, int32 Row, int32 Col) const
{
    if (!Piece) return;

    FVector TargetCellCenter = BoardToWorldCoord(Row, Col);
    Piece->MeshComp->UpdateBounds();
    const FBoxSphereBounds& Bounds = Piece->MeshComp->Bounds;

    FVector Correction = TargetCellCenter - Bounds.Origin;
    Correction.Z += Bounds.BoxExtent.Z;
    Piece->AddActorWorldOffset(Correction);
}

void AChessBoardManager::SpawnPieceAt(int32 Row, int32 Col, EPieceType Type, EPieceColor Color)
{
    int32 Idx = GetGridIndex(Row, Col);
    if (PieceActors[Idx])
    {
        PieceActors[Idx]->Destroy();
        PieceActors[Idx] = nullptr;
    }

    Grid[Row][Col] = FSimPiece(Type, Color);

    UStaticMesh* Mesh = PieceMeshes.FindRef(Type);
    UMaterialInterface* Mat = NeutralPieceMat;
    if (Color == EPieceColor::White) Mat = WhitePieceMat;
    else if (Color == EPieceColor::Black) Mat = BlackPieceMat;

    FRotator SpawnRot = (Color == EPieceColor::Black) ? FRotator(0.f, 180.f, 0.f) : FRotator::ZeroRotator;
    FVector TargetCellCenter = BoardToWorldCoord(Row, Col);

    AChessPieceActor* NewPiece = GetWorld()->SpawnActor<AChessPieceActor>(TargetCellCenter, SpawnRot);
    if (NewPiece)
    {
        NewPiece->InitPiece(Type, Color, Mesh ? Mesh : FallbackMesh, Mat);
        if (Mesh)
        {
            NewPiece->SetActorScale3D(FVector(PieceScale));
        }
        else
        {
            NewPiece->ConfigureFallback(TileSize);
        }
        AlignPieceToCell(NewPiece, Row, Col);

        PieceActors[Idx] = NewPiece;
    }
}

void AChessBoardManager::UpdateTileHighlights()
{
    if (TileComponents.Num() != BOARD_SIZE * BOARD_SIZE) return;

    for (int32 r = 0; r < BOARD_SIZE; ++r)
    {
        for (int32 c = 0; c < BOARD_SIZE; ++c)
        {
            UStaticMeshComponent* Tile = TileComponents[GetGridIndex(r, c)];
            if (!Tile) continue;

            bool bHighlighted = (SelectedPos == FIntPoint(r, c)) || HighlightedMoves.Contains(FIntPoint(r, c));
            if (bHighlighted && HighlightTileMat)
            {
                Tile->SetMaterial(0, HighlightTileMat);
            }
            else
            {
                UMaterialInterface* BaseMat = ((r + c) % 2 == 0) ? LightTileMat : DarkTileMat;
                if (BaseMat) Tile->SetMaterial(0, BaseMat);
            }
        }
    }
}
