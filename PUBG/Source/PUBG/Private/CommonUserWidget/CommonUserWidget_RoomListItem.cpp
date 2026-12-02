// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_RoomListItem.h"

#include "CommonTextBlock.h"
#include "Object/RoomListEntryObject.h"

void UCommonUserWidget_RoomListItem::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	const URoomListEntryObject* Entry = Cast<URoomListEntryObject>(ListItemObject);
	if (!Entry) return;

	if (UCommonTextBlock* LeftTitle = Cast<UCommonTextBlock>(GetWidgetFromName(TEXT("CommonTextBlock_76"))))
	{
		LeftTitle->SetText(Entry->RoomTitle);
	}

	Text_RoomTitle->SetText(FText::AsNumber(Entry->CurrentPlayers));
	Text_PlayerCount->SetText(FText::FromString(FString::Printf(TEXT("/%d"), Entry->MaxPlayers)));
}
