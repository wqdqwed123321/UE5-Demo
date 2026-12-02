// Fill out your copyright notice in the Description page of Project Settings.

#include "BlueprintAsyncActionBase/AsyncAction_PushConfirmScreen.h"

#include "GameFramework/PlayerController.h"

UAsyncAction_PushConfirmScreen* UAsyncAction_PushConfirmScreen::PushConfirmScreen(const UObject* WorldContextObject, APlayerController* OwningPlayerController,
	TSubclassOf<UActivatableWidget_ConfirmDialog> DialogClass, FText Title, FText Body, EConfirmDialogType DialogType,
	FText ConfirmText, FText DeclineText, FText CancelText)
{
	UAsyncAction_PushConfirmScreen* Action = NewObject<UAsyncAction_PushConfirmScreen>();
	Action->CachedPC = OwningPlayerController;
	Action->CachedDialogClass = DialogClass;
	Action->CachedTitle = MoveTemp(Title);
	Action->CachedBody = MoveTemp(Body);
	Action->CachedDialogType = DialogType;
	Action->CachedConfirmText = MoveTemp(ConfirmText);
	Action->CachedDeclineText = MoveTemp(DeclineText);
	Action->CachedCancelText = MoveTemp(CancelText);
	Action->RegisterWithGameInstance(WorldContextObject);
	return Action;
}

void UAsyncAction_PushConfirmScreen::Activate()
{
	APlayerController* PC = CachedPC.Get();
	if (!PC || !PC->IsLocalController() || !CachedDialogClass)
	{
		SetReadyToDestroy();
		return;
	}

	UActivatableWidget_ConfirmDialog* Dialog = CreateWidget<UActivatableWidget_ConfirmDialog>(PC, CachedDialogClass);
	if (!Dialog)
	{
		SetReadyToDestroy();
		return;
	}

	Dialog->SetupDialog(CachedTitle, CachedBody, CachedDialogType, CachedConfirmText, CachedDeclineText, CachedCancelText);
	Dialog->OnResult.AddDynamic(this, &UAsyncAction_PushConfirmScreen::HandleResult);
	Dialog->AddToViewport(100);
	Dialog->ActivateWidget();

	PC->SetShowMouseCursor(true);
	FInputModeUIOnly Mode;
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	Mode.SetWidgetToFocus(Dialog->TakeWidget());
	PC->SetInputMode(Mode);
}

void UAsyncAction_PushConfirmScreen::HandleResult(EConfirmDialogResult Result)
{
	if (APlayerController* PC = CachedPC.Get())
	{
		PC->SetShowMouseCursor(false);
		PC->SetInputMode(FInputModeGameOnly());
	}

	switch (Result)
	{
	case EConfirmDialogResult::Confirmed:
		OnConfirmed.Broadcast();
		break;
	case EConfirmDialogResult::Declined:
		OnDeclined.Broadcast();
		break;
	default:
		OnCancelled.Broadcast();
		break;
	}
	SetReadyToDestroy();
}
