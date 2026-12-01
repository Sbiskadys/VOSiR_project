#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChessTypes.h"
#include "ChessPieceActor.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class FANTASYCHESS_API AChessPieceActor : public AActor
{
    GENERATED_BODY()

public:
    AChessPieceActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    UStaticMeshComponent* MeshComp;

    UPROPERTY(BlueprintReadOnly)
    EPieceType PieceType;

    UPROPERTY(BlueprintReadOnly)
    EPieceColor PieceColor;

    void InitPiece(EPieceType InType, EPieceColor InColor, UStaticMesh* InMesh, UMaterialInterface* InMat);
    void SetColorAndMaterial(EPieceColor NewColor, UMaterialInterface* NewMat);
    void ConfigureFallback(float CellSize);

private:
    UPROPERTY()
    UTextRenderComponent* TypeLabel;
};
