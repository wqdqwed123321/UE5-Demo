// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_SettingsMenu.h"

#include "Blueprint/WidgetTree.h"
#include "CommonButtonBase.h"
#include "CommonButtonBase/CommonButton_General.h"
#include "CommonUserWidget/CommonUserWidget_KeyBindRow.h"
#include "Components/Border.h"
#include "Components/ComboBoxString.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/WidgetSwitcher.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "Localization/LocalizationLibrary.h"
#include "PUBGGameplayTag.h"
#include "Settings/SettingsSubsystem.h"

TOptional<FUIInputConfig> UActivatableWidget_SettingsMenu::GetDesiredInputConfig() const
{
	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::NoCapture, false);
	Config.bIgnoreLookInput = true;
	return Config;
}

UActivatableWidget_SettingsMenu::UActivatableWidget_SettingsMenu(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	UnsavedDialogClass = TSoftClassPtr<UBaseCommonActivatableWidget>(FSoftObjectPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_ActivatableWidget_ConfirmDialog.WBP_ActivatableWidget_ConfirmDialog_C")));
}

namespace PUBGSettingsMenuTab
{
	constexpr int32 Graphics = 0;
	constexpr int32 Sound = 1;
	constexpr int32 Control = 2;
	constexpr int32 Keybind = 3;
	constexpr int32 Gameplay = 4;
}

void UActivatableWidget_SettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (UBorder* RootBorder = Cast<UBorder>(GetRootWidget()))
	{
		RootBorder->SetBrushColor(FLinearColor(0.008f, 0.01f, 0.016f, 0.88f));
	}

	SetupLanguageRow();

	if (!bHandlersBound)
	{
		bHandlersBound = true;

		if (Button_TabGraphics) Button_TabGraphics->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleTabGraphics);
		if (Button_TabSound) Button_TabSound->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleTabSound);
		if (Button_TabControl) Button_TabControl->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleTabControl);
		if (Button_TabKeybind) Button_TabKeybind->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleTabKeybind);
		if (Button_TabGameplay) Button_TabGameplay->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleTabGameplay);

		if (Button_Apply) Button_Apply->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleApply);
		if (Button_Back) Button_Back->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleBack);
		if (Button_Default) Button_Default->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleDefault);

		auto SetLabel = [](UCommonButtonBase* Btn, const FText& Label)
		{
			if (UCommonButton_General* GeneralBtn = Cast<UCommonButton_General>(Btn))
			{
				GeneralBtn->SetButtonLabel(Label);
			}
		};
		SetLabel(Button_TabGraphics, NSLOCTEXT("PUBG.Settings", "TabGraphics", "图像"));
		SetLabel(Button_TabSound, NSLOCTEXT("PUBG.Settings", "TabSound", "声音"));
		SetLabel(Button_TabControl, NSLOCTEXT("PUBG.Settings", "TabControl", "控制"));
		SetLabel(Button_TabKeybind, NSLOCTEXT("PUBG.Settings", "TabKeybind", "按键设置"));
		SetLabel(Button_TabGameplay, NSLOCTEXT("PUBG.Settings", "TabGameplay", "游戏玩法"));
		SetLabel(Button_Apply, NSLOCTEXT("PUBG.Settings", "Apply", "应用"));
		SetLabel(Button_Back, NSLOCTEXT("PUBG.Settings", "Back", "返回"));
		SetLabel(Button_Default, NSLOCTEXT("PUBG.Settings", "Default", "默认"));

		if (Button_InvertMouse)
		{
			Button_InvertMouse->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleInvertMouseClicked);
		}
		if (Button_LeanMethod)
		{
			Button_LeanMethod->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleLeanMethodClicked);
		}
		if (Button_AimMethod)
		{
			Button_AimMethod->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleAimMethodClicked);
		}
		if (Button_CrouchMethod)
		{
			Button_CrouchMethod->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleCrouchMethodClicked);
		}
		if (Button_SprintMethod)
		{
			Button_SprintMethod->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleSprintMethodClicked);
		}
		if (Slider_General)
		{
			Slider_General->OnValueChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleGeneralSliderChanged);
		}
		if (Slider_Vertical)
		{
			Slider_Vertical->OnValueChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleVerticalSliderChanged);
		}
		if (Slider_ADS)
		{
			Slider_ADS->OnValueChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleADSSliderChanged);
		}
		if (Slider_Scope)
		{
			Slider_Scope->OnValueChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleScopeSliderChanged);
		}
		if (ComboBox_GraphicsQuality)
		{
			ComboBox_GraphicsQuality->OnSelectionChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleGraphicsQualityChanged);
		}
		if (ComboBox_Resolution)
		{
			ComboBox_Resolution->OnSelectionChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleResolutionChanged);
		}
		if (ComboBox_WindowMode)
		{
			ComboBox_WindowMode->OnSelectionChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleWindowModeChanged);
		}
		if (Button_VSync)
		{
			Button_VSync->OnClicked().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleVSyncClicked);
		}
		if (Slider_FrameRate)
		{
			Slider_FrameRate->OnValueChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleFrameRateSliderChanged);
		}
		if (Slider_Brightness)
		{
			Slider_Brightness->OnValueChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleBrightnessSliderChanged);
		}
		if (ComboBox_Language)
		{
			ComboBox_Language->OnSelectionChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleLanguageChanged);
		}
		if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
		{
			Settings->OnKeyBindingsChanged.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleKeyBindingsChanged);
		}
	}

	if (Slider_General)
	{
		Slider_General->SetMinValue(1.f);
		Slider_General->SetMaxValue(100.f);
	}
	if (Slider_Vertical)
	{
		Slider_Vertical->SetMinValue(0.5f);
		Slider_Vertical->SetMaxValue(2.f);
	}
	if (Slider_ADS)
	{
		Slider_ADS->SetMinValue(1.f);
		Slider_ADS->SetMaxValue(100.f);
	}
	if (Slider_Scope)
	{
		Slider_Scope->SetMinValue(1.f);
		Slider_Scope->SetMaxValue(100.f);
	}
	PopulateOptionCombos();
	if (ComboBox_Resolution)
	{
		ComboBox_Resolution->ClearOptions();
		if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
		{
			for (const FIntPoint& Res : Settings->GetAvailableResolutions())
			{
				ComboBox_Resolution->AddOption(FString::Printf(TEXT("%d x %d"), Res.X, Res.Y));
			}
		}
	}
	if (Slider_FrameRate)
	{
		Slider_FrameRate->SetMinValue(0.f);
		Slider_FrameRate->SetMaxValue(300.f);
	}
	if (Slider_Brightness)
	{
		Slider_Brightness->SetMinValue(0.f);
		Slider_Brightness->SetMaxValue(100.f);
	}
	if (Text_Language)
	{
		Text_Language->SetText(NSLOCTEXT("PUBG.Settings", "LanguageLabel", "语言"));
	}

	RefreshControlTab();
	RefreshGraphicsTab();
	RefreshGameplayTab();
	RefreshInputMethodButtons();
	PopulateKeyBindList();
	ShowTab(PUBGSettingsMenuTab::Graphics);
	TakeSnapshot();
}

