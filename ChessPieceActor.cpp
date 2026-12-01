#include "ChessPieceActor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"

AChessPieceActor::AChessPieceActor()
{
    PrimaryActorTick.bCanEverTick = false;
    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    RootComponent = SceneRoot;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionProfileName(TEXT("NoCollision"));

    TypeLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("TypeLabel"));
    TypeLabel->SetupAttachment(RootComponent);
    TypeLabel->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    TypeLabel->SetHorizontalAlignment(EHTA_Center);
    TypeLabel->SetVerticalAlignment(EVRTA_TextCenter);
    TypeLabel->SetVisibility(false);
}

void AChessPieceActor::InitPiece(EPieceType InType, EPieceColor InColor, UStaticMesh* InMesh, UMaterialInterface* InMat)
{
    PieceType = InType;
    if (InMesh)
    {
        MeshComp->SetStaticMesh(InMesh);
    }
    SetColorAndMaterial(InColor, InMat);
}

void AChessPieceActor::SetColorAndMaterial(EPieceColor NewColor, UMaterialInterface* NewMat)
{
    PieceColor = NewColor;
    if (NewMat) MeshComp->SetMaterial(0, NewMat);
    TypeLabel->SetTextRenderColor(NewColor == EPieceColor::Black ? FColor::White : FColor::Black);
}

void AChessPieceActor::ConfigureFallback(float CellSize)
{
    const float TileUnits = CellSize / 100.0f;
    const float HeightScale = PieceType == EPieceType::Pawn ? 0.20f : 0.34f;
    MeshComp->SetRelativeScale3D(FVector(0.57f * TileUnits, 0.57f * TileUnits, HeightScale * TileUnits));

    const TCHAR* Code = TEXT("?");
    switch (PieceType)
    {
    case EPieceType::Pawn:     Code = TEXT("P"); break;
    case EPieceType::Knight:   Code = TEXT("N"); break;
    case EPieceType::Bishop:   Code = TEXT("B"); break;
    case EPieceType::Rook:     Code = TEXT("R"); break;
    case EPieceType::Queen:    Code = TEXT("Q"); break;
    case EPieceType::King:     Code = TEXT("K"); break;
    case EPieceType::Paladin:  Code = TEXT("PL"); break;
    case EPieceType::Colossus: Code = TEXT("CL"); break;
    }

    TypeLabel->SetText(FText::FromString(Code));
    TypeLabel->SetWorldSize(CellSize * 0.30f);
    TypeLabel->SetAbsolute(false, true, false);
    TypeLabel->SetWorldRotation(FRotator(90.0f, 0.0f, 0.0f));
    TypeLabel->SetRelativeLocation(FVector(0.0f, 0.0f, CellSize * HeightScale * 0.5f + 3.0f));
    TypeLabel->SetVisibility(true);
}
