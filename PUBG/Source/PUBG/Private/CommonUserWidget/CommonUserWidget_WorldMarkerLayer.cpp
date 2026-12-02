// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_WorldMarkerLayer.h"

#include "Components/CanvasPanel.h"
#include "CommonUserWidget/CommonUserWidget_WorldMarker.h"
#include "GameFramework/GameStateBase.h"
#include "PlayerState/GlobalPlayerState.h"

void UCommonUserWidget_WorldMarkerLayer::NativeConstruct()
{
	Super::NativeConstruct();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(RefreshTimerHandle, this, &UCommonUserWidget_WorldMarkerLayer::RefreshMarkers, 0.2f, true);
	}
}

void UCommonUserWidget_WorldMarkerLayer::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RefreshTimerHandle);
	}
	ActiveMarkers.Empty();

	Super::NativeDestruct();
}

void UCommonUserWidget_WorldMarkerLayer::RefreshMarkers()
{
	if (!Canvas_Markers || !WorldMarkerClass) return;

	const AGameStateBase* GameState = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	const AGlobalPlayerState* LocalPS = GetOwningPlayerState<AGlobalPlayerState>();
	if (!GameState || !LocalPS) return;

	TSet<TObjectPtr<AGlobalPlayerState>> ValidStates;

	for (APlayerState* PS : GameState->PlayerArray)
	{
		AGlobalPlayerState* GlobalPS = Cast<AGlobalPlayerState>(PS);
		if (!GlobalPS || !GlobalPS->GetMapMarker().bHasMarker) continue;
		if (GlobalPS != LocalPS && GlobalPS->GetTeamId() != LocalPS->GetTeamId()) continue;

		ValidStates.Add(GlobalPS);

		if (TObjectPtr<UCommonUserWidget_WorldMarker>* Found = ActiveMarkers.Find(GlobalPS))
		{
			(*Found)->UpdateMarkerLocation(GlobalPS->GetMapMarker().Location);
		}
		else
		{
			UCommonUserWidget_WorldMarker* MarkerWidget = CreateWidget<UCommonUserWidget_WorldMarker>(GetOwningPlayer(), WorldMarkerClass);
			if (!MarkerWidget) continue;

			MarkerWidget->InitMarker(GlobalPS->GetMapMarker().Location, GlobalPS->GetMapMarker().OwnerName);
			Canvas_Markers->AddChildToCanvas(MarkerWidget);
			ActiveMarkers.Add(GlobalPS, MarkerWidget);
		}
	}

	for (auto It = ActiveMarkers.CreateIterator(); It; ++It)
	{
		if (!ValidStates.Contains(It.Key()))
		{
			if (It.Value())
			{
				It.Value()->RemoveFromParent();
			}
			It.RemoveCurrent();
		}
	}
}
