// Fill out your copyright notice in the Description page of Project Settings.

#include "Settings/SettingsSubsystem.h"

#include "Settings/PUBGGameUserSettings.h"
#include "Localization/LocalizationLibrary.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "PlayerMappableKeySettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "UObject/ConstructorHelpers.h"

USettingsSubsystem::USettingsSubsystem()
{
	static ConstructorHelpers::FObjectFinder<UInputMappingContext> IMCFinder(TEXT("/Game/PUBG/Input/IMC_Character.IMC_Character"));
	if (IMCFinder.Succeeded())
	{
		DefaultMappingContext = IMCFinder.Object;
	}
}

void USettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	ULocalizationLibrary::ApplySavedLanguage();

	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->ApplyBrightness();
	}
}

UPUBGGameUserSettings* USettingsSubsystem::GetSettings() const
{
	return UPUBGGameUserSettings::GetPUBGGameUserSettings();
}

UEnhancedInputUserSettings* USettingsSubsystem::GetInputUserSettings() const
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (ULocalPlayer* LocalPlayer = GI->GetFirstGamePlayer())
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
			{
				return Subsystem->GetUserSettings();
			}
		}
	}
	return nullptr;
}

void USettingsSubsystem::EnsureMappingContextsRegistered() const
{
	if (bMappingContextsRegistered) return;

	if (UEnhancedInputUserSettings* UserSettings = GetInputUserSettings())
	{
		if (DefaultMappingContext)
		{
			UserSettings->RegisterInputMappingContext(DefaultMappingContext);
			const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings->GetActiveKeyProfile();
			UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: registered, profile rows=%d"), Profile ? Profile->GetPlayerMappingRows().Num() : -1);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: DefaultMappingContext is null"));
		}
		bMappingContextsRegistered = true;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: UserSettings null"));
	}
}

void USettingsSubsystem::SetInvertMouseY(bool bInvert)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetInvertMouseY(bInvert);
		OnSensitivityChanged.Broadcast();
	}
}

bool USettingsSubsystem::IsInvertMouseY() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->IsInvertMouseY() : false;
}

void USettingsSubsystem::SetGeneralSensitivity(float InValue)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetGeneralSensitivity(InValue);
		OnSensitivityChanged.Broadcast();
	}
}

float USettingsSubsystem::GetGeneralSensitivity() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetGeneralSensitivity() : 50.f;
}

void USettingsSubsystem::SetVerticalSensitivityMultiplier(float InValue)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetVerticalSensitivityMultiplier(InValue);
		OnSensitivityChanged.Broadcast();
	}
}

float USettingsSubsystem::GetVerticalSensitivityMultiplier() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetVerticalSensitivityMultiplier() : 1.f;
}

void USettingsSubsystem::SetADSSensitivity(float InValue)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetADSSensitivity(InValue);
		OnSensitivityChanged.Broadcast();
	}
}

float USettingsSubsystem::GetADSSensitivity() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetADSSensitivity() : 50.f;
}

void USettingsSubsystem::SetScopeSensitivity(float InValue)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetScopeSensitivity(InValue);
		OnSensitivityChanged.Broadcast();
	}
}

float USettingsSubsystem::GetScopeSensitivity() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetScopeSensitivity() : 50.f;
}

void USettingsSubsystem::SetInputMethod(EToggleableInputAction Action, EInputMethod Method)
{
	UPUBGGameUserSettings* Settings = GetSettings();
	if (!Settings) return;

	switch (Action)
	{
	case EToggleableInputAction::Lean: Settings->SetLeanInputMethod(Method); break;
	case EToggleableInputAction::Aim: Settings->SetAimInputMethod(Method); break;
	case EToggleableInputAction::Crouch: Settings->SetCrouchInputMethod(Method); break;
	case EToggleableInputAction::Sprint: Settings->SetSprintInputMethod(Method); break;
	}
	OnSensitivityChanged.Broadcast();
}

EInputMethod USettingsSubsystem::GetInputMethod(EToggleableInputAction Action) const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	if (!Settings) return EInputMethod::Toggle;

	switch (Action)
	{
	case EToggleableInputAction::Lean: return Settings->GetLeanInputMethod();
	case EToggleableInputAction::Aim: return Settings->GetAimInputMethod();
	case EToggleableInputAction::Crouch: return Settings->GetCrouchInputMethod();
	case EToggleableInputAction::Sprint: return Settings->GetSprintInputMethod();
	}
	return EInputMethod::Toggle;
}