void UActivatableWidget_SettingsMenu::HandleKeyBindingsChanged()
{
	MarkDirty();
	PopulateKeyBindList();
}

void UActivatableWidget_SettingsMenu::MarkDirty()
{
	bSettingsDirty = true;
}

void UActivatableWidget_SettingsMenu::TakeSnapshot()
{
	USettingsSubsystem* Settings = GetGameInstance() ? GetGameInstance()->GetSubsystem<USettingsSubsystem>() : nullptr;
	if (!Settings)
	{
		Snapshot.bValid = false;
		return;
	}

	Snapshot.bInvertY = Settings->IsInvertMouseY();
	Snapshot.General = Settings->GetGeneralSensitivity();
	Snapshot.Vertical = Settings->GetVerticalSensitivityMultiplier();
	Snapshot.ADS = Settings->GetADSSensitivity();
	Snapshot.Scope = Settings->GetScopeSensitivity();
	Snapshot.LeanMethod = Settings->GetInputMethod(EToggleableInputAction::Lean);
	Snapshot.AimMethod = Settings->GetInputMethod(EToggleableInputAction::Aim);
	Snapshot.CrouchMethod = Settings->GetInputMethod(EToggleableInputAction::Crouch);
	Snapshot.SprintMethod = Settings->GetInputMethod(EToggleableInputAction::Sprint);
	Snapshot.Quality = Settings->GetGraphicsQuality();
	Snapshot.Resolution = Settings->GetScreenResolution();
	Snapshot.WindowMode = Settings->GetWindowMode();
	Snapshot.bVSync = Settings->IsVSyncEnabled();
	Snapshot.FrameRate = Settings->GetFrameRateLimit();
	Snapshot.Brightness = Settings->GetBrightness();
	Snapshot.Language = ULocalizationLibrary::GetCurrentLanguage();

	Snapshot.KeyMappingNames.Reset();
	Snapshot.KeyMappingPrimaryKeys.Reset();
	Snapshot.KeyMappingSecondaryKeys.Reset();
	for (const FPUBGKeyBindingInfo& Info : Settings->GetAllKeyBindings())
	{
		Snapshot.KeyMappingNames.Add(Info.MappingName);
		Snapshot.KeyMappingPrimaryKeys.Add(Info.PrimaryKey);
		Snapshot.KeyMappingSecondaryKeys.Add(Info.SecondaryKey);
	}

	Snapshot.bValid = true;
}

