// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_SearchingMatch.generated.h"

class UCommonTextBlock;
class UCommonButton_General;

UCLASS()
class PUBG_API UActivatableWidget_SearchingMatch : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UActivatableWidget_SearchingMatch(const FObjectInitializer& ObjectInitializer);

	void SetCountdownDuration(float InDuration) { CountdownDuration = InDuration; }

	virtual void NativeConstruct() override;
	virtual void NativeOnActivated() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

protected:
	UFUNCTION()
	void HandleCancelMatch();

	UFUNCTION()
	void HandlePoolCancelled();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> Text_Status;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonButton_General> Button_CancelMatch;

	float SearchElapsed = 0.f;

	float CountdownDuration = 0.f;

	bool bHandlersBound = false;
};
