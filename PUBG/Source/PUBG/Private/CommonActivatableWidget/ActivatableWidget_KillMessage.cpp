// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_KillMessage.h"

#include "CommonUserWidget/CommonUserWidget_KillMessageLine.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"

void UActivatableWidget_KillMessage::NativeConstruct()
{
	Super::NativeConstruct();

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->RegisterEmbeddedWidget(this);
	}

	if (Text_KillCount)
	{
		Text_KillCount->SetRenderTransformPivot(FVector2D(0.5f, 0.5f));
	}
}

void UActivatableWidget_KillMessage::PlayKillCountPulse()
{
	CountPulseElapsed = 0.f;
	bCountPulsePlaying = true;
	Text_KillCount->SetRenderScale(FVector2D(1.f, 1.f));
}

void UActivatableWidget_KillMessage::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!bCountPulsePlaying || !Text_KillCount) return;

	CountPulseElapsed += InDeltaTime;
	constexpr float FirstPhaseDuration = 0.08f;
	constexpr float TotalDuration = 0.24f;

	float Scale = 1.f;
	if (CountPulseElapsed < FirstPhaseDuration)
	{
		const float Alpha = FMath::Clamp(CountPulseElapsed / FirstPhaseDuration, 0.f, 1.f);
		Scale = FMath::Lerp(1.f, 1.3f, Alpha);
	}
	else if (CountPulseElapsed < TotalDuration)
	{
		const float Alpha = FMath::Clamp((CountPulseElapsed - FirstPhaseDuration) / (TotalDuration - FirstPhaseDuration), 0.f, 1.f);
		Scale = FMath::Lerp(1.3f, 1.f, Alpha);
	}
	else
	{
		bCountPulsePlaying = false;
	}

	Text_KillCount->SetRenderScale(FVector2D(Scale, Scale));
}

void UActivatableWidget_KillMessage::InitMessage(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, int32 KillCount, EKillMessageRole Role, bool bZombieKill, bool bZoneDeath)
{
	if (LineClass && Box_MessageLines)
	{
		UCommonUserWidget_KillMessageLine* Line = CreateWidget<UCommonUserWidget_KillMessageLine>(GetOwningPlayer(), LineClass);
		if (Line)
		{
			Line->SetupLine(KillerName, VictimName, WeaponName, bKnock, bFriendlyFire, Role, bZombieKill, bZoneDeath);
			Box_MessageLines->AddChild(Line);

			if (UVerticalBoxSlot* LineSlot = Cast<UVerticalBoxSlot>(Line->Slot))
			{
				LineSlot->SetHorizontalAlignment(HAlign_Center);
			}

			while (Box_MessageLines->GetChildrenCount() > MaxLines)
			{
				Box_MessageLines->RemoveChildAt(0);
			}

			FTimerHandle RemoveHandle;
			TWeakObjectPtr<UCommonUserWidget_KillMessageLine> WeakLine = Line;
			GetWorld()->GetTimerManager().SetTimer(RemoveHandle,
				FTimerDelegate::CreateWeakLambda(this, [this, WeakLine]()
				{
					if (!WeakLine.IsValid() || !Box_MessageLines) return;
					WeakLine->PlayExitAnimation();

					FTimerHandle FinalRemoveHandle;
					GetWorld()->GetTimerManager().SetTimer(FinalRemoveHandle,
						FTimerDelegate::CreateWeakLambda(this, [this, WeakLine]()
						{
							if (WeakLine.IsValid() && Box_MessageLines)
							{
								Box_MessageLines->RemoveChild(WeakLine.Get());
							}
						}), 0.2f, false);
				}), LineLifetime, false);
		}
	}

	if (Role == EKillMessageRole::Killer && Text_KillCount)
	{
		if (bFriendlyFire)
		{
			Text_KillCount->SetText(NSLOCTEXT("PUBG", "KillMessage_FriendlyFire", "攻击队友"));
			Text_KillCount->SetVisibility(ESlateVisibility::SelfHitTestInvisible);

			GetWorld()->GetTimerManager().ClearTimer(CountHideTimer);
			GetWorld()->GetTimerManager().SetTimer(CountHideTimer,
				FTimerDelegate::CreateWeakLambda(this, [this]()
				{
					if (!Text_KillCount) return;
					if (LastKillCount > 0)
					{
						Text_KillCount->SetText(FText::Format(NSLOCTEXT("PUBG", "KillMessage_KillCount", "{0} 淘汰数"), FText::AsNumber(LastKillCount)));
					}
					else
					{
						Text_KillCount->SetVisibility(ESlateVisibility::Collapsed);
					}
				}), LineLifetime, false);
		}
		else if (!bKnock && KillCount > 0)
		{
			LastKillCount = KillCount;
			Text_KillCount->SetText(FText::Format(NSLOCTEXT("PUBG", "KillMessage_KillCount", "{0} 淘汰数"), FText::AsNumber(KillCount)));
			Text_KillCount->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
			PlayKillCountPulse();

			GetWorld()->GetTimerManager().ClearTimer(CountHideTimer);
			GetWorld()->GetTimerManager().SetTimer(CountHideTimer,
				FTimerDelegate::CreateWeakLambda(this, [this]()
				{
					if (Text_KillCount)
					{
						Text_KillCount->SetVisibility(ESlateVisibility::Collapsed);
					}
				}), LineLifetime, false);
		}
	}
}
