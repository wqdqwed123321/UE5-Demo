// Fill out your copyright notice in the Description page of Project Settings.


#include "CommonActivatableWidget/ActivatableWidget_Countdown.h"

#include "CommonTextBlock.h"
#include "Components/Image.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"

void UActivatableWidget_Countdown::NativeConstruct()
{
	Super::NativeConstruct();
	SetVisibility(ESlateVisibility::Collapsed);

	if (ProgressCircleImage)
	{
		ProgressMID = ProgressCircleImage->GetDynamicMaterial();
		UpdateProgressCircle();
	}

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->RegisterEmbeddedWidget(this);
	}
}

void UActivatableWidget_Countdown::SetCountdownDuration(float DurationSeconds)
{
	CountdownDuration = FMath::Max(0.f, DurationSeconds);
}

void UActivatableWidget_Countdown::StartCountdownWithDuration(float DurationSeconds)
{
	SetCountdownDuration(DurationSeconds);
	StartCountdown();
}

void UActivatableWidget_Countdown::StartCountdown()
{
	SetVisibility(ESlateVisibility::HitTestInvisible);

	const float Duration = CountdownDuration > KINDA_SMALL_NUMBER
		? CountdownDuration
		: static_cast<float>(CountdownSeconds);

	TotalTime = FMath::Max(0.f, Duration);
	RemainingTime = TotalTime;
	TotalSeconds = FMath::CeilToInt(TotalTime);
	RemainingSeconds = TotalSeconds;
	bIsPaused = false;

	UpdateProgressCircle();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CountdownTimerHandle);
		OnCountdownTick();
		World->GetTimerManager().SetTimer(
			CountdownTimerHandle,
			this,
			&UActivatableWidget_Countdown::OnCountdownTick,
			FMath::Max(CountdownTickInterval, 0.01f),
			true);
	}
}

void UActivatableWidget_Countdown::PauseCountdown()
{
	if (bIsPaused || RemainingTime <= 0.f) return;
	bIsPaused = true;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().PauseTimer(CountdownTimerHandle);
	}
}

void UActivatableWidget_Countdown::ResumeCountdown()
{
	if (!bIsPaused) return;
	bIsPaused = false;
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().UnPauseTimer(CountdownTimerHandle);
	}
}

void UActivatableWidget_Countdown::ResetCountdown()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(CountdownTimerHandle);
	}
	bIsPaused = false;
	RemainingTime = 0.f;
	TotalTime = 0.f;
	RemainingSeconds = 0;
	TotalSeconds = 0;
	SetProgressAlpha(0.f);
	SetVisibility(ESlateVisibility::Collapsed);
}

FText UActivatableWidget_Countdown::GetCountdownTimeText() const
{
	return FText::FromString(FString::Printf(TEXT("%.1f"), FMath::Max(0.f, RemainingTime)));
}

float UActivatableWidget_Countdown::GetProgressAlpha() const
{
	if (TotalTime <= KINDA_SMALL_NUMBER) return 0.f;
	return FMath::Clamp((TotalTime - RemainingTime) / TotalTime, 0.f, 1.f);
}

void UActivatableWidget_Countdown::SetProgressAlpha(float InAlpha)
{
	if (ProgressCircleImage && !ProgressMID)
	{
		ProgressMID = ProgressCircleImage->GetDynamicMaterial();
	}
	if (ProgressMID)
	{
		ProgressMID->SetScalarParameterValue(ProgressParameterName, FMath::Clamp(InAlpha, 0.f, 1.f));
	}
}

void UActivatableWidget_Countdown::UpdateProgressCircle()
{
	SetProgressAlpha(GetProgressAlpha());
}

void UActivatableWidget_Countdown::OnCountdownTick()
{
	if (RemainingTime <= KINDA_SMALL_NUMBER)
	{
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().ClearTimer(CountdownTimerHandle);
		}

		RemainingTime = 0.f;
		RemainingSeconds = 0;

		if (CountdownText)
		{
			CountdownText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), 0.f)));
		}

		OnCountdownFinished.Broadcast();
		if (IsActivated()) DeactivateWidget();
		else ResetCountdown();
		return;
	}

	if (CountdownText)
	{
		CountdownText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), RemainingTime)));
	}

	RemainingTime = FMath::Max(0.f, RemainingTime - CountdownTickInterval);
	RemainingSeconds = FMath::Max(0, FMath::CeilToInt(RemainingTime));

	UpdateProgressCircle();
}

void UActivatableWidget_Countdown::NativeOnActivated()
{
	Super::NativeOnActivated();

	StartCountdown();
}

void UActivatableWidget_Countdown::NativeOnDeactivated()
{
	ResetCountdown();

	Super::NativeOnDeactivated();
}
