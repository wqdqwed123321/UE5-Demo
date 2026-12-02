// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CommonUserWidget_NameEntry.generated.h"

class UEditableTextBox;
class UTextBlock;
class UCommonButton_General;

UCLASS()
class PUBG_API UCommonUserWidget_NameEntry : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	static FString LoadPlayerName(const UObject* WorldContextObject);
	static void ShowIfNeeded(APlayerController* PC);

protected:
	UFUNCTION()
	void HandleConfirm();

	UFUNCTION()
	void OnTextCommitted(const FText& InText, ETextCommit::Type CommitType);

	void CloseAndSave(const FString& InName);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_Name;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Hint;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_Confirm;

	bool bSaved = false;
};
