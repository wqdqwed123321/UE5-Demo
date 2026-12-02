// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "CommonActivatableWidget/ActivatableWidget_ConfirmDialog.h"
#include "ActivatableWidget_SystemMenu.generated.h"

class UCommonButtonBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSystemMenuAction);

UCLASS()
class PUBG_API UActivatableWidget_SystemMenu : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UActivatableWidget_SystemMenu(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual bool NativeOnHandleBackAction() override;
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	UPROPERTY(BlueprintAssignable)
	FOnSystemMenuAction OnSettingsClicked;

	UPROPERTY(BlueprintAssignable)
	FOnSystemMenuAction OnKeyGuideClicked;

	UPROPERTY(BlueprintAssignable)
	FOnSystemMenuAction OnLeaveGameClicked;

	UPROPERTY(BlueprintAssignable)
	FOnSystemMenuAction OnQuitDesktopClicked;

protected:
	UFUNCTION()
	void HandleReturn();

	UFUNCTION()
	void HandleSettings();

	UFUNCTION()
	void HandleKeyGuide();

	UFUNCTION()
	void HandleLeaveGame();

	UFUNCTION()
	void HandleQuitDesktop();

	UFUNCTION()
	void HandleQuitConfirmResult(EConfirmDialogResult Result);

	void HandleQuitConfirmClosed();

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_Return;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_Settings;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_KeyGuide;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_LeaveGame;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButtonBase> Button_QuitDesktop;

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UActivatableWidget_ConfirmDialog> QuitConfirmDialogClass;

	UPROPERTY(EditAnywhere)
	TSoftClassPtr<UBaseCommonActivatableWidget> SettingsMenuClass;

private:
	bool bQuitConfirmPending = false;

	bool bHandlersBound = false;
};
