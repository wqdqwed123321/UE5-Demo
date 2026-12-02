// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "CommonActivatableWidget/ActivatableWidget_ConfirmDialog.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "ActivatableWidget_MainLobby.generated.h"

class UCommonButton_General;
class UWidgetSwitcher;
class UListView;
class UCommonTextBlock;
class UEditableTextBox;
class USlider;
class URoomListEntryObject;

UCLASS()
class PUBG_API UActivatableWidget_MainLobby : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UActivatableWidget_MainLobby(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

protected:
	UFUNCTION()
	void HandleQuickStart();

	UFUNCTION()
	void HandlePlay();

	UFUNCTION()
	void HandleShowRoomList();

	UFUNCTION()
	void HandleShowCreateRoom();

	UFUNCTION()
	void HandleRefreshRooms();

	UFUNCTION()
	void HandleConfirmCreate();

	UFUNCTION()
	void HandleMaxPlayersChanged(float Value);

	void OpenWaitingRoom();

	void ClearChatHistory();

private:

	UFUNCTION()
	void HandleCreateSessionComplete(bool bSuccess);

	UFUNCTION()
	void HandleFindSessionsComplete(const TArray<FSessionSearchResultInfo>& Sessions, bool bSuccess);

	UFUNCTION()
	void HandleJoinSessionComplete(bool bSuccess, const FString& ErrorMessage);

	void HandleRoomItemClicked(UObject* Item);

	UFUNCTION()
	void HandleJoinConfirmResult(EConfirmDialogResult Result);

	UFUNCTION()
	void HandleJoinDialogClosed();

	void ShowJoinRoomConfirm(const URoomListEntryObject* Entry);

	void CreateOwnRoom(int32 MaxPlayers, bool bShowWaitingRoom = true);

	void CreateLobbyPool();

	void JoinRoomByIndex(int32 SessionIndex, const FString& HostName, bool bShowWaitingRoom = true);

	bool bQuickStartPending = false;

	bool bJoinDialogPending = false;

	int32 PendingJoinSessionIndex = INDEX_NONE;

	FString PendingJoinHostName;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_QuickStart;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_Play;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_RoomList;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_CreateRoom;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidgetSwitcher> Switcher_Pages;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UListView> ListView_Rooms;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_RefreshRooms;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_CreateTitle;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_RoomNameLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> EditableText_RoomName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_MaxPlayersLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<USlider> Slider_MaxPlayers;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_MaxPlayersValue;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_ConfirmCreate;

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UBaseCommonActivatableWidget> WaitingRoomClass;

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UBaseCommonActivatableWidget> JoinConfirmDialogClass;

	bool bHandlersBound = false;

	FTimerHandle AutoRefreshTimerHandle;
};
