#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ChessPlayerPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UFloatingPawnMovement;
class AChessBoardManager;

UCLASS()
class FANTASYCHESS_API AChessPlayerPawn : public APawn
{
    GENERATED_BODY()

public:
    AChessPlayerPawn();
    virtual UPawnMovementComponent* GetMovementComponent() const override;
    virtual void PawnClientRestart() override;
    const AChessBoardManager* GetBoardManager() const { return BoardManager; }

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    USpringArmComponent* ThirdPersonSpringArm;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    UCameraComponent* ThirdPersonCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
    UCameraComponent* FirstPersonCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
    UFloatingPawnMovement* MovementComponent;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float FlySpeed = 4000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
    float MouseSensitivity = 1.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Camera")
    bool bIsFirstPerson = true;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    UPROPERTY()
    AChessBoardManager* BoardManager;

    FVector SavedFirstPersonLocation;
    FRotator SavedFirstPersonRotation;

    void ToggleCameraMode();
    void OnLeftClick();
    void OnRestartGame();
    void ApplyCameraMode();
};
