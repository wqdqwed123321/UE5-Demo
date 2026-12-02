// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "CommonUserWidget_RoomListItem.generated.h"

class UCommonTextBlock;

UCLASS()
class PUBG_API UCommonUserWidget_RoomListItem : public UCommonUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()

protected:
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_RoomTitle;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_PlayerCount;
};
