#include "MobileTaskGuide.h"
#include "MobileUIWidgets.h"
#include "Internationalization/TextLocalizationManager.h"
#include "Styling/CoreStyle.h"
#include "BrainMiningFonts.h"
#include "BrainMiningPlayerController.h"
#include "MiningExperienceSubsystem.h"
#include "MiningLocalizationSubsystem.h"
#include "MiningSaveSubsystem.h"
#include "StartRoom/MiningOpening.h"
#include "Engine/GameInstance.h"
#include "Misc/ConfigCacheIni.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
    // The mobile HUD consumes the same persisted task flags and completion queue as the desktop HUD.
    class SMobileTaskGuide : public SCompoundWidget
    {
    public:
        SLATE_BEGIN_ARGS(SMobileTaskGuide) {}
            SLATE_ARGUMENT(ABrainMiningPlayerController*, Player)
        SLATE_END_ARGS()

        void Construct(const FArguments& Args)
        {
            using namespace MiningMobileUI;
            Player = Args._Player;
            GConfig->GetBool(TEXT("BrainMining.MobileUI"), TEXT("GuideCollapsed"), bCollapsed, GGameUserSettingsIni);
            const auto CompleteColor = FLinearColor::FromSRGBColor(FColor(150, 231, 174));
            ChildSlot
            [
                SAssignNew(Panel, SVerticalBox)
                + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Left)
                [
                    SNew(SBox).HeightOverride(48).WidthOverride(72)
                    [SNew(SButton).Tag(TEXT("MobileGuideToggle")).ButtonStyle(FCoreStyle::Get(), "NoBorder")
                        .ContentPadding(0).OnClicked_Lambda([this]()
                        {
                            bCollapsed = !bCollapsed;
                            GConfig->SetBool(TEXT("BrainMining.MobileUI"), TEXT("GuideCollapsed"), bCollapsed, GGameUserSettingsIni);
                            GConfig->Flush(false, GGameUserSettingsIni);
                            return FReply::Handled();
                        })
                        [SNew(SBorder).BorderImage(Brush(TEXT("panel"))).BorderBackgroundColor(Ink().CopyWithNewOpacity(.9f)).Padding(FMargin(10,4))
                            [SNew(SHorizontalBox)
                              + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                                [SNew(SBox).WidthOverride(30).HeightOverride(30)
                                    [SNew(SImage).Image(Brush(TEXT("guide_flag"))).ColorAndOpacity(Cream()).Visibility(EVisibility::HitTestInvisible)]]
                              + SHorizontalBox::Slot().AutoWidth().Padding(5,0,0,0).VAlign(VAlign_Center)
                                [SNew(SBox).WidthOverride(10).HeightOverride(10)
                                    [SNew(SImage).Image(Brush(TEXT("play"))).Visibility(EVisibility::HitTestInvisible).ColorAndOpacity(Cream().CopyWithNewOpacity(.72f)).RenderTransformPivot(FVector2D(.5))
                                        .RenderTransform_Lambda([this](){return FSlateRenderTransform(FQuat2D(bCollapsed ? 0.f : UE_HALF_PI));})]]]]]
                ]
                + SVerticalBox::Slot().AutoHeight()
                [
                    SNew(SBorder).Tag(TEXT("MobileGuideTasks")).BorderImage(Brush(TEXT("panel"))).BorderBackgroundColor(Ink().CopyWithNewOpacity(.8f))
                        .Visibility_Lambda([this](){return !bCollapsed && !TaskText.IsEmpty() ? EVisibility::HitTestInvisible : EVisibility::Collapsed;})
                        .Padding(FMargin(12,7))
                        [SAssignNew(Rows, STextBlock).Font(BrainMiningFonts::Style("Regular",17)).ColorAndOpacity(Cream()).WrapTextAt(305).LineHeightPercentage(1.25f).ApplyLineHeightToBottomLine(false)]
                ]
                + SVerticalBox::Slot().AutoHeight().Padding(0,3,0,0)
                [
                    SNew(SBorder).Tag(TEXT("MobileGuideComplete")).BorderImage(Brush(TEXT("panel"))).BorderBackgroundColor(Ink().CopyWithNewOpacity(.94f))
                        .Visibility_Lambda([this](){return NoticeSeconds > 0 ? EVisibility::HitTestInvisible : EVisibility::Collapsed;})
                        .Padding(FMargin(10,6))
                        [SNew(SHorizontalBox)
                            + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
                                [SNew(SBox).WidthOverride(24).HeightOverride(24)[SNew(SImage).Image(Brush(TEXT("check"))).ColorAndOpacity(CompleteColor)]]
                            + SHorizontalBox::Slot().AutoWidth().Padding(8,0,0,0).VAlign(VAlign_Center)
                                [SAssignNew(Notice, STextBlock).Font(BrainMiningFonts::Style("Bold",17)).ColorAndOpacity(CompleteColor).WrapTextAt(275)]]
                ]
            ];
            Panel->SetVisibility(EVisibility::Collapsed);
        }

        virtual void Tick(const FGeometry& Geometry, const double Time, const float Delta) override
        {
            SCompoundWidget::Tick(Geometry,Time,Delta);
            if (!Player.IsValid() || !Player->GetGameInstance()) return;
            auto* Saves = Player->GetGameInstance()->GetSubsystem<UMiningSaveSubsystem>();
            auto* Menu = Player->GetGameInstance()->GetSubsystem<UMiningExperienceSubsystem>();
            if (!Saves || !Player->IsMiningGUIEnabled() || Player->IsPaused() || Player->bShowMouseCursor ||
                Player->IsMoveInputIgnored() || Player->IsLookInputIgnored() || (Menu && Menu->IsMenuOpen()) ||
                AMiningOpening::IsOpening(Player->GetWorld()))
            {
                Panel->SetVisibility(EVisibility::Collapsed);
                return;
            }

            NoticeSeconds = FMath::Max(0.f, NoticeSeconds - Delta);
            if (NoticeSeconds <= 0 && !Saves->CompletionNotices.IsEmpty())
            {
                Notice->SetText(Saves->CompletionNotices[0]);
                Saves->CompletionNotices.RemoveAt(0);
                NoticeSeconds = 2.6f;
            }

            // Rebuild rows only when progression or language changes.
            const int32 State = Saves->TutorialCompleted | (Saves->PrototypesFound << 6) |
                (int32(Saves->TutorialActive) << 12) | (int32(Saves->TutorialSoilPassed) << 13) |
                (int32(Saves->MuseumCircleTaskStarted) << 14) | (int32(Saves->MuseumCircleTaskCompleted) << 15);
            const auto Revision = FTextLocalizationManager::Get().GetTextRevision();
            if (State != LastState || Revision != LastRevision)
            {
                LastState = State;
                LastRevision = Revision;
                TArray<FString> Lines;
                auto Add = [&Lines](const TCHAR* Key){ Lines.Add(MiningText::Get(Key).ToString()); };
                const int32 Done = Saves->TutorialCompleted;
                if (Saves->TutorialActive && !Saves->TutorialSoilPassed && !Saves->MuseumCircleTaskStarted)
                    Add(TEXT("UI.Tutorial.Soil"));
                else if (Saves->TutorialActive)
                {
                    if (!(Done & 1)) Add(TEXT("UI.Tutorial.Copper"));
                    if (!(Done & 2)) Add(TEXT("UI.Tutorial.Iron"));
                    if ((Done & 3) == 3 && !(Done & 16)) Add((Done & 4) ? TEXT("UI.Tutorial.Upgrade2") : TEXT("UI.Tutorial.Upgrade1"));
                    if (Saves->PrototypesFound < 4) Add(TEXT("UI.Tutorial.Explore"));
                }
                if (Saves->MuseumCircleTaskStarted && !Saves->MuseumCircleTaskCompleted) Add(TEXT("UI.Museum.CircleTask"));
                TaskText = FString::Join(Lines, TEXT("\n"));
                Rows->SetText(FText::FromString(TaskText));
            }
            Panel->SetVisibility(TaskText.IsEmpty() && NoticeSeconds <= 0 ? EVisibility::Collapsed : EVisibility::SelfHitTestInvisible);
        }

    private:
        TWeakObjectPtr<ABrainMiningPlayerController> Player;
        TSharedPtr<SVerticalBox> Panel;
        TSharedPtr<STextBlock> Rows, Notice;
        FString TaskText;
        int32 LastState = INDEX_NONE;
        uint16 LastRevision = 0;
        float NoticeSeconds = 0;
        bool bCollapsed = false;
    };
}

TSharedRef<SWidget> MiningMobileUI::MakeTaskGuide(ABrainMiningPlayerController* Player)
{
    return SNew(SMobileTaskGuide).Player(Player);
}