bool UActivatableWidget_SettingsMenu::HasUnsavedChanges() const
{
	if (bSettingsDirty) return true;
	if (!Snapshot.bValid) return false;

	USettingsSubsystem* Settings = GetGameInstance() ? GetGameInstance()->GetSubsystem<USettingsSubsystem>() : nullptr;
	if (!Settings) return false;

	return Snapshot.bInvertY != Settings->IsInvertMouseY()
		|| !FMath::IsNearlyEqual(Snapshot.General, Settings->GetGeneralSensitivity())
		|| !FMath::IsNearlyEqual(Snapshot.Vertical, Settings->GetVerticalSensitivityMultiplier())
		|| !FMath::IsNearlyEqual(Snapshot.ADS, Settings->GetADSSensitivity())
		|| !FMath::IsNearlyEqual(Snapshot.Scope, Settings->GetScopeSensitivity())
		|| Snapshot.LeanMethod != Settings->GetInputMethod(EToggleableInputAction::Lean)
		|| Snapshot.AimMethod != Settings->GetInputMethod(EToggleableInputAction::Aim)
		|| Snapshot.CrouchMethod != Settings->GetInputMethod(EToggleableInputAction::Crouch)
		|| Snapshot.SprintMethod != Settings->GetInputMethod(EToggleableInputAction::Sprint)
		|| Snapshot.Quality != Settings->GetGraphicsQuality()
		|| Snapshot.Resolution != Settings->GetScreenResolution()
		|| Snapshot.WindowMode != Settings->GetWindowMode()
		|| Snapshot.bVSync != Settings->IsVSyncEnabled()
		|| !FMath::IsNearlyEqual(Snapshot.FrameRate, Settings->GetFrameRateLimit())
		|| !FMath::IsNearlyEqual(Snapshot.Brightness, Settings->GetBrightness())
		|| Snapshot.Language != PendingLanguage;
}

void UActivatableWidget_SettingsMenu::RevertToSnapshot()
{
	if (!Snapshot.bValid)
	{
		return;
	}

	USettingsSubsystem* Settings = GetGameInstance() ? GetGameInstance()->GetSubsystem<USettingsSubsystem>() : nullptr;
	if (!Settings)
	{
		return;
	}

	const bool bPrevRefreshing = bRefreshingControls;
	bRefreshingControls = true;

	Settings->SetInvertMouseY(Snapshot.bInvertY);
	Settings->SetGeneralSensitivity(Snapshot.General);
	Settings->SetVerticalSensitivityMultiplier(Snapshot.Vertical);
	Settings->SetADSSensitivity(Snapshot.ADS);
	Settings->SetScopeSensitivity(Snapshot.Scope);
	Settings->SetInputMethod(EToggleableInputAction::Lean, Snapshot.LeanMethod);
	Settings->SetInputMethod(EToggleableInputAction::Aim, Snapshot.AimMethod);
	Settings->SetInputMethod(EToggleableInputAction::Crouch, Snapshot.CrouchMethod);
	Settings->SetInputMethod(EToggleableInputAction::Sprint, Snapshot.SprintMethod);
	Settings->SetGraphicsQuality(Snapshot.Quality);
	Settings->SetScreenResolution(Snapshot.Resolution);
	Settings->SetWindowMode(Snapshot.WindowMode);
	Settings->SetVSyncEnabled(Snapshot.bVSync);
	Settings->SetFrameRateLimit(Snapshot.FrameRate);
	Settings->SetBrightness(Snapshot.Brightness);

	bRefreshingControls = bPrevRefreshing;

	for (int32 Index = 0; Index < Snapshot.KeyMappingNames.Num(); ++Index)
	{
		const FName MappingName = Snapshot.KeyMappingNames[Index];
		if (Snapshot.KeyMappingPrimaryKeys.IsValidIndex(Index) && Snapshot.KeyMappingPrimaryKeys[Index].IsValid())
		{
			Settings->RebindMappingKey(MappingName, Snapshot.KeyMappingPrimaryKeys[Index], EPlayerMappableKeySlot::First);
		}
		if (Snapshot.KeyMappingSecondaryKeys.IsValidIndex(Index) && Snapshot.KeyMappingSecondaryKeys[Index].IsValid())
		{
			Settings->RebindMappingKey(MappingName, Snapshot.KeyMappingSecondaryKeys[Index], EPlayerMappableKeySlot::Second);
		}
	}

	Settings->ApplyAndSaveGraphicsSettings();

	bSettingsDirty = false;

	PopulateKeyBindList();
	RefreshGraphicsTab();
	RefreshControlTab();
}

void UActivatableWidget_SettingsMenu::NativeOnDeactivated()
{
	if (HasUnsavedChanges())
	{
		RevertToSnapshot();
	}

	Super::NativeOnDeactivated();
}

bool UActivatableWidget_SettingsMenu::NativeOnHandleBackAction()
{
	if (HasUnsavedChanges())
	{
		ShowUnsavedConfirmDialog();
		return true;
	}
	return Super::NativeOnHandleBackAction();
}

