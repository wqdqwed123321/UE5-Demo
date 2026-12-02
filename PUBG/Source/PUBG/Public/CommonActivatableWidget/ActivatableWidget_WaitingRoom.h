// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_WaitingRoom.generated.h"

class UCommonTextBlock;
class UCommonButton_General;
class UActivatableWidget_Chat;
class UWrapBox;
class UCommonUserWidget_PlayerCard;
class UCommonUserWidget_PlayerContextMenu;

UCLASS()
class PUBG_API UActivatableWidget_WaitingRoom : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UActivatableWidget_WaitingRoom(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

protected:
	UFUNCTION()
	void HandleLeaveRoom();

	UFUNCTION()
	void HandleReadyClicked();

	UFUNCTION()
	void HandleStartClicked();

	UFUNCTION()
	void RefreshPlayerCards();

	UFUNCTION()
	void HandlePlayerCardClicked(const FString& PlayerName, int32 PlayerId, bool bIsSelf);

private:
	void CloseMenu();

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_RoomTitle;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_LeaveRoom;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UActivatableWidget_Chat> Widget_Chat;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWrapBox> WrapBox_Players;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_StartGame;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_Ready;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget_PlayerCard> PlayerCardClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget_PlayerContextMenu> PlayerContextMenuClass;

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UBaseCommonActivatableWidget> MainLobbyClass;

	FTimerHandle RefreshTimerHandle;

	UPROPERTY()
	TObjectPtr<UCommonUserWidget_PlayerContextMenu> ActiveContextMenu;

	bool bHandlersBound = false;
};
