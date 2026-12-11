// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "PUBGType.h"
#include "PUBGGameUserSettings.generated.h"

UCLASS()
class PUBG_API UPUBGGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	static UPUBGGameUserSettings* GetPUBGGameUserSettings();

	bool IsInvertMouseY() const { return bInvertMouseY; }

	void SetInvertMouseY(bool bValue) { bInvertMouseY = bValue; }

	float GetGeneralSensitivity() const { return GeneralSensitivity; }

	void SetGeneralSensitivity(float InValue) { GeneralSensitivity = FMath::Clamp(InValue, 1.f, 100.f); }

	float GetVerticalSensitivityMultiplier() const { return VerticalSensitivityMultiplier; }

	void SetVerticalSensitivityMultiplier(float InValue) { VerticalSensitivityMultiplier = FMath::Clamp(InValue, 0.5f, 2.f); }

	float GetADSSensitivity() const { return ADSSensitivity; }

	void SetADSSensitivity(float InValue) { ADSSensitivity = FMath::Clamp(InValue, 1.f, 100.f); }

	float GetScopeSensitivity() const { return ScopeSensitivity; }

	void SetScopeSensitivity(float InValue) { ScopeSensitivity = FMath::Clamp(InValue, 1.f, 100.f); }

	float GetBrightnessSliderValue() const { return BrightnessSlider; }

	void SetBrightnessSliderValue(float InValue) { BrightnessSlider = FMath::Clamp(InValue, 0.f, 100.f); }

	EInputMethod GetLeanInputMethod() const { return LeanInputMethod; }

	void SetLeanInputMethod(EInputMethod InValue) { LeanInputMethod = InValue; }

	EInputMethod GetAimInputMethod() const { return AimInputMethod; }

	void SetAimInputMethod(EInputMethod InValue) { AimInputMethod = InValue; }

	EInputMethod GetCrouchInputMethod() const { return CrouchInputMethod; }

	void SetCrouchInputMethod(EInputMethod InValue) { CrouchInputMethod = InValue; }

	EInputMethod GetSprintInputMethod() const { return SprintInputMethod; }

	void SetSprintInputMethod(EInputMethod InValue) { SprintInputMethod = InValue; }

	void ApplyBrightness();

protected:
	UPROPERTY(config)
	bool bInvertMouseY = false;
	UPROPERTY(config)
	float GeneralSensitivity = 50.f;
	UPROPERTY(config)
	float VerticalSensitivityMultiplier = 1.f;
	UPROPERTY(config)
	float ADSSensitivity = 50.f;
	UPROPERTY(config)
	float ScopeSensitivity = 50.f;
	UPROPERTY(config)
	float BrightnessSlider = 50.f;
	UPROPERTY(config)
	EInputMethod LeanInputMethod = EInputMethod::Hold;
	UPROPERTY(config)
	EInputMethod AimInputMethod = EInputMethod::Toggle;
	UPROPERTY(config)
	EInputMethod CrouchInputMethod = EInputMethod::Toggle;
	UPROPERTY(config)
	EInputMethod SprintInputMethod = EInputMethod::Hold;
};
