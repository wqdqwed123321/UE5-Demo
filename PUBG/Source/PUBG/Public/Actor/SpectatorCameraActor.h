// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SpectatorCameraActor.generated.h"

class UCameraComponent;

UCLASS()
class PUBG_API ASpectatorCameraActor : public AActor
{
	GENERATED_BODY()

public:
	ASpectatorCameraActor();

private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> CameraComp;
};
