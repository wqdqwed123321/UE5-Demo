// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/CameraModifier.h"
#include "ZoneBlueCameraModifier.generated.h"

UCLASS()
class PUBG_API UZoneBlueCameraModifier : public UCameraModifier
{
	GENERATED_BODY()

public:
	virtual bool ModifyCamera(float DeltaTime, struct FMinimalViewInfo& InOutPOV) override;

	void SetBlend(float InBlend) { TargetBlend = FMath::Clamp(InBlend, 0.0f, 1.0f); }

	UZoneBlueCameraModifier();

protected:
	UPROPERTY(EditAnywhere, Category = "ZoneBlue")
	float BlendSpeed = 4.0f;
	float CurrentBlend = 0.0f;
	UPROPERTY(EditAnywhere, Category = "ZoneBlue")
	FLinearColor TintGain = FLinearColor(0.48f, 0.70f, 1.70f, 1.0f);

	UPROPERTY(EditAnywhere, Category = "ZoneBlue")
	float OutsideVignette = 1.15f;
	float TargetBlend = 0.0f;
};
