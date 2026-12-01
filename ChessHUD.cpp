#include "ChessHUD.h"
#include "Engine/Canvas.h"
#include "ChessPlayerPawn.h"
#include "ChessBoardManager.h"
#include "Engine/Engine.h"

void AChessHUD::DrawHUD()
{
    Super::DrawHUD();

    const AChessPlayerPawn* PlayerPawn = Cast<AChessPlayerPawn>(GetOwningPawn());
    if (!PlayerPawn || !Canvas) return;

    if (const AChessBoardManager* Board = PlayerPawn->GetBoardManager())
    {
        DrawRect(FLinearColor(0.02f, 0.02f, 0.03f, 0.82f), 14.0f, 14.0f, FMath::Max(0.0f, Canvas->ClipX - 28.0f), 76.0f);
        DrawText(Board->StatusText, FLinearColor::White, 24.0f, 20.0f, UEngine::GetMediumFont());
        DrawText(Board->EventText, FLinearColor::White, 24.0f, 47.0f, UEngine::GetSmallFont());
        DrawText(TEXT("Tab: камера   |   ЛКМ: выбрать / сходить   |   R: новая партия"),
            FLinearColor::White, 24.0f, 68.0f, UEngine::GetSmallFont());
    }

    if (!PlayerPawn->bIsFirstPerson) return;

    float CenterX = Canvas->ClipX * 0.5f;
    float CenterY = Canvas->ClipY * 0.5f;

    float Size = 8.0f;
    float Thickness = 2.0f;
    DrawLine(CenterX - Size, CenterY, CenterX + Size, CenterY, FLinearColor::White, Thickness);
    DrawLine(CenterX, CenterY - Size, CenterX, CenterY + Size, FLinearColor::White, Thickness);
}
