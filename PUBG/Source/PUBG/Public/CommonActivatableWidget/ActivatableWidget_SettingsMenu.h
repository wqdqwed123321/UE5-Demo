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
	UActivatableWidget_SettingsMenu(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual bool NativeOnHandleBackAction() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

protected:
	UFUNCTION()
	void HandleTabGraphics();

	UFUNCTION()
	void HandleTabSound();

	UFUNCTION()
	void HandleTabControl();

	UFUNCTION()
	void HandleTabKeybind();

	UFUNCTION()
	void HandleTabGameplay();

	UFUNCTION()
	void HandleApply();

	UFUNCTION()
	void HandleBack();

	UFUNCTION()
	void HandleDefault();

	UFUNCTION()
	void HandleKeyBindingsChanged();

	UFUNCTION()
	void HandleUnsavedConfirmResult(EConfirmDialogResult Result);

	UFUNCTION()
	void MarkDirty();

	void ShowUnsavedConfirmDialog();

	void HandleUnsavedDialogClosed();

	UFUNCTION()
	void HandleInvertMouseClicked();

	UFUNCTION()
	void HandleLeanMethodClicked();

	UFUNCTION()
	void HandleAimMethodClicked();

	UFUNCTION()
	void HandleCrouchMethodClicked();

	UFUNCTION()
	void HandleSprintMethodClicked();

	UFUNCTION()
	void HandleGeneralSliderChanged(float Value);

	UFUNCTION()
	void HandleVerticalSliderChanged(float Value);

	UFUNCTION()
	void HandleADSSliderChanged(float Value);

	UFUNCTION()
	void HandleScopeSliderChanged(float Value);

	UFUNCTION()
	void HandleGraphicsQualityChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleWindowModeChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	UFUNCTION()
	void HandleVSyncClicked();

	UFUNCTION()
	void HandleFrameRateSliderChanged(float Value);

	UFUNCTION()
	void HandleBrightnessSliderChanged(float Value);

	UFUNCTION()
	void HandleLanguageChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	void ShowTab(int32 TabIndex);

	void RefreshControlTab();

	void RefreshGraphicsTab();

	void RefreshGameplayTab();

	void SetupLanguageRow();

	void PopulateOptionCombos();

	void RefreshInputMethodButtons();

	void ToggleInputMethod(EToggleableInputAction Action);

	void PopulateKeyBindList();

	void UpdateTabHighlight();

	void TakeSnapshot();

	bool HasUnsavedChanges() const;

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabGraphics;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabSound;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabControl;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabKeybind;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_TabGameplay;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UWidgetSwitcher> Switcher_Content;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_InvertMouse;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_General;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_GeneralValue;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_Vertical;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_VerticalValue;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_ADS;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_ADSValue;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_Scope;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_ScopeValue;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UComboBoxString> ComboBox_GraphicsQuality;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UComboBoxString> ComboBox_Resolution;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UComboBoxString> ComboBox_WindowMode;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_VSync;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_FrameRate;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_FrameRateValue;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_Brightness;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_BrightnessValue;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UScrollBox> ScrollBox_KeybindList;

	UPROPERTY()
	TObjectPtr<UTextBlock> Text_Language;

	UPROPERTY()
	TObjectPtr<UComboBoxString> ComboBox_Language;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_LeanMethod;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_AimMethod;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_CrouchMethod;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_SprintMethod;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_Apply;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_Back;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> Button_Default;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget_KeyBindRow> KeyBindRowClass;

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UBaseCommonActivatableWidget> UnsavedDialogClass;

private:
	int32 CurrentTabIndex = 0;

	bool bRefreshingControls = false;

	bool bSettingsDirty = false;

	bool bUnsavedDialogPending = false;

	bool bHandlersBound = false;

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
		bool bValid = false;
	};

	FSettingsMenuSnapshot Snapshot;

	FString PendingLanguage;
};
