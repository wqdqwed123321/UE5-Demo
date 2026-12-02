// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "CommonActivatableWidget/ActivatableWidget_ConfirmDialog.h"
#include "AsyncAction_PushConfirmScreen.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnConfirmScreenPin);

UCLASS()
class PUBG_API UAsyncAction_PushConfirmScreen : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	virtual void Activate() override;

	UFUNCTION(BlueprintCallable, meta = (WorldContext = "WorldContextObject", HidePin = "WorldContextObject", BlueprintInternalUseOnly = "true"))
	static UAsyncAction_PushConfirmScreen* PushConfirmScreen(const UObject* WorldContextObject, APlayerController* OwningPlayerController,
		TSubclassOf<UActivatableWidget_ConfirmDialog> DialogClass, FText Title, FText Body, EConfirmDialogType DialogType,
		FText ConfirmText, FText DeclineText, FText CancelText);

	UPROPERTY(BlueprintAssignable)
	FOnConfirmScreenPin OnConfirmed;

	UPROPERTY(BlueprintAssignable)
	FOnConfirmScreenPin OnDeclined;

	UPROPERTY(BlueprintAssignable)
	FOnConfirmScreenPin OnCancelled;

private:
	UFUNCTION()
	void HandleResult(EConfirmDialogResult Result);

private:
	TWeakObjectPtr<APlayerController> CachedPC;
	TSubclassOf<UActivatableWidget_ConfirmDialog> CachedDialogClass;
	FText CachedTitle;
	FText CachedBody;
	EConfirmDialogType CachedDialogType = EConfirmDialogType::ConfirmCancel;
	FText CachedConfirmText;
	FText CachedDeclineText;
	FText CachedCancelText;
};
