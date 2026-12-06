#include "EndingEmergence.h"
#include "EndingCreditsWidget.h"
#include "EndingCreditsInput.h"
#include "BrainMiningPlayerController.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Widgets/Text/SRichTextBlock.h"
#include "Styling/SlateStyle.h"
#include "BrainMiningFonts.h"
#include "MiningLocalizationSubsystem.h"
#include "MobileUIWidgets.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Engine/Font.h"
#include "UObject/StrongObjectPtr.h"
#include "MiningCollection.h"
#include "MiningExperienceSubsystem.h"
#include "MiningSaveSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScaleBox.h"
#include "Widgets/Layout/SConstraintCanvas.h"
#include "Widgets/SOverlay.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"

bool EndingCreditsInput::Handle(APlayerController* Player,const FKey& Key)
{
    if(!Player || !Player->IsLocalController() || !Player->GetWorld() || (Key!=EKeys::C && Key!=EKeys::Escape))return false;
    auto* World=Player->GetWorld();
    auto* Session=World->GetGameInstance()?World->GetGameInstance()->GetSubsystem<UMiningExperienceSubsystem>():nullptr;
    if(Session&&Session->IsMenuOpen())return false;
    if(auto* PC=Cast<ABrainMiningPlayerController>(Player);PC&&PC->IsAudioSettingsOpen())return false;
    bool AtCredits=false;
    for(TActorIterator<AEndingEmergence> It(World);It;++It)
        if(It->bComplete && !It->IsHidden()){AtCredits=true;break;}
    if(!AtCredits)return false;
    AMiningCollectionField* Field=nullptr;
    for(TActorIterator<AMiningCollectionField> It(World);It;++It)
    {
        if(It->bCatalogueOpen){It->ToggleCatalogue();return true;}
        if(It->bCatalogueOnly)Field=*It;
    }
    if(Key==EKeys::Escape)
    {
        if(Session)Session->TogglePauseMenu(true);
        return true;
    }
    if(!Field)
    {
        Field=World->SpawnActorDeferred<AMiningCollectionField>(AMiningCollectionField::StaticClass(),FTransform::Identity);
        if(Field)
        {
            Field->bCatalogueOnly=true;Field->bSharedAbilities=true;
            Field->bUseAuthoredPlacements=true;Field->bShowExplorationHUD=false;
            Field->FinishSpawning(FTransform::Identity);
        }
    }
    if(Field)Field->ToggleCatalogue();
    return true;
}

void AEndingEmergence::UpdateCredits()
{
    if(!Player || !GEngine || !GEngine->GameViewport)return;
    const bool NeedFocus=!Credits.IsValid() || !Credits->GetVisibility().IsVisible();
    const auto* Controller=Cast<ABrainMiningPlayerController>(Player);
    const bool Touch=Controller && Controller->IsUsingTouchControls();
    if(!Credits.IsValid())
    {
        if(auto* Saves=GetGameInstance()->GetSubsystem<UMiningSaveSubsystem>())Saves->MarkCampaignComplete();
        // Retain the shared catalogue so the pause menu can still inspect the
        // player's collection after the film, without spawning world pickups.
        for(TActorIterator<AMiningCollectionField> It(GetWorld());It;++It)
            if(It->bCatalogueOnly){EndingCatalogue=*It;break;}
        if(!EndingCatalogue)
        {
            EndingCatalogue=GetWorld()->SpawnActorDeferred<AMiningCollectionField>(AMiningCollectionField::StaticClass(),FTransform::Identity);
            if(EndingCatalogue)
            {
                EndingCatalogue->bCatalogueOnly=true;EndingCatalogue->bSharedAbilities=true;
                EndingCatalogue->bUseAuthoredPlacements=true;EndingCatalogue->bShowExplorationHUD=false;
                EndingCatalogue->FinishSpawning(FTransform::Identity);
            }
        }
        const auto Class=LoadClass<UEndingCreditsWidget>(nullptr,TEXT("/Game/EndingEmergence/UI/WBP_EndingCredits.WBP_EndingCredits_C"));
        if(!Class){UE_LOG(LogTemp,Error,TEXT("Missing editable ending credits widget"));return;}
        CreditsWidget=CreateWidget<UEndingCreditsWidget>(Player,Class);
        CreditsWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
        Credits=CreditsWidget->TakeWidget();
        if(Touch)
        {
            if(auto* Prompt=CreditsWidget->GetWidgetFromName(TEXT("Prompt")))Prompt->SetVisibility(ESlateVisibility::Collapsed);
            const TWeakObjectPtr<UEndingCreditsWidget> Timing(CreditsWidget);
            const TWeakObjectPtr<APlayerController> LocalPlayer(Player);
            const TWeakObjectPtr<AEndingEmergence> Ending(this);
            const TSharedRef<SWidget> Card=Credits.ToSharedRef();
            Credits=SNew(SOverlay).Visibility(EVisibility::SelfHitTestInvisible)
                + SOverlay::Slot()[Card]
                + SOverlay::Slot()[SNew(SScaleBox).Visibility(EVisibility::SelfHitTestInvisible).Stretch(EStretch::ScaleToFit)
                    [SNew(SBox).Visibility(EVisibility::SelfHitTestInvisible).WidthOverride(1600).HeightOverride(900)
                        [SNew(SOverlay).Visibility(EVisibility::SelfHitTestInvisible)
                            + SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(0,0,0,24)
                            [SNew(SButton).Tag(TEXT("EndingTouchCollection")).ButtonStyle(FCoreStyle::Get(),"NoBorder")
                                .ContentPadding(FMargin(22,12))
                                .Visibility_Lambda([Timing]() { return Timing.IsValid() && Timing->IsPromptRevealed() ? EVisibility::Visible : EVisibility::Hidden; })
                                .OnClicked_Lambda([LocalPlayer,Ending]() {
                                    EndingCreditsInput::Handle(LocalPlayer.Get(),EKeys::C);
                                    // Opening the catalogue pauses the world before the next credits tick.
                                    if(Ending.IsValid()) Ending->UpdateCredits();
                                    return FReply::Handled();
                                })
                                [SNew(SHorizontalBox)
                                    + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0,0,12,0)
                                    [SNew(SBox).WidthOverride(42).HeightOverride(42)[SNew(SImage).Image(MiningMobileUI::Brush(TEXT("collection")))]]
                                    + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                                    [SNew(STextBlock).Text(MiningText::Get(TEXT("UI.Pause.Collection"))).Font(BrainMiningFonts::Style("Bold",28)).ColorAndOpacity(FLinearColor::White)]]]]]];
        }
        GEngine->GameViewport->AddViewportWidgetContent(Credits.ToSharedRef(),90);
    }
    const bool Open=EndingCatalogue && EndingCatalogue->bCatalogueOpen;
    Credits->SetVisibility(Open?EVisibility::Hidden:(Touch?EVisibility::SelfHitTestInvisible:EVisibility::Visible));
    if(!Open && NeedFocus)
    {
        Player->bShowMouseCursor=false;
        if(Touch) Player->SetInputMode(FInputModeGameAndUI());
        else { FInputModeGameOnly Mode;Mode.SetConsumeCaptureMouseDown(false);Player->SetInputMode(Mode); }
    }
}
void AEndingEmergence::RemoveCredits()
{
    if(Credits.IsValid() && GEngine && GEngine->GameViewport)GEngine->GameViewport->RemoveViewportWidgetContent(Credits.ToSharedRef());
    Credits.Reset();CreditsWidget=nullptr;
}
