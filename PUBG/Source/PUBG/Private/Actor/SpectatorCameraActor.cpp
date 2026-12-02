// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/SpectatorCameraActor.h"

#include "Camera/CameraComponent.h"

ASpectatorCameraActor::ASpectatorCameraActor()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
	SetRootComponent(CameraComp);
}
