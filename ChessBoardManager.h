#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChessTypes.h"
#include "ChessBoardManager.generated.h"

class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;
class AChessPieceActor;

UCLASS()
class FANTASYCHESS_API AChessBoardManager : public AActor
{
    GENERATED_BODY()

public:
    AChessBoardManager();

    static constexpr int32 BOARD_SIZE = ChessBoardSize;

    UPROPERTY(EditAnywhere, Category = "Board Settings")
    float TileSize = 1000.0f;

    UPROPERTY(EditAnywhere, Category = "Board Settings")
    float CoordLabelSize = 350.0f;

    UPROPERTY(EditAnywhere, Category = "Board Settings")
    FColor CoordLabelColor = FColor::White;

    UPROPERTY(EditAnywhere, Category = "Board Assets")
    UStaticMesh* TileMesh;

    UPROPERTY(EditAnywhere, Category = "Board Assets")
    UMaterialInterface* LightTileMat;

    UPROPERTY(EditAnywhere, Category = "Board Assets")
    UMaterialInterface* DarkTileMat;

    UPROPERTY(EditAnywhere, Category = "Board Assets")
    UMaterialInterface* HighlightTileMat;

    UPROPERTY(EditAnywhere, Category = "Piece Assets")
    float PieceScale = 1000.0f;

    UPROPERTY(EditAnywhere, Category = "Piece Assets")
    TMap<EPieceType, UStaticMesh*> PieceMeshes;

    UPROPERTY(EditAnywhere, Category = "Piece Assets")
    UMaterialInterface* WhitePieceMat;

    UPROPERTY(EditAnywhere, Category = "Piece Assets")
    UMaterialInterface* BlackPieceMat;

    UPROPERTY(EditAnywhere, Category = "Piece Assets")
    UMaterialInterface* NeutralPieceMat;

    UPROPERTY(BlueprintReadOnly, Category = "Game State")
    FString StatusText;

    UPROPERTY(BlueprintReadOnly, Category = "Game State")
    FString EventText;

    UFUNCTION(BlueprintCallable, Category = "Game Logic")
    void ResetGame();

    UFUNCTION(BlueprintCallable, Category = "Game Logic")
    void HandleTileClick(int32 Row, int32 Col);

    UFUNCTION(BlueprintCallable, Category = "Game Logic")
    bool WorldToBoardCoord(const FVector& WorldHitLocation, int32& OutRow, int32& OutCol) const;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    UStaticMesh* FallbackMesh;

    UPROPERTY()
    UMaterialInterface* FallbackMaterial;

    UPROPERTY()
    TArray<UStaticMeshComponent*> TileComponents;

    int32 GetGridIndex(int32 Row, int32 Col) const { return Row * BOARD_SIZE + Col; }
    bool IsValidCoord(int32 Row, int32 Col) const
    {
        return Row >= 0 && Row < BOARD_SIZE && Col >= 0 && Col < BOARD_SIZE;
    }

    void BuildVisualBoard();
    void BuildBoardCoordinates();
    FVector BoardToWorldCoord(int32 Row, int32 Col) const;

    FChessGrid Grid{};

    UPROPERTY()
    TArray<AChessPieceActor*> PieceActors;

    void AlignPieceToCell(AChessPieceActor* Piece, int32 Row, int32 Col) const;
    void SpawnPieceAt(int32 Row, int32 Col, EPieceType Type, EPieceColor Color);

    EPieceColor CurrentPlayer = EPieceColor::White;
    bool bGameOver = false;
    FIntPoint SelectedPos = FIntPoint(-1, -1);
    TArray<FIntPoint> HighlightedMoves;

    void UpdateTileHighlights();
    void UpdateStatus();
    FString GetPieceNameRu(EPieceType Type) const;
};