void UActivatableWidget_SettingsMenu::ShowUnsavedConfirmDialog()
{
	if (bUnsavedDialogPending) return;

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || UnsavedDialogClass.IsNull())
	{
		DeactivateWidget();
		return;
	}

	bUnsavedDialogPending = true;
	UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Modal, UnsavedDialogClass,
		[this](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
		{
			if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				if (UActivatableWidget_ConfirmDialog* Dialog = Cast<UActivatableWidget_ConfirmDialog>(Widget))
				{
					Dialog->SetupDialog(
						NSLOCTEXT("PUBG.Settings", "UnsavedTitle", "未保存的更改"),
						NSLOCTEXT("PUBG.Settings", "UnsavedBody", "有未应用的更改，确定退出？"),
						EConfirmDialogType::ConfirmCancel,
						NSLOCTEXT("PUBG.Settings", "DiscardAndExit", "退出"),
						FText::GetEmpty(),
						NSLOCTEXT("PUBG.Settings", "KeepEditing", "继续编辑"));
					Dialog->OnResult.RemoveAll(this);
					Dialog->OnResult.AddDynamic(this, &UActivatableWidget_SettingsMenu::HandleUnsavedConfirmResult);
					Dialog->OnDeactivated().RemoveAll(this);
					Dialog->OnDeactivated().AddUObject(this, &UActivatableWidget_SettingsMenu::HandleUnsavedDialogClosed);
				}
			}
		});
}

void UActivatableWidget_SettingsMenu::HandleUnsavedConfirmResult(EConfirmDialogResult Result)
{
	bUnsavedDialogPending = false;

	if (Result == EConfirmDialogResult::Confirmed)
	{
		RevertToSnapshot();
		DeactivateWidget();
	}
}

void UActivatableWidget_SettingsMenu::HandleUnsavedDialogClosed()
{
	bUnsavedDialogPending = false;
}

void UActivatableWidget_SettingsMenu::HandleTabGraphics()
{
	ShowTab(PUBGSettingsMenuTab::Graphics);
}

void UActivatableWidget_SettingsMenu::HandleTabSound()
{
	ShowTab(PUBGSettingsMenuTab::Sound);
}

void UActivatableWidget_SettingsMenu::HandleTabControl()
{
	ShowTab(PUBGSettingsMenuTab::Control);
}

void UActivatableWidget_SettingsMenu::HandleTabKeybind()
{
	ShowTab(PUBGSettingsMenuTab::Keybind);
}

void UActivatableWidget_SettingsMenu::HandleTabGameplay()
{
	ShowTab(PUBGSettingsMenuTab::Gameplay);
}

void UActivatableWidget_SettingsMenu::HandleApply()
{
	bool bLanguageChanged = false;
	if (!PendingLanguage.Equals(ULocalizationLibrary::GetCurrentLanguage()))
	{
		ULocalizationLibrary::SetLanguage(PendingLanguage);
		bLanguageChanged = true;
	}
	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SaveAllSettings();
	}
	if (bLanguageChanged)
	{

		bRefreshingControls = true;
		PopulateOptionCombos();
		bRefreshingControls = false;
		RefreshGraphicsTab();
		RefreshGameplayTab();
	}
	bSettingsDirty = false;
	TakeSnapshot();
}

void UActivatableWidget_SettingsMenu::HandleBack()
{
	if (HasUnsavedChanges())
	{
		ShowUnsavedConfirmDialog();
		return;
	}
	DeactivateWidget();
}

void UActivatableWidget_SettingsMenu::HandleDefault()
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	switch (CurrentTabIndex)
	{
	case PUBGSettingsMenuTab::Graphics:
		Settings->SetGraphicsQuality(2);
		Settings->SetWindowMode(EWindowMode::WindowedFullscreen);
		Settings->SetVSyncEnabled(false);
		Settings->SetFrameRateLimit(0.f);
		Settings->SetBrightness(50.f);
		RefreshGraphicsTab();
		break;
	case PUBGSettingsMenuTab::Control:
		Settings->SetInvertMouseY(false);
		Settings->SetGeneralSensitivity(50.f);
		Settings->SetVerticalSensitivityMultiplier(1.f);
		Settings->SetADSSensitivity(50.f);
		Settings->SetScopeSensitivity(50.f);
		Settings->SetInputMethod(EToggleableInputAction::Lean, EInputMethod::Hold);
		Settings->SetInputMethod(EToggleableInputAction::Aim, EInputMethod::Toggle);
		Settings->SetInputMethod(EToggleableInputAction::Crouch, EInputMethod::Toggle);
		Settings->SetInputMethod(EToggleableInputAction::Sprint, EInputMethod::Hold);
		RefreshControlTab();
		RefreshInputMethodButtons();
		break;
	case PUBGSettingsMenuTab::Keybind:
		Settings->ResetKeyBindings();
		PopulateKeyBindList();
		break;
	case PUBGSettingsMenuTab::Gameplay:
		PendingLanguage = TEXT("zh");
		if (ComboBox_Language)
		{
			bRefreshingControls = true;
			ComboBox_Language->SetSelectedIndex(0);
			bRefreshingControls = false;
		}
		break;
	default:
		break;
	}
}

