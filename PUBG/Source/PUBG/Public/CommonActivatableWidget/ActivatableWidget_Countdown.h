// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_Countdown.generated.h"

class UCommonTextBlock;
class UImage;
class UMaterialInstanceDynamic;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCountdownFinished);

UCLASS()
class PUBG_API UActivatableWidget_Countdown : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void StartCountdown();

	UFUNCTION(BlueprintCallable)
	void SetCountdownDuration(float DurationSeconds);

	UFUNCTION(BlueprintCallable)
	void StartCountdownWithDuration(float DurationSeconds);

	UFUNCTION(BlueprintCallable)
	void PauseCountdown();

	UFUNCTION(BlueprintCallable)
	void ResumeCountdown();

	UFUNCTION(BlueprintCallable)
	void ResetCountdown();

	UFUNCTION(BlueprintPure)
	FText GetCountdownTimeText() const;

	UFUNCTION(BlueprintPure)
	bool IsCountingDown() const { return RemainingTime > 0.f; }

	UFUNCTION(BlueprintPure)
	float GetProgressAlpha() const;

	UFUNCTION(BlueprintCallable)
	void SetProgressAlpha(float InAlpha);

	UFUNCTION()
	void OnCountdownTick();

protected:
	virtual void NativeConstruct() override;

	virtual void NativeOnActivated() override;

	virtual void NativeOnDeactivated() override;

public:
	UPROPERTY(BlueprintAssignable)
	FOnCountdownFinished OnCountdownFinished;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float CountdownDuration = 3.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	float CountdownTickInterval = 0.1f;

	UPROPERTY(BlueprintReadOnly)
	float RemainingTime = 0.f;

	UPROPERTY(BlueprintReadOnly)
	float TotalTime = 0.f;

	UPROPERTY(BlueprintReadOnly)
	int32 RemainingSeconds = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 TotalSeconds = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	int32 CountdownSeconds = 60;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> CountdownText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> ProgressCircleImage;

	UPROPERTY(EditDefaultsOnly, Category = "Countdown")
	FName ProgressParameterName = TEXT("Progress");

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> ProgressMID;

	void UpdateProgressCircle();

private:
	FTimerHandle CountdownTimerHandle;
	bool bIsPaused = false;
};
