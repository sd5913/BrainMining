#include "StartRoom/MiningWallSign.h"
#include "BrainMiningFonts.h"
#include "MiningLocalizationSubsystem.h"
#include "MiningTouchPrompts.h"
#include "MobileUIWidgets.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/SBoxPanel.h"
#include "Components/WidgetComponent.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"

AMiningWallSign::AMiningWallSign()
{
    Surface=CreateDefaultSubobject<UWidgetComponent>(TEXT("Sign"));
    SetRootComponent(Surface);
    Surface->SetDrawSize(FVector2D(1024,256));
    Surface->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Surface->SetTwoSided(false);
    Surface->SetRelativeScale3D(FVector(.25f));
    Surface->SetCastShadow(false);
}
void AMiningWallSign::Refresh()
{
    // Cooking reconstructs map actors without a Slate application. BeginPlay
    // creates the localized sign when the packaged world is actually displayed.
    if(!FSlateApplication::IsInitialized())return;
    const FLinearColor Ink(.7f,.87f,.9f);
    TSharedPtr<SWidget> SignContent;
    if (MiningText::UsesTouchPrompts() && IsFlightSign())
    {
        SignContent = SNew(SHorizontalBox)
            + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                [SNew(STextBlock).Text(MiningText::Get(TEXT("UI.Touch.FlightSignHold"))).Font(BrainMiningFonts::Body(64)).ColorAndOpacity(Ink)]
            + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(14,0)
                [SNew(SBox).WidthOverride(80).HeightOverride(80)[SNew(SImage).Image(MiningMobileUI::Brush(TEXT("jet"))).ColorAndOpacity(Ink)]]
            + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                [SNew(STextBlock).Text(MiningText::Get(TEXT("UI.Touch.FlightSignFly"))).Font(BrainMiningFonts::Body(64)).ColorAndOpacity(Ink)];
    }
    else
    {
        SignContent = SNew(STextBlock).Text(TAttribute<FText>::Create(TAttribute<FText>::FGetter::CreateUObject(this,&AMiningWallSign::GetDisplayText)))
            .Font(BrainMiningFonts::Body(64)).Justification(ETextJustify::Center).ColorAndOpacity(Ink);
    }
    Surface->SetSlateWidget(SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center)
        [SNew(SScaleBox).Stretch(EStretch::ScaleToFit).StretchDirection(EStretchDirection::DownOnly)[SignContent.ToSharedRef()]]);
}
bool AMiningWallSign::IsFlightSign() const
{
    if (!LocalizationKey.IsNone()) return LocalizationKey == TEXT("UI.World.HoldSpaceToFly");
    const FString Authored = Words.ToString().TrimStartAndEnd();
    return Authored == TEXT("按住空格起飞") || Authored == TEXT("按住空格键起飞");
}
FText AMiningWallSign::GetDisplayText() const
{
    if(!LocalizationKey.IsNone())return MiningText::Get(*LocalizationKey.ToString());
    if(IsFlightSign()) return MiningText::Get(TEXT("UI.World.HoldSpaceToFly"));
    return Words;
}
void AMiningWallSign::BeginPlay(){Super::BeginPlay();Refresh();}
void AMiningWallSign::OnConstruction(const FTransform& Transform){Super::OnConstruction(Transform);Refresh();}