void UActivatableWidget_SettingsMenu::HandleInvertMouseClicked()
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	Settings->SetInvertMouseY(!Settings->IsInvertMouseY());
	RefreshControlTab();
}

void UActivatableWidget_SettingsMenu::HandleLeanMethodClicked()
{
	ToggleInputMethod(EToggleableInputAction::Lean);
}

void UActivatableWidget_SettingsMenu::HandleAimMethodClicked()
{
	ToggleInputMethod(EToggleableInputAction::Aim);
}

void UActivatableWidget_SettingsMenu::HandleCrouchMethodClicked()
{
	ToggleInputMethod(EToggleableInputAction::Crouch);
}

void UActivatableWidget_SettingsMenu::HandleSprintMethodClicked()
{
	ToggleInputMethod(EToggleableInputAction::Sprint);
}

void UActivatableWidget_SettingsMenu::ToggleInputMethod(EToggleableInputAction Action)
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	const EInputMethod Current = Settings->GetInputMethod(Action);
	Settings->SetInputMethod(Action, Current == EInputMethod::Toggle ? EInputMethod::Hold : EInputMethod::Toggle);
	RefreshInputMethodButtons();
}

void UActivatableWidget_SettingsMenu::RefreshInputMethodButtons()
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	auto SetMethodLabel = [Settings](UCommonButton_General* Btn, EToggleableInputAction Action)
	{
		if (!Btn) return;
		Btn->SetButtonLabel(Settings->GetInputMethod(Action) == EInputMethod::Toggle
			? NSLOCTEXT("PUBG.Settings", "MethodToggle", "切换")
			: NSLOCTEXT("PUBG.Settings", "MethodHold", "长按"));
	};
	SetMethodLabel(Button_LeanMethod, EToggleableInputAction::Lean);
	SetMethodLabel(Button_AimMethod, EToggleableInputAction::Aim);
	SetMethodLabel(Button_CrouchMethod, EToggleableInputAction::Crouch);
	SetMethodLabel(Button_SprintMethod, EToggleableInputAction::Sprint);
}

void UActivatableWidget_SettingsMenu::HandleGeneralSliderChanged(float Value)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetGeneralSensitivity(FMath::RoundToFloat(Value));
	}
	if (Text_GeneralValue)
	{
		Text_GeneralValue->SetText(FText::AsNumber(FMath::RoundToInt(Value)));
	}
}

void UActivatableWidget_SettingsMenu::HandleVerticalSliderChanged(float Value)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetVerticalSensitivityMultiplier(FMath::RoundToFloat(Value * 10.f) / 10.f);
	}
	if (Text_VerticalValue)
	{
		Text_VerticalValue->SetText(FText::AsNumber(FMath::RoundToFloat(Value * 10.f) / 10.f));
	}
}

void UActivatableWidget_SettingsMenu::HandleADSSliderChanged(float Value)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetADSSensitivity(FMath::RoundToFloat(Value));
	}
	if (Text_ADSValue)
	{
		Text_ADSValue->SetText(FText::AsNumber(FMath::RoundToInt(Value)));
	}
}

void UActivatableWidget_SettingsMenu::HandleScopeSliderChanged(float Value)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetScopeSensitivity(FMath::RoundToFloat(Value));
	}
	if (Text_ScopeValue)
	{
		Text_ScopeValue->SetText(FText::AsNumber(FMath::RoundToInt(Value)));
	}
}

void UActivatableWidget_SettingsMenu::HandleGraphicsQualityChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetGraphicsQuality(ComboBox_GraphicsQuality ? ComboBox_GraphicsQuality->FindOptionIndex(SelectedItem) : 2);
	}
}

void UActivatableWidget_SettingsMenu::HandleResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bRefreshingControls) return;

	FString XStr, YStr;
	if (SelectedItem.Split(TEXT(" x "), &XStr, &YStr))
	{
		if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
		{
			Settings->SetScreenResolution(FIntPoint(FCString::Atoi(*XStr), FCString::Atoi(*YStr)));
		}
	}
}

void UActivatableWidget_SettingsMenu::HandleWindowModeChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bRefreshingControls) return;

	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings || !ComboBox_WindowMode) return;

	const int32 Index = ComboBox_WindowMode->FindOptionIndex(SelectedItem);
	switch (Index)
	{
	case 0: Settings->SetWindowMode(EWindowMode::Fullscreen); break;
	case 1: Settings->SetWindowMode(EWindowMode::WindowedFullscreen); break;
	case 2: Settings->SetWindowMode(EWindowMode::Windowed); break;
	default: break;
	}
}

