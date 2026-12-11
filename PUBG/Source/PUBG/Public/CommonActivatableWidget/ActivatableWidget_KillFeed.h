// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PUBGType.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "ActivatableWidget_KillFeed.generated.h"

class UCommonListView;

UCLASS()
class PUBG_API UActivatableWidget_KillFeed : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	void AddKill(const FString& KillerName, const FString& VictimName, EKillFeedType FeedType, bool bZoneDeath = false);

protected:
	virtual void NativeConstruct() override;

private:
	UPROPERTY(EditAnywhere)
	float EntryLifetime = 5.f;
	UPROPERTY()
	TArray<TObjectPtr<UObject>> FeedItems;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonListView> KillListView;
	UPROPERTY(EditAnywhere)
	int32 MaxEntries = 5;
};
