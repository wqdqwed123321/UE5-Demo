// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_ChickenDinner.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "Components/Button.h"
#include "PlayerController/GlobalPlayerController.h"

UActivatableWidget_ChickenDinner::UActivatableWidget_ChickenDinner(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = true;
}

void UActivatableWidget_ChickenDinner::NativeConstruct()
{
	Super::NativeConstruct();

	if (bHandlersBound) return;
	bHandlersBound = true;

	if (UCommonButton_General* Btn = Cast<UCommonButton_General>(GetWidgetFromName(TEXT("Button_ReturnLobby"))))
	{
		Btn->SetButtonLabel(NSLOCTEXT("PUBG.ChickenDinner", "ReturnLobby", "返回大厅"));
		Btn->OnClicked().AddUObject(this, &UActivatableWidget_ChickenDinner::ReturnToLobby);
	}
	else if (UButton* PlainBtn = Cast<UButton>(GetWidgetFromName(TEXT("Button_ReturnLobby"))))
	{
		PlainBtn->OnClicked.AddDynamic(this, &UActivatableWidget_ChickenDinner::ReturnToLobby);
	}
}

FReply UActivatableWidget_ChickenDinner::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		ReturnToLobby();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UActivatableWidget_ChickenDinner::ReturnToLobby()
{
	if (AGlobalPlayerController* PC = GetOwningPlayer<AGlobalPlayerController>())
	{
		PC->Server_RequestReturnToLobby();
	}
}
