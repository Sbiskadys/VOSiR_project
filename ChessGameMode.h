#pragma once

#include "GameFramework/GameModeBase.h"
#include "ChessGameMode.generated.h"

UCLASS()
class FANTASYCHESS_API AChessGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AChessGameMode();
    virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
};
