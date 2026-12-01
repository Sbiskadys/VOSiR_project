#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ChessHUD.generated.h"

UCLASS()
class FANTASYCHESS_API AChessHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;
};
