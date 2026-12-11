// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CommonUserWidget_WorldMarker.generated.h"

class UImage;
class UTextBlock;

UCLASS()
class PUBG_API UCommonUserWidget_WorldMarker : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	void InitMarker(const FVector& InWorldLocation, const FString& InOwnerName);

	void UpdateMarkerLocation(const FVector& InWorldLocation) { WorldLocation = InWorldLocation; }

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Icon;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> Text_Distance;

private:
	FVector WorldLocation = FVector::ZeroVector;
	FString OwnerName;
};
