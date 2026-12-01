#include "ChessGameMode.h"
#include "ChessBoardManager.h"
#include "ChessPlayerPawn.h"
#include "ChessHUD.h"
#include "Engine/World.h"
#include "EngineUtils.h"

AChessGameMode::AChessGameMode()
{
    DefaultPawnClass = AChessPlayerPawn::StaticClass();
    HUDClass = AChessHUD::StaticClass();
}

void AChessGameMode::InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage)
{
    Super::InitGame(MapName, Options, ErrorMessage);

    for (TActorIterator<AChessBoardManager> It(GetWorld()); It; ++It)
    {
        return;
    }

    GetWorld()->SpawnActor<AChessBoardManager>(FVector(0.0f, 0.0f, 1500.0f), FRotator::ZeroRotator);
}