void UActivatableWidget_SettingsMenu::HandleVSyncClicked()
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	Settings->SetVSyncEnabled(!Settings->IsVSyncEnabled());
	RefreshGraphicsTab();
}

void UActivatableWidget_SettingsMenu::HandleFrameRateSliderChanged(float Value)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetFrameRateLimit(FMath::RoundToFloat(Value));
	}
	if (Text_FrameRateValue)
	{
		const int32 IntValue = FMath::RoundToInt(Value);
		Text_FrameRateValue->SetText(IntValue <= 0 ? NSLOCTEXT("PUBG.Settings", "Unlimited", "无限制") : FText::AsNumber(IntValue));
	}
}

void UActivatableWidget_SettingsMenu::HandleBrightnessSliderChanged(float Value)
{
	if (bRefreshingControls) return;

	if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
	{
		Settings->SetBrightness(FMath::RoundToFloat(Value));
	}
	if (Text_BrightnessValue)
	{
		Text_BrightnessValue->SetText(FText::AsNumber(FMath::RoundToInt(Value)));
	}
}

void UActivatableWidget_SettingsMenu::HandleLanguageChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bRefreshingControls) return;

	if (ComboBox_Language)
	{
		PendingLanguage = ComboBox_Language->GetSelectedIndex() == 1 ? TEXT("en") : TEXT("zh");
	}
}

void UActivatableWidget_SettingsMenu::PopulateOptionCombos()
{
	if (ComboBox_GraphicsQuality)
	{
		ComboBox_GraphicsQuality->ClearOptions();
		ComboBox_GraphicsQuality->AddOption(NSLOCTEXT("PUBG", "Quality_Low", "低").ToString());
		ComboBox_GraphicsQuality->AddOption(NSLOCTEXT("PUBG", "Quality_Medium", "中").ToString());
		ComboBox_GraphicsQuality->AddOption(NSLOCTEXT("PUBG", "Quality_High", "高").ToString());
		ComboBox_GraphicsQuality->AddOption(NSLOCTEXT("PUBG", "Quality_Ultra", "超高").ToString());
	}
	if (ComboBox_WindowMode)
	{
		ComboBox_WindowMode->ClearOptions();
		ComboBox_WindowMode->AddOption(NSLOCTEXT("PUBG", "Window_Fullscreen", "全屏").ToString());
		ComboBox_WindowMode->AddOption(NSLOCTEXT("PUBG", "Window_Borderless", "无边框窗口").ToString());
		ComboBox_WindowMode->AddOption(NSLOCTEXT("PUBG", "Window_Windowed", "窗口化").ToString());
	}
	if (ComboBox_Language)
	{
		ComboBox_Language->ClearOptions();
		ComboBox_Language->AddOption(NSLOCTEXT("PUBG.Settings", "LanguageZH", "简体中文").ToString());
		ComboBox_Language->AddOption(NSLOCTEXT("PUBG.Settings", "LanguageEN", "English").ToString());
	}
}

void UActivatableWidget_SettingsMenu::RefreshGameplayTab()
{
	PendingLanguage = ULocalizationLibrary::GetCurrentLanguage();

	if (Text_Language)
	{
		Text_Language->SetText(NSLOCTEXT("PUBG.Settings", "LanguageLabel", "语言"));
	}
	if (ComboBox_Language)
	{
		bRefreshingControls = true;
		ComboBox_Language->SetSelectedIndex(PendingLanguage.StartsWith(TEXT("en")) ? 1 : 0);
		bRefreshingControls = false;
	}
}

void UActivatableWidget_SettingsMenu::SetupLanguageRow()
{
	if (Text_Language && ComboBox_Language) return;

	USizeBox* PanelGame = Cast<USizeBox>(GetWidgetFromName(TEXT("Panel_Gameplay")));
	if (!PanelGame) return;

	UHorizontalBox* HBox = WidgetTree->ConstructWidget<UHorizontalBox>(UHorizontalBox::StaticClass(), TEXT("HBox_Language"));

	Text_Language = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("Text_Language"));
	FSlateFontInfo FontInfo = Text_Language->GetFont();
	FontInfo.Size = 24.f;
	Text_Language->SetFont(FontInfo);
	Text_Language->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	if (UHorizontalBoxSlot* LabelSlot = HBox->AddChildToHorizontalBox(Text_Language))
	{
		LabelSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
		LabelSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}

	ComboBox_Language = WidgetTree->ConstructWidget<UComboBoxString>(UComboBoxString::StaticClass(), TEXT("ComboBox_Language"));
	if (UHorizontalBoxSlot* ComboSlot = HBox->AddChildToHorizontalBox(ComboBox_Language))
	{
		ComboSlot->SetVerticalAlignment(EVerticalAlignment::VAlign_Center);
		ComboSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
	}

	PanelGame->SetContent(HBox);
}

