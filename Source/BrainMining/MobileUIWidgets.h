#pragma once

#include "CoreMinimal.h"

class ABrainMiningPlayerController;
struct FSlateBrush;
class SWidget;
struct FSliderStyle;

namespace MiningMobileUI
{
    extern const FLinearColor CopperTint;
    extern const FLinearColor IronTint;
    inline const FVector2D SwapButtonInset(462,440);
    const FSliderStyle* TouchSliderStyle();
    const FSlateBrush* Brush(FName Name);
    FLinearColor Ink();
    FLinearColor Cream();
    FLinearColor Gold();
    FLinearColor Teal();
    float Scale(FVector2D Size);
    bool CanOpenCollection(const ABrainMiningPlayerController* Controller);
    TSharedRef<SWidget> MakeToolbar(ABrainMiningPlayerController* Controller);
}
