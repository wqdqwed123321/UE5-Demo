// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CommonUserWidget_WorldMarkerLayer.generated.h"

class AGlobalPlayerState;
class UCanvasPanel;
class UCommonUserWidget_WorldMarker;

UCLASS()
class PUBG_API UCommonUserWidget_WorldMarkerLayer : public UCommonUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void RefreshMarkers();

private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> Canvas_Markers;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UCommonUserWidget_WorldMarker> WorldMarkerClass;

private:
	UPROPERTY()
	TMap<TObjectPtr<AGlobalPlayerState>, TObjectPtr<UCommonUserWidget_WorldMarker>> ActiveMarkers;

	FTimerHandle RefreshTimerHandle;
};