void UActivatableWidget_SettingsMenu::ShowTab(int32 TabIndex)
{
	CurrentTabIndex = TabIndex;

	if (Switcher_Content)
	{
		Switcher_Content->SetActiveWidgetIndex(TabIndex);
	}

	UpdateTabHighlight();

	if (TabIndex == PUBGSettingsMenuTab::Keybind)
	{
		PopulateKeyBindList();
	}
}

void UActivatableWidget_SettingsMenu::RefreshControlTab()
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	bRefreshingControls = true;

	if (Button_InvertMouse)
	{
		Button_InvertMouse->SetButtonLabel(Settings->IsInvertMouseY()
			? NSLOCTEXT("PUBG.Settings", "Enabled", "启用")
			: NSLOCTEXT("PUBG.Settings", "Disabled", "禁用"));
	}
	if (Slider_General) Slider_General->SetValue(Settings->GetGeneralSensitivity());
	if (Text_GeneralValue) Text_GeneralValue->SetText(FText::AsNumber(FMath::RoundToInt(Settings->GetGeneralSensitivity())));
	if (Slider_Vertical) Slider_Vertical->SetValue(Settings->GetVerticalSensitivityMultiplier());
	if (Text_VerticalValue) Text_VerticalValue->SetText(FText::AsNumber(Settings->GetVerticalSensitivityMultiplier()));
	if (Slider_ADS) Slider_ADS->SetValue(Settings->GetADSSensitivity());
	if (Text_ADSValue) Text_ADSValue->SetText(FText::AsNumber(FMath::RoundToInt(Settings->GetADSSensitivity())));
	if (Slider_Scope) Slider_Scope->SetValue(Settings->GetScopeSensitivity());
	if (Text_ScopeValue) Text_ScopeValue->SetText(FText::AsNumber(FMath::RoundToInt(Settings->GetScopeSensitivity())));

	bRefreshingControls = false;
}

void UActivatableWidget_SettingsMenu::RefreshGraphicsTab()
{
	USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>();
	if (!Settings) return;

	bRefreshingControls = true;

	if (ComboBox_GraphicsQuality)
	{
		const int32 Quality = FMath::Clamp(Settings->GetGraphicsQuality(), 0, 3);
		ComboBox_GraphicsQuality->SetSelectedIndex(Quality);
	}
	if (ComboBox_Resolution)
	{
		const FIntPoint Res = Settings->GetScreenResolution();
		ComboBox_Resolution->SetSelectedOption(FString::Printf(TEXT("%d x %d"), Res.X, Res.Y));
	}
	if (ComboBox_WindowMode)
	{
		switch (Settings->GetWindowMode())
		{
		case EWindowMode::Fullscreen: ComboBox_WindowMode->SetSelectedIndex(0); break;
		case EWindowMode::WindowedFullscreen: ComboBox_WindowMode->SetSelectedIndex(1); break;
		case EWindowMode::Windowed: ComboBox_WindowMode->SetSelectedIndex(2); break;
		default: ComboBox_WindowMode->SetSelectedIndex(1); break;
		}
	}
	if (Button_VSync)
	{
		Button_VSync->SetButtonLabel(Settings->IsVSyncEnabled()
			? NSLOCTEXT("PUBG.Settings", "Enabled", "启用")
			: NSLOCTEXT("PUBG.Settings", "Disabled", "禁用"));
	}
	if (Slider_FrameRate) Slider_FrameRate->SetValue(Settings->GetFrameRateLimit());
	if (Text_FrameRateValue)
	{
		const int32 IntValue = FMath::RoundToInt(Settings->GetFrameRateLimit());
		Text_FrameRateValue->SetText(IntValue <= 0 ? NSLOCTEXT("PUBG.Settings", "Unlimited", "无限制") : FText::AsNumber(IntValue));
	}
	if (Slider_Brightness) Slider_Brightness->SetValue(Settings->GetBrightness());
	if (Text_BrightnessValue) Text_BrightnessValue->SetText(FText::AsNumber(FMath::RoundToInt(Settings->GetBrightness())));

	bRefreshingControls = false;
}

