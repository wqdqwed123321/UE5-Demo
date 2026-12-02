// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_Chat.generated.h"

class UScrollBox;
class UEditableText;
class UButton;
class UTextBlock;
class UCommonUserWidget_ChatLine;

UCLASS()
class PUBG_API UActivatableWidget_Chat : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void AddChatLine(const FText& SenderName, const FText& Message);

	void AddSystemLine(const FText& Message);

	void ClearChatLines();

protected:
	UFUNCTION()
	void HandleSendClicked();

	UFUNCTION()
	void HandleInputCommitted(const FText& Text, ETextCommit::Type CommitMethod);

	void SendCurrentInput();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> ScrollBox_Messages;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableText> EditableText_Input;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> Button_Send;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_SendLabel;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget_ChatLine> ChatLineClass;

	bool bHandlersBound = false;
};
