// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_KillMessageLine.h"

#include "Components/TextBlock.h"

void UCommonUserWidget_KillMessageLine::SetupLine(const FString& KillerName, const FString& VictimName, const FString& WeaponName, bool bKnock, bool bFriendlyFire, EKillMessageRole Role, bool bZombieKill, bool bZoneDeath)
{
	if (bZoneDeath)
	{
		Text_Killer->SetText(Role == EKillMessageRole::Victim ? FText::GetEmpty() : FText::FromString(VictimName));
		Text_Weapon->SetText(FText::GetEmpty());
		Text_Action->SetText(Role == EKillMessageRole::Victim
			? NSLOCTEXT("PUBG", "KML_ZoneVictim", "你被毒死了")
			: NSLOCTEXT("PUBG", "KML_ZoneOther", "被毒死了"));
		Text_Victim->SetText(FText::GetEmpty());
	}
	else
	{
		switch (Role)
		{
		case EKillMessageRole::Killer:
			Text_Killer->SetText(NSLOCTEXT("PUBG", "KML_You", "你"));
			Text_Victim->SetText(FText::FromString(TEXT(" ") + VictimName));
			break;
		case EKillMessageRole::Victim:
			Text_Killer->SetText(FText::FromString(KillerName));
			Text_Victim->SetText(NSLOCTEXT("PUBG", "KML_YouVictim", " 你"));
			break;
		case EKillMessageRole::Teammate:
		default:
			Text_Killer->SetText(FText::FromString(KillerName));
			Text_Victim->SetText(FText::FromString(TEXT(" ") + VictimName));
			break;
		}

		Text_Weapon->SetText(WeaponName.IsEmpty() ? FText::GetEmpty() : FText::Format(NSLOCTEXT("PUBG", "KML_WithWeapon", "用{0}"), FText::FromString(WeaponName)));

		if (bZombieKill)
		{
			Text_Action->SetText(NSLOCTEXT("PUBG", "KML_ZombieKill", "击杀了"));
		}
		else
		{
			Text_Action->SetText(bKnock ? NSLOCTEXT("PUBG", "KML_Knock", "击倒了") : NSLOCTEXT("PUBG", "KML_Kill", "淘汰了"));
		}
	}
	Text_Action->SetColorAndOpacity(FSlateColor(FLinearColor(1.f, 0.35f, 0.1f, 1.f)));

	SetRenderTransformPivot(FVector2D(0.5f, 0.5f));
	SetRenderScale(FVector2D(0.65f, 0.65f));
	SetRenderTranslation(FVector2D(0.f, -12.f));
	SetRenderOpacity(0.f);
	EntryAnimElapsed = 0.f;
	bEntryAnimPlaying = true;
}

void UCommonUserWidget_KillMessageLine::PlayExitAnimation()
{
	EntryAnimElapsed = 0.f;
	ExitAnimElapsed = 0.f;
	bEntryAnimPlaying = false;
	bExitAnimPlaying = true;
	SetRenderOpacity(1.f);
}

void UCommonUserWidget_KillMessageLine::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (bExitAnimPlaying)
	{
		ExitAnimElapsed += InDeltaTime;
		constexpr float ExitDuration = 0.2f;
		const float Alpha = FMath::Clamp(ExitAnimElapsed / ExitDuration, 0.f, 1.f);
		SetRenderTranslation(FVector2D(0.f, FMath::Lerp(0.f, -24.f, Alpha)));
		SetRenderOpacity(1.f - Alpha);
		if (Alpha >= 1.f) bExitAnimPlaying = false;
		return;
	}

	if (!bEntryAnimPlaying) return;

	EntryAnimElapsed += InDeltaTime;
	constexpr float FirstPhaseDuration = 0.1f;
	constexpr float TotalDuration = 0.28f;

	float Scale = 1.f;
	float TranslationY = 0.f;
	if (EntryAnimElapsed < FirstPhaseDuration)
	{
		const float Alpha = FMath::Clamp(EntryAnimElapsed / FirstPhaseDuration, 0.f, 1.f);
		Scale = FMath::Lerp(0.65f, 1.15f, Alpha);
		TranslationY = FMath::Lerp(-12.f, 2.f, Alpha);
		SetRenderOpacity(Alpha);
	}
	else if (EntryAnimElapsed < TotalDuration)
	{
		const float Alpha = FMath::Clamp((EntryAnimElapsed - FirstPhaseDuration) / (TotalDuration - FirstPhaseDuration), 0.f, 1.f);
		Scale = FMath::Lerp(1.15f, 1.f, Alpha);
		TranslationY = FMath::Lerp(2.f, 0.f, Alpha);
		SetRenderOpacity(1.f);
	}
	else
	{
		SetRenderOpacity(1.f);
		bEntryAnimPlaying = false;
	}

	SetRenderScale(FVector2D(Scale, Scale));
	SetRenderTranslation(FVector2D(0.f, TranslationY));
}