float USettingsSubsystem::GetEffectiveSensitivity(bool bIsADS, bool bIsAiming) const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	if (!Settings) return 1.f;

	float Mult = Settings->GetGeneralSensitivity() / 50.f;
	if (bIsADS) Mult *= Settings->GetScopeSensitivity() / 50.f;
	else if (bIsAiming) Mult *= Settings->GetADSSensitivity() / 50.f;
	return Mult;
}

void USettingsSubsystem::SetGraphicsQuality(int32 InQualityLevel)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetOverallScalabilityLevel(FMath::Clamp(InQualityLevel, 0, 3));
		OnGraphicsChanged.Broadcast();
	}
}

int32 USettingsSubsystem::GetGraphicsQuality() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetOverallScalabilityLevel() : -1;
}

void USettingsSubsystem::SetScreenResolution(FIntPoint InResolution)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetScreenResolution(InResolution);
		OnGraphicsChanged.Broadcast();
	}
}

FIntPoint USettingsSubsystem::GetScreenResolution() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetScreenResolution() : FIntPoint::ZeroValue;
}

TArray<FIntPoint> USettingsSubsystem::GetAvailableResolutions() const
{
	TArray<FIntPoint> Result;
	UKismetSystemLibrary::GetSupportedFullscreenResolutions(Result);
	return Result;
}

void USettingsSubsystem::SetWindowMode(TEnumAsByte<EWindowMode::Type> InWindowMode)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetFullscreenMode(InWindowMode);
		OnGraphicsChanged.Broadcast();
	}
}

TEnumAsByte<EWindowMode::Type> USettingsSubsystem::GetWindowMode() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetFullscreenMode() : EWindowMode::WindowedFullscreen;
}

void USettingsSubsystem::SetVSyncEnabled(bool bEnabled)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetVSyncEnabled(bEnabled);
		OnGraphicsChanged.Broadcast();
	}
}

bool USettingsSubsystem::IsVSyncEnabled() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->IsVSyncEnabled() : false;
}

void USettingsSubsystem::SetFrameRateLimit(float InLimit)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetFrameRateLimit(InLimit);
		OnGraphicsChanged.Broadcast();
	}
}

float USettingsSubsystem::GetFrameRateLimit() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetFrameRateLimit() : 0.f;
}

void USettingsSubsystem::SetBrightness(float InValue)
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->SetBrightnessSliderValue(InValue);
		Settings->ApplyBrightness();
		OnGraphicsChanged.Broadcast();
	}
}

float USettingsSubsystem::GetBrightness() const
{
	const UPUBGGameUserSettings* Settings = GetSettings();
	return Settings ? Settings->GetBrightnessSliderValue() : 50.f;
}

void USettingsSubsystem::ApplyAndSaveGraphicsSettings()
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->ApplySettings(false);
		OnGraphicsChanged.Broadcast();
	}
}

void USettingsSubsystem::SaveAllSettings()
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->ApplySettings(false);
		Settings->SaveSettings();
	}
	if (UEnhancedInputUserSettings* InputSettings = GetInputUserSettings())
	{
		InputSettings->ApplySettings();
		InputSettings->SaveSettings();
	}
}

bool USettingsSubsystem::GetKeyMappingForAction(const UInputAction* Action, EPlayerMappableKeySlot Slot, FName& OutMappingName, FKey& OutKey) const
{
	if (!Action) return false;

	EnsureMappingContextsRegistered();
	const UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (!Profile) return false;

	const TMap<FName, FKeyMappingRow>& Rows = Profile->GetPlayerMappingRows();
	for (const TPair<FName, FKeyMappingRow>& Pair : Rows)
	{
		for (const FPlayerKeyMapping& Mapping : Pair.Value.Mappings)
		{
			if (Mapping.GetAssociatedInputAction() == Action && Mapping.GetSlot() == Slot)
			{
				OutMappingName = Mapping.GetMappingName();
				OutKey = Mapping.GetCurrentKey();
				return true;
			}
		}
	}
	return false;
}

