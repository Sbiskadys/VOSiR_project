#include "ChessPlayerPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Kismet/GameplayStatics.h"
#include "ChessBoardManager.h"

AChessPlayerPawn::AChessPlayerPawn()
{
    PrimaryActorTick.bCanEverTick = true;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCamera->SetupAttachment(RootComponent);
    FirstPersonCamera->bUsePawnControlRotation = true;

    ThirdPersonSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("ThirdPersonSpringArm"));
    ThirdPersonSpringArm->SetupAttachment(RootComponent);
    ThirdPersonSpringArm->TargetArmLength = 14000.0f;
    ThirdPersonSpringArm->SetRelativeRotation(FRotator(-65.0f, 0.0f, 0.0f));
    ThirdPersonSpringArm->bDoCollisionTest = false;
    ThirdPersonSpringArm->bUsePawnControlRotation = false;

    ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ThirdPersonCamera"));
    ThirdPersonCamera->SetupAttachment(ThirdPersonSpringArm);

    MovementComponent = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("MovementComponent"));
    MovementComponent->SetUpdatedComponent(RootComponent);
    MovementComponent->MaxSpeed = FlySpeed;
    MovementComponent->Acceleration = 16000.0f;
    MovementComponent->Deceleration = 16000.0f;
}

UPawnMovementComponent* AChessPlayerPawn::GetMovementComponent() const
{
    return MovementComponent;
}

void AChessPlayerPawn::PawnClientRestart()
{
    Super::PawnClientRestart();
    if (HasActorBegunPlay())
    {
        ApplyCameraMode();
    }
}

void AChessPlayerPawn::BeginPlay()
{
    Super::BeginPlay();

    MovementComponent->MaxSpeed = FlySpeed;
    BoardManager = Cast<AChessBoardManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AChessBoardManager::StaticClass()));

    if (BoardManager)
    {
        float HalfBoard = (AChessBoardManager::BOARD_SIZE - 1) * BoardManager->TileSize * 0.5f;
        FVector BoardCenter = BoardManager->GetActorLocation() + FVector(HalfBoard, HalfBoard, 0.0f);

        SavedFirstPersonLocation = BoardCenter + FVector(HalfBoard + 2500.0f, 0.0f, 2500.0f);
        SavedFirstPersonRotation = FRotator(-20.0f, 180.0f, 0.0f);
    }
    else
    {
        SavedFirstPersonLocation = GetActorLocation();
        SavedFirstPersonRotation = GetActorRotation();
    }

    ApplyCameraMode();
}

void AChessPlayerPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsFirstPerson) return;

    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC) return;

    float MouseX = 0.0f;
    float MouseY = 0.0f;
    PC->GetInputMouseDelta(MouseX, MouseY);

    if (!FMath::IsNearlyZero(MouseX))
    {
        AddControllerYawInput(MouseX * MouseSensitivity);
    }
    if (!FMath::IsNearlyZero(MouseY))
    {
        AddControllerPitchInput(-MouseY * MouseSensitivity);
    }

    if (PC->IsInputKeyDown(EKeys::W)) AddMovementInput(FirstPersonCamera->GetForwardVector(), 1.0f);
    if (PC->IsInputKeyDown(EKeys::S)) AddMovementInput(FirstPersonCamera->GetForwardVector(), -1.0f);
    if (PC->IsInputKeyDown(EKeys::D)) AddMovementInput(FirstPersonCamera->GetRightVector(), 1.0f);
    if (PC->IsInputKeyDown(EKeys::A)) AddMovementInput(FirstPersonCamera->GetRightVector(), -1.0f);
    if (PC->IsInputKeyDown(EKeys::SpaceBar)) AddMovementInput(FVector::UpVector, 1.0f);
    if (PC->IsInputKeyDown(EKeys::LeftControl)) AddMovementInput(FVector::UpVector, -1.0f);

    if (BoardManager)
    {
        FVector Origin = BoardManager->GetActorLocation();
        float BoardExtent = (AChessBoardManager::BOARD_SIZE - 1) * BoardManager->TileSize;
        float Margin = 4000.0f;

        FVector Loc = GetActorLocation();
        Loc.X = FMath::Clamp(Loc.X, Origin.X - Margin, Origin.X + BoardExtent + Margin);
        Loc.Y = FMath::Clamp(Loc.Y, Origin.Y - Margin, Origin.Y + BoardExtent + Margin);
        Loc.Z = FMath::Clamp(Loc.Z, Origin.Z + 300.0f, Origin.Z + 12000.0f);
        SetActorLocation(Loc);
    }
}

void AChessPlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &AChessPlayerPawn::ToggleCameraMode);
    PlayerInputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &AChessPlayerPawn::OnLeftClick);
    PlayerInputComponent->BindKey(EKeys::R, IE_Pressed, this, &AChessPlayerPawn::OnRestartGame);
}

void AChessPlayerPawn::OnRestartGame()
{
    if (BoardManager)
    {
        BoardManager->ResetGame();
    }
}

void AChessPlayerPawn::ToggleCameraMode()
{
    if (bIsFirstPerson)
    {
        SavedFirstPersonLocation = GetActorLocation();
        if (Controller) SavedFirstPersonRotation = Controller->GetControlRotation();
    }

    MovementComponent->StopMovementImmediately();
    bIsFirstPerson = !bIsFirstPerson;
    ApplyCameraMode();
}

void AChessPlayerPawn::ApplyCameraMode()
{
    APlayerController* PC = Cast<APlayerController>(GetController());

    if (bIsFirstPerson)
    {
        FirstPersonCamera->SetActive(true);
        ThirdPersonCamera->SetActive(false);

        SetActorLocation(SavedFirstPersonLocation);
        if (PC)
        {
            PC->SetControlRotation(SavedFirstPersonRotation);
            PC->bShowMouseCursor = false;
            PC->SetInputMode(FInputModeGameOnly());
        }
    }
    else
    {
        FirstPersonCamera->SetActive(false);
        ThirdPersonCamera->SetActive(true);

        if (BoardManager)
        {
            float HalfBoard = (AChessBoardManager::BOARD_SIZE - 1) * BoardManager->TileSize * 0.5f;
            FVector BoardCenter = BoardManager->GetActorLocation() + FVector(HalfBoard, HalfBoard, 0.0f);
            SetActorLocation(BoardCenter);
            SetActorRotation(FRotator(0.0f, 180.0f, 0.0f));
        }

        if (PC)
        {
            PC->bShowMouseCursor = true;
            FInputModeGameAndUI InputMode;
            InputMode.SetHideCursorDuringCapture(false);
            PC->SetInputMode(InputMode);
        }
    }
}

void AChessPlayerPawn::OnLeftClick()
{
    if (!BoardManager) return;
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC) return;

    FVector TraceStart, TraceDir;

    if (bIsFirstPerson)
    {
        TraceStart = FirstPersonCamera->GetComponentLocation();
        TraceDir = FirstPersonCamera->GetForwardVector();
    }
    else
    {
        if (!PC->DeprojectMousePositionToWorld(TraceStart, TraceDir)) return;
    }

    FVector TraceEnd = TraceStart + TraceDir * 50000.0f;
    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);

    if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, Params))
    {
        int32 Row, Col;
        if (Hit.GetActor() == BoardManager && BoardManager->WorldToBoardCoord(Hit.ImpactPoint, Row, Col))
        {
            BoardManager->HandleTileClick(Row, Col);
        }
    }
}
