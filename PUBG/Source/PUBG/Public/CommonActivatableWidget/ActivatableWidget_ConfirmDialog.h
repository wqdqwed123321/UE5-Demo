// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_ConfirmDialog.generated.h"

class UTextBlock;
class UCommonButtonBase;

UENUM(BlueprintType)
enum class EConfirmDialogType : uint8
{
	ConfirmOnly				UMETA(DisplayName = "Confirm Only"),
	ConfirmCancel			UMETA(DisplayName = "Confirm + Cancel"),
	ConfirmDeclineCancel	UMETA(DisplayName = "Confirm + Decline + Cancel"),
};

UENUM(BlueprintType)
enum class EConfirmDialogResult : uint8
{
	Confirmed	UMETA(DisplayName = "Confirmed"),
	Declined	UMETA(DisplayName = "Declined"),
	Cancelled	UMETA(DisplayName = "Cancelled"),
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnConfirmDialogResult, EConfirmDialogResult, Result);

UCLASS()
class PUBG_API UActivatableWidget_ConfirmDialog : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable)
	void SetupDialog(const FText& InTitle, const FText& InBody, EConfirmDialogType DialogType,
		const FText& InConfirmText, const FText& InDeclineText, const FText& InCancelText);

	UPROPERTY(BlueprintAssignable)
	FOnConfirmDialogResult OnResult;

protected:
	UFUNCTION()
	void HandleConfirm();

	UFUNCTION()
	void HandleDecline();

	UFUNCTION()
	void HandleCancel();

	void BindButtons();

	static void SetButtonLabel(UCommonButtonBase* Btn, const FText& Label);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_Confirm;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_Decline;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_Cancel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TextBlock_Title;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TextBlock_Body;
};