FKey USettingsSubsystem::GetActionKey(const UInputAction* Action, EPlayerMappableKeySlot Slot)
{
	FName MappingName;
	FKey Key;
	if (GetKeyMappingForAction(Action, Slot, MappingName, Key))
	{
		return Key;
	}
	return EKeys::Invalid;
}

bool USettingsSubsystem::RebindActionKey(const UInputAction* Action, FKey NewKey, EPlayerMappableKeySlot Slot)
{
	FName MappingName;
	FKey OldKey;
	if (!GetKeyMappingForAction(Action, Slot, MappingName, OldKey)) return false;
	if (!NewKey.IsValid()) return false;

	UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (!Profile) return false;

	FMapPlayerKeyArgs Args;
	Args.MappingName = MappingName;
	Args.NewKey = NewKey;
	Args.Slot = Slot;

	FGameplayTagContainer FailureReason;
	UserSettings->MapPlayerKey(Args, FailureReason);
	UserSettings->ApplySettings();

	OnKeyBindingsChanged.Broadcast();
	return true;
}

TArray<FPUBGKeyBindingInfo> USettingsSubsystem::GetAllKeyBindings()
{
	TArray<FPUBGKeyBindingInfo> Result;

	EnsureMappingContextsRegistered();
	const UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (!Profile) return Result;

	const TMap<FName, FKeyMappingRow>& Rows = Profile->GetPlayerMappingRows();
	for (const TPair<FName, FKeyMappingRow>& Pair : Rows)
	{
		FPUBGKeyBindingInfo Info;
		Info.MappingName = Pair.Key;
		for (const FPlayerKeyMapping& Mapping : Pair.Value.Mappings)
		{
			Info.DisplayName = Mapping.GetDisplayName();
			Info.DisplayCategory = Mapping.GetDisplayCategory();
			if (!Info.Action) Info.Action = const_cast<UInputAction*>(Mapping.GetAssociatedInputAction());
			if (Mapping.GetSlot() == EPlayerMappableKeySlot::First) Info.PrimaryKey = Mapping.GetCurrentKey();
			else if (Mapping.GetSlot() == EPlayerMappableKeySlot::Second) Info.SecondaryKey = Mapping.GetCurrentKey();
		}
		Result.Add(Info);
	}
	return Result;
}

FKey USettingsSubsystem::GetMappingKey(FName MappingName, EPlayerMappableKeySlot Slot)
{
	EnsureMappingContextsRegistered();
	const UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (Profile)
	{
		bool bProfileKnowsMapping = false;
		const TMap<FName, FKeyMappingRow>& Rows = Profile->GetPlayerMappingRows();
		for (const TPair<FName, FKeyMappingRow>& Pair : Rows)
		{
			for (const FPlayerKeyMapping& Mapping : Pair.Value.Mappings)
			{
				if (Mapping.GetMappingName() == MappingName)
				{
					bProfileKnowsMapping = true;
					if (Mapping.GetSlot() == Slot)
					{
						return Mapping.GetCurrentKey();
					}
				}
			}
		}
		if (bProfileKnowsMapping)
		{
			return EKeys::Invalid;
		}
	}

	if (DefaultMappingContext && Slot == EPlayerMappableKeySlot::First)
	{
		for (const FEnhancedActionKeyMapping& ContextMapping : DefaultMappingContext->GetMappings())
		{
			const UPlayerMappableKeySettings* KeySettings = ContextMapping.GetPlayerMappableKeySettings();
			if (KeySettings && KeySettings->GetMappingName() == MappingName)
			{
				return ContextMapping.Key;
			}
		}
	}
	return EKeys::Invalid;
}

