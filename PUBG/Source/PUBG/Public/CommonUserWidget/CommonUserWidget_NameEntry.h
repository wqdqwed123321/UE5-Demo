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
	void FocusNameBox();

	static FString LoadPlayerName(const UObject* WorldContextObject);

	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	static void ShowIfNeeded(APlayerController* PC);

protected:
	void CloseAndSave(const FString& InName);

	UFUNCTION()
	void HandleConfirm();

	UFUNCTION()
	void OnTextCommitted(const FText& InText, ETextCommit::Type CommitType);

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_Confirm;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UEditableTextBox> EditableTextBox_Name;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Hint;
	bool bSaved = false;
};