void UActivatableWidget_SettingsMenu::PopulateKeyBindList()
{
	if (!ScrollBox_KeybindList) return;

	struct FKeyBindEntry
	{
		FName MappingName;
		FText DisplayName;
	};

	static const TArray<FKeyBindEntry> Entries = {
		{TEXT("MoveForward"), NSLOCTEXT("PUBG.KeyBind", "MoveForward", "前进")},
		{TEXT("MoveBackward"), NSLOCTEXT("PUBG.KeyBind", "MoveBackward", "后退")},
		{TEXT("MoveLeft"), NSLOCTEXT("PUBG.KeyBind", "MoveLeft", "扫射左侧")},
		{TEXT("MoveRight"), NSLOCTEXT("PUBG.KeyBind", "MoveRight", "扫射右侧")},
		{TEXT("Jump"), NSLOCTEXT("PUBG.KeyBind", "Jump", "跳跃翻越")},
		{TEXT("Crouch"), NSLOCTEXT("PUBG.KeyBind", "Crouch", "蹲")},
		{TEXT("Sprint"), NSLOCTEXT("PUBG.KeyBind", "Sprint", "冲刺")},
		{TEXT("Walk"), NSLOCTEXT("PUBG.KeyBind", "Walk", "步行")},
		{TEXT("AutoMove"), NSLOCTEXT("PUBG.KeyBind", "AutoMove", "自动奔跑")},
		{TEXT("WeaponSlot1"), NSLOCTEXT("PUBG.KeyBind", "WeaponSlot1", "武器栏 1")},
		{TEXT("WeaponSlot2"), NSLOCTEXT("PUBG.KeyBind", "WeaponSlot2", "武器栏 2")},
		{TEXT("WeaponSlot3"), NSLOCTEXT("PUBG.KeyBind", "WeaponSlot3", "武器栏 3")},
		{TEXT("WeaponSlot4"), NSLOCTEXT("PUBG.KeyBind", "WeaponSlot4", "武器栏 4")},
		{TEXT("WeaponSlot5"), NSLOCTEXT("PUBG.KeyBind", "WeaponSlot5", "武器栏 5")},
		{TEXT("Fire"), NSLOCTEXT("PUBG.KeyBind", "Fire", "开火")},
		{TEXT("Aim"), NSLOCTEXT("PUBG.KeyBind", "Aim", "瞄准")},
		{TEXT("Reload"), NSLOCTEXT("PUBG.KeyBind", "Reload", "换弹")},
		{TEXT("ToggleFireMode"), NSLOCTEXT("PUBG.KeyBind", "ToggleFireMode", "切换开火模式")},
		{TEXT("LeanLeft"), NSLOCTEXT("PUBG.KeyBind", "LeanLeft", "左探头")},
		{TEXT("LeanRight"), NSLOCTEXT("PUBG.KeyBind", "LeanRight", "右探头")},
		{TEXT("Holster"), NSLOCTEXT("PUBG.KeyBind", "Holster", "收起武器")},
		{TEXT("Pickup"), NSLOCTEXT("PUBG.KeyBind", "Pickup", "互动")},
		{TEXT("ToggleBackpack"), NSLOCTEXT("PUBG.KeyBind", "ToggleBackpack", "背包")},
		{TEXT("ToggleMap"), NSLOCTEXT("PUBG.KeyBind", "ToggleMap", "地图")},
		{TEXT("MapMarker"), NSLOCTEXT("PUBG.KeyBind", "MapMarker", "地图标记")},
		{TEXT("TogglePerspective"), NSLOCTEXT("PUBG.KeyBind", "TogglePerspective", "切换视角")},
	};

	const int32 ChildCount = ScrollBox_KeybindList->GetChildrenCount();
	int32 EntryIndex = 0;
	for (int32 Index = 0; Index < ChildCount && EntryIndex < Entries.Num(); ++Index)
	{
		UWidget* Child = ScrollBox_KeybindList->GetChildAt(Index);
		if (UPanelWidget* Panel = Cast<UPanelWidget>(Child))
		{
			Child = Panel->GetChildrenCount() > 0 ? Panel->GetChildAt(0) : nullptr;
		}
		if (UCommonUserWidget_KeyBindRow* Row = Cast<UCommonUserWidget_KeyBindRow>(Child))
		{
			Row->SetupRow(Entries[EntryIndex].MappingName, Entries[EntryIndex].DisplayName);
			++EntryIndex;
		}
	}
}

void UActivatableWidget_SettingsMenu::UpdateTabHighlight()
{
	const FLinearColor ActiveColor(1.f, 1.f, 1.f, 1.f);
	const FLinearColor InactiveColor(0.55f, 0.55f, 0.55f, 1.f);

	auto SetTabColor = [&](UCommonButtonBase* Btn, bool bActive)
	{
		if (UCommonButton_General* GeneralBtn = Cast<UCommonButton_General>(Btn))
		{
			GeneralBtn->SetButtonLabelColor(bActive ? ActiveColor : InactiveColor);
		}
	};
	SetTabColor(Button_TabGraphics, CurrentTabIndex == PUBGSettingsMenuTab::Graphics);
	SetTabColor(Button_TabSound, CurrentTabIndex == PUBGSettingsMenuTab::Sound);
	SetTabColor(Button_TabControl, CurrentTabIndex == PUBGSettingsMenuTab::Control);
	SetTabColor(Button_TabKeybind, CurrentTabIndex == PUBGSettingsMenuTab::Keybind);
	SetTabColor(Button_TabGameplay, CurrentTabIndex == PUBGSettingsMenuTab::Gameplay);
}