bool USettingsSubsystem::RebindMappingKey(FName MappingName, FKey NewKey, EPlayerMappableKeySlot Slot)
{
	if (MappingName.IsNone() || !NewKey.IsValid()) return false;

	EnsureMappingContextsRegistered();
	UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (!Profile) return false;

	TArray<FName> Conflicts;
	const TMap<FName, FKeyMappingRow>& Rows = Profile->GetPlayerMappingRows();
	for (const TPair<FName, FKeyMappingRow>& Pair : Rows)
	{
		for (const FPlayerKeyMapping& Mapping : Pair.Value.Mappings)
		{
			if (Mapping.GetMappingName() != MappingName && Mapping.GetCurrentKey() == NewKey)
			{
				Conflicts.Add(Mapping.GetMappingName());
			}
		}
	}
	for (const FName& ConflictName : Conflicts)
	{
		if (FKeyMappingRow* ConflictRow = Profile->FindKeyMappingRowMutable(ConflictName))
		{
			for (FPlayerKeyMapping& Mapping : ConflictRow->Mappings)
			{
				if (Mapping.GetCurrentKey() == NewKey)
				{
					Mapping.SetCurrentKey(EKeys::Invalid);
				}
			}
		}
	}

	FMapPlayerKeyArgs Args;
	Args.MappingName = MappingName;
	Args.NewKey = NewKey;
	Args.Slot = Slot;
	Args.bCreateMatchingSlotIfNeeded = true;

	FGameplayTagContainer FailureReason;
	UserSettings->MapPlayerKey(Args, FailureReason);
	UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: rebind %s -> %s, fail=%s, conflicts=%d"),
		*MappingName.ToString(), *NewKey.ToString(), *FailureReason.ToStringSimple(), Conflicts.Num());
	if (!FailureReason.IsEmpty() && DefaultMappingContext)
	{
		bMappingContextsRegistered = false;
		EnsureMappingContextsRegistered();
		FailureReason.Reset();
		UserSettings->MapPlayerKey(Args, FailureReason);
		UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: retry rebind %s, fail=%s"), *MappingName.ToString(), *FailureReason.ToStringSimple());
	}
	UserSettings->ApplySettings();

	OnKeyBindingsChanged.Broadcast();
	return true;
}

UInputAction* USettingsSubsystem::FindActionByKey(FKey Key)
{
	if (!Key.IsValid()) return nullptr;

	EnsureMappingContextsRegistered();
	const UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	const UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (!Profile) return nullptr;

	const TMap<FName, FKeyMappingRow>& Rows = Profile->GetPlayerMappingRows();
	for (const TPair<FName, FKeyMappingRow>& Pair : Rows)
	{
		for (const FPlayerKeyMapping& Mapping : Pair.Value.Mappings)
		{
			if (Mapping.GetCurrentKey() == Key)
			{
				return const_cast<UInputAction*>(Mapping.GetAssociatedInputAction());
			}
		}
	}
	return nullptr;
}

void USettingsSubsystem::ResetKeyBindings()
{
	EnsureMappingContextsRegistered();
	if (UEnhancedInputUserSettings* UserSettings = GetInputUserSettings())
	{
		if (UEnhancedPlayerMappableKeyProfile* Profile = UserSettings->GetActiveKeyProfile())
		{
			Profile->ResetToDefault();
			UserSettings->ApplySettings();
			OnKeyBindingsChanged.Broadcast();
		}
	}
}

bool USettingsSubsystem::ClearMappingKey(FName MappingName, EPlayerMappableKeySlot Slot)
{
	if (MappingName.IsNone()) return false;

	EnsureMappingContextsRegistered();
	UEnhancedInputUserSettings* UserSettings = GetInputUserSettings();
	UEnhancedPlayerMappableKeyProfile* Profile = UserSettings ? UserSettings->GetActiveKeyProfile() : nullptr;
	if (!Profile) return false;

	FKeyMappingRow* Row = Profile->FindKeyMappingRowMutable(MappingName);
	if (!Row) return false;

	bool bCleared = false;
	for (FPlayerKeyMapping& Mapping : Row->Mappings)
	{
		if (Mapping.GetSlot() == Slot)
		{
			Mapping.SetCurrentKey(EKeys::Invalid);
			bCleared = true;
		}
	}
	if (bCleared)
	{
		UserSettings->ApplySettings();
		OnKeyBindingsChanged.Broadcast();
	}
	return bCleared;
}

void USettingsSubsystem::RevertUnsavedChanges()
{
	if (UPUBGGameUserSettings* Settings = GetSettings())
	{
		Settings->LoadSettings(true);
		Settings->ApplySettings(false);
		Settings->ApplyBrightness();
	}
	OnSensitivityChanged.Broadcast();
	OnGraphicsChanged.Broadcast();
	OnKeyBindingsChanged.Broadcast();
}
