// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "InputCoreTypes.h"
#include "GenericPlatform/GenericWindow.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "PUBGType.h"
#include "SettingsSubsystem.generated.h"

class UInputAction;
class UInputMappingContext;
class UPUBGGameUserSettings;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingsChanged);

USTRUCT(BlueprintType)
struct FPUBGKeyBindingInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FName MappingName;

	UPROPERTY(BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(BlueprintReadOnly)
	FText DisplayCategory;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UInputAction> Action;

	UPROPERTY(BlueprintReadOnly)
	FKey PrimaryKey;

	UPROPERTY(BlueprintReadOnly)
	FKey SecondaryKey;
};

UCLASS()
class PUBG_API USettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	USettingsSubsystem();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable)
	void SetInvertMouseY(bool bInvert);

	UFUNCTION(BlueprintPure)
	bool IsInvertMouseY() const;

	UFUNCTION(BlueprintCallable)
	void SetGeneralSensitivity(float InValue);

	UFUNCTION(BlueprintPure)
	float GetGeneralSensitivity() const;

	UFUNCTION(BlueprintCallable)
	void SetVerticalSensitivityMultiplier(float InValue);

	UFUNCTION(BlueprintPure)
	float GetVerticalSensitivityMultiplier() const;

	UFUNCTION(BlueprintCallable)
	void SetADSSensitivity(float InValue);

	UFUNCTION(BlueprintPure)
	float GetADSSensitivity() const;

	UFUNCTION(BlueprintCallable)
	void SetScopeSensitivity(float InValue);

	UFUNCTION(BlueprintPure)
	float GetScopeSensitivity() const;

	UFUNCTION(BlueprintCallable)
	void SetInputMethod(EToggleableInputAction Action, EInputMethod Method);

	UFUNCTION(BlueprintPure)
	EInputMethod GetInputMethod(EToggleableInputAction Action) const;

	UFUNCTION(BlueprintPure)
	float GetEffectiveSensitivity(bool bIsADS, bool bIsAiming) const;

	UFUNCTION(BlueprintCallable)
	void SetGraphicsQuality(int32 InQualityLevel);

	UFUNCTION(BlueprintPure)
	int32 GetGraphicsQuality() const;

	UFUNCTION(BlueprintCallable)
	void SetScreenResolution(FIntPoint InResolution);

	UFUNCTION(BlueprintPure)
	FIntPoint GetScreenResolution() const;

	UFUNCTION(BlueprintPure)
	TArray<FIntPoint> GetAvailableResolutions() const;

	UFUNCTION(BlueprintCallable)
	void SetWindowMode(TEnumAsByte<EWindowMode::Type> InWindowMode);

	UFUNCTION(BlueprintPure)
	TEnumAsByte<EWindowMode::Type> GetWindowMode() const;

	UFUNCTION(BlueprintCallable)
	void SetVSyncEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure)
	bool IsVSyncEnabled() const;

	UFUNCTION(BlueprintCallable)
	void SetFrameRateLimit(float InLimit);

	UFUNCTION(BlueprintPure)
	float GetFrameRateLimit() const;

	UFUNCTION(BlueprintCallable)
	void SetBrightness(float InValue);

	UFUNCTION(BlueprintPure)
	float GetBrightness() const;

	UFUNCTION(BlueprintCallable)
	void ApplyAndSaveGraphicsSettings();

	UFUNCTION(BlueprintCallable)
	void SaveAllSettings();

	UFUNCTION(BlueprintCallable)
	FKey GetActionKey(const UInputAction* Action, EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First);

	UFUNCTION(BlueprintCallable)
	bool RebindActionKey(const UInputAction* Action, FKey NewKey, EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First);

	UFUNCTION(BlueprintCallable)
	TArray<FPUBGKeyBindingInfo> GetAllKeyBindings();

	UFUNCTION(BlueprintCallable)
	FKey GetMappingKey(FName MappingName, EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First);

	UFUNCTION(BlueprintCallable)
	bool RebindMappingKey(FName MappingName, FKey NewKey, EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First);

	UFUNCTION(BlueprintCallable)
	bool ClearMappingKey(FName MappingName, EPlayerMappableKeySlot Slot = EPlayerMappableKeySlot::First);

	UFUNCTION(BlueprintCallable)
	void RevertUnsavedChanges();

	UFUNCTION(BlueprintCallable)
	UInputAction* FindActionByKey(FKey Key);

	UFUNCTION(BlueprintCallable)
	void ResetKeyBindings();

	UPROPERTY(BlueprintAssignable)
	FOnSettingsChanged OnSensitivityChanged;

	UPROPERTY(BlueprintAssignable)
	FOnSettingsChanged OnGraphicsChanged;

	UPROPERTY(BlueprintAssignable)
	FOnSettingsChanged OnKeyBindingsChanged;

protected:
	UPUBGGameUserSettings* GetSettings() const;

	UEnhancedInputUserSettings* GetInputUserSettings() const;

	void EnsureMappingContextsRegistered() const;

	bool GetKeyMappingForAction(const UInputAction* Action, EPlayerMappableKeySlot Slot, FName& OutMappingName, FKey& OutKey) const;

private:
	UPROPERTY()
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	mutable bool bMappingContextsRegistered = false;
};
