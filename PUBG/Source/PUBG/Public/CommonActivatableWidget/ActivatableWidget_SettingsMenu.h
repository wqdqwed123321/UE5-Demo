// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "CommonActivatableWidget/ActivatableWidget_ConfirmDialog.h"
#include "GenericPlatform/GenericWindow.h"
#include "PUBGType.h"
#include "ActivatableWidget_SettingsMenu.generated.h"

class UTextBlock;
class USlider;
class UComboBoxString;
class UScrollBox;
class UWidgetSwitcher;
class UCommonButtonBase;
class UCommonButton_General;
class UCommonUserWidget_KeyBindRow;

UCLASS()
class PUBG_API UActivatableWidget_SettingsMenu : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	virtual void NativeConstruct() override;

	virtual void NativeOnDeactivated() override;

	virtual bool NativeOnHandleBackAction() override;

	UActivatableWidget_SettingsMenu(const FObjectInitializer& ObjectInitializer);

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_AimMethod;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_Apply;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_Back;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_CrouchMethod;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_Default;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_InvertMouse;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_LeanMethod;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_SprintMethod;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabControl;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabGameplay;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabGraphics;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabKeybind;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabSound;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_VSync;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UComboBoxString> ComboBox_GraphicsQuality;
	UPROPERTY()
	TObjectPtr<UComboBoxString> ComboBox_Language;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UComboBoxString> ComboBox_Resolution;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UComboBoxString> ComboBox_WindowMode;
	UFUNCTION()
	void HandleADSSliderChanged(float Value);

	UFUNCTION()
	void HandleAimMethodClicked();

	UFUNCTION()
	void HandleApply();

	UFUNCTION()
	void HandleBack();

	UFUNCTION()
	void HandleBrightnessSliderChanged(float Value);

	UFUNCTION()
	void HandleCrouchMethodClicked();

	UFUNCTION()
	void HandleDefault();

	UFUNCTION()
	void HandleFrameRateSliderChanged(float Value);

	UFUNCTION()
	void HandleGeneralSliderChanged(float Value);

	UFUNCTION()
	void HandleGraphicsQualityChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleInvertMouseClicked();

	UFUNCTION()
	void HandleKeyBindingsChanged();

	UFUNCTION()
	void HandleLanguageChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleLeanMethodClicked();

	UFUNCTION()
	void HandleResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleScopeSliderChanged(float Value);

	UFUNCTION()
	void HandleSprintMethodClicked();

	UFUNCTION()
	void HandleTabControl();

	UFUNCTION()
	void HandleTabGameplay();

	UFUNCTION()
	void HandleTabGraphics();

	UFUNCTION()
	void HandleTabKeybind();

	UFUNCTION()
	void HandleTabSound();

	UFUNCTION()
	void HandleUnsavedConfirmResult(EConfirmDialogResult Result);

	void HandleUnsavedDialogClosed();

	UFUNCTION()
	void HandleVSyncClicked();

	UFUNCTION()
	void HandleVerticalSliderChanged(float Value);

	UFUNCTION()
	void HandleWindowModeChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	bool HasUnsavedChanges() const;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget_KeyBindRow> KeyBindRowClass;
	UFUNCTION()
	void MarkDirty();

	void PopulateKeyBindList();

	void PopulateOptionCombos();

	void RefreshControlTab();

	void RefreshGameplayTab();

	void RefreshGraphicsTab();

	void RefreshInputMethodButtons();

	void RevertToSnapshot();

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UScrollBox> ScrollBox_KeybindList;

	void SetupLanguageRow();

	void ShowTab(int32 TabIndex);

	void ShowUnsavedConfirmDialog();

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_ADS;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_Brightness;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_FrameRate;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_General;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_Scope;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_Vertical;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidgetSwitcher> Switcher_Content;

	void TakeSnapshot();

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_ADSValue;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_BrightnessValue;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_FrameRateValue;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_GeneralValue;
	UPROPERTY()
	TObjectPtr<UTextBlock> Text_Language;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_ScopeValue;
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_VerticalValue;

	void ToggleInputMethod(EToggleableInputAction Action);

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UBaseCommonActivatableWidget> UnsavedDialogClass;

	void UpdateTabHighlight();

private:
	int32 CurrentTabIndex = 0;
	struct FSettingsMenuSnapshot
	{
		bool bInvertY = false;
		float General = 0.f;
		float Vertical = 0.f;
		float ADS = 0.f;
		float Scope = 0.f;
		EInputMethod LeanMethod = EInputMethod::Toggle;
		EInputMethod AimMethod = EInputMethod::Toggle;
		EInputMethod CrouchMethod = EInputMethod::Toggle;
		EInputMethod SprintMethod = EInputMethod::Toggle;
		int32 Quality = 0;
		FIntPoint Resolution = FIntPoint::ZeroValue;
		TEnumAsByte<EWindowMode::Type> WindowMode = EWindowMode::WindowedFullscreen;
		bool bVSync = false;
		float FrameRate = 0.f;
		float Brightness = 0.f;
		FString Language;
		TArray<FName> KeyMappingNames;
		TArray<FKey> KeyMappingPrimaryKeys;
		TArray<FKey> KeyMappingSecondaryKeys;
		bool bValid = false;
	};
	FString PendingLanguage;
	FSettingsMenuSnapshot Snapshot;
	bool bHandlersBound = false;
	bool bRefreshingControls = false;
	bool bSettingsDirty = false;
	bool bUnsavedDialogPending = false;
};
