// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_AmmoDrop.generated.h"

class UBackpackItemInstance;
class UCommonButtonBase;
class UButton;
class UImage;
class USlider;
class UTextBlock;
class UEditableTextBox;

UCLASS()
class PUBG_API UActivatableWidget_AmmoDrop : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION(BlueprintCallable)
	void SetupDropItem(UBackpackItemInstance* InItemInstance);

	void CloseDialog();

	static UActivatableWidget_AmmoDrop* GetActiveDialog();

protected:
	UFUNCTION()
	void HandleConfirm();

	UFUNCTION()
	void HandleClose();

	UFUNCTION()
	void HandleSliderChanged(float Value);

	UFUNCTION()
	void HandleNumberCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	void SetDropCount(int32 NewCount);
	int32 GetMaxDropCount() const;

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCommonButtonBase> WBP_CommonButton_AmmoDrop;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Button_Close;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<USlider> Slider_NumberRatio;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Image_Picture;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Text_Name;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TextBlock_TotalNumber;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UEditableTextBox> EditableTextBox_Number;

private:
	UPROPERTY()
	TObjectPtr<UBackpackItemInstance> CachedItem;

	int32 CurrentCount = 1;
	bool bSyncingUI = false;

	static TWeakObjectPtr<UActivatableWidget_AmmoDrop> ActiveDialog;
};
