// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_ConfirmDialog.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "Components/TextBlock.h"

void UActivatableWidget_ConfirmDialog::NativeConstruct()
{
	Super::NativeConstruct();
	BindButtons();
}

void UActivatableWidget_ConfirmDialog::BindButtons()
{
	if (Button_Confirm)
	{
		Button_Confirm->OnClicked().AddUObject(this, &UActivatableWidget_ConfirmDialog::HandleConfirm);
	}
	if (Button_Decline)
	{
		Button_Decline->OnClicked().AddUObject(this, &UActivatableWidget_ConfirmDialog::HandleDecline);
	}
	if (Button_Cancel)
	{
		Button_Cancel->OnClicked().AddUObject(this, &UActivatableWidget_ConfirmDialog::HandleCancel);
	}
}

void UActivatableWidget_ConfirmDialog::SetButtonLabel(UCommonButtonBase* Btn, const FText& Label)
{
	if (!Btn || Label.IsEmpty())
	{
		return;
	}
	if (UCommonButton_General* GeneralBtn = Cast<UCommonButton_General>(Btn))
	{
		GeneralBtn->SetButtonLabel(Label);
	}
}

void UActivatableWidget_ConfirmDialog::SetupDialog(const FText& InTitle, const FText& InBody, EConfirmDialogType DialogType,
	const FText& InConfirmText, const FText& InDeclineText, const FText& InCancelText)
{
	if (TextBlock_Title)
	{
		TextBlock_Title->SetText(InTitle);
	}
	if (TextBlock_Body)
	{
		TextBlock_Body->SetText(InBody);
		TextBlock_Body->SetVisibility(InBody.IsEmpty() ? ESlateVisibility::Collapsed : ESlateVisibility::Visible);
	}

	SetButtonLabel(Button_Confirm, InConfirmText);
	SetButtonLabel(Button_Decline, InDeclineText);
	SetButtonLabel(Button_Cancel, InCancelText);

	const bool bShowCancel = (DialogType != EConfirmDialogType::ConfirmOnly);
	const bool bShowDecline = (DialogType == EConfirmDialogType::ConfirmDeclineCancel);

	if (Button_Confirm)
	{
		Button_Confirm->SetVisibility(ESlateVisibility::Visible);
	}
	if (Button_Cancel)
	{
		Button_Cancel->SetVisibility(bShowCancel ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
	if (Button_Decline)
	{
		Button_Decline->SetVisibility(bShowDecline ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UActivatableWidget_ConfirmDialog::HandleConfirm()
{
	OnResult.Broadcast(EConfirmDialogResult::Confirmed);
	DeactivateWidget();
}

void UActivatableWidget_ConfirmDialog::HandleDecline()
{
	OnResult.Broadcast(EConfirmDialogResult::Declined);
	DeactivateWidget();
}

void UActivatableWidget_ConfirmDialog::HandleCancel()
{
	OnResult.Broadcast(EConfirmDialogResult::Cancelled);
	DeactivateWidget();
}
