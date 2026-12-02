// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "UserSettings/EnhancedInputUserSettings.h"
#include "CommonUserWidget_KeyBindRow.generated.h"

class UTextBlock;
class UImage;
class UTexture2D;
class UCommonButton_General;
struct FPUBGKeyBindingInfo;

UCLASS()
class PUBG_API UCommonUserWidget_KeyBindRow : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	UCommonUserWidget_KeyBindRow(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual FReply NativeOnPreviewMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnFocusLost(const FFocusEvent& InFocusEvent) override;

	void SetupRow(FName InMappingName, const FText& InDisplayName);

	void RefreshKeys();

protected:
	UFUNCTION()
	void HandlePrimaryKeyClicked();

	UFUNCTION()
	void HandleSecondaryKeyClicked();

	void BeginListening(EPlayerMappableKeySlot InSlot);

	void StopListening();

	void UpdateKeyLabels();

	void UpdateKeySlotVisual(EPlayerMappableKeySlot InSlot, UCommonButton_General* Btn, UImage* Icon);

	static UTexture2D* LoadKeyIcon(const FKey& Key);

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_Name;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_PrimaryKey;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButton_General> Button_SecondaryKey;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Image_PrimaryKeyIcon;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Image_SecondaryKeyIcon;

private:
	FName MappingName;

	bool bListening = false;

	EPlayerMappableKeySlot ListeningSlot = EPlayerMappableKeySlot::First;
};
