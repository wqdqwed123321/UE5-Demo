// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/ZoneBlueCameraModifier.h"

#include "Camera/CameraTypes.h"

UZoneBlueCameraModifier::UZoneBlueCameraModifier()
{
	AlphaInTime = 0.0f;
	AlphaOutTime = 0.0f;
}

bool UZoneBlueCameraModifier::ModifyCamera(float DeltaTime, FMinimalViewInfo& InOutPOV)
{
	CurrentBlend = FMath::FInterpTo(CurrentBlend, TargetBlend, DeltaTime, BlendSpeed);

	if (CurrentBlend <= 0.01f)
	{
		if (CurrentBlend < 0.001f)
		{
			CurrentBlend = 0.0f;
		}
		return false;
	}

	FPostProcessSettings& PP = InOutPOV.PostProcessSettings;

	FVector4 Gain(1.0, 1.0, 1.0, 1.0);
	if (PP.bOverride_ColorGain)
	{
		Gain = PP.ColorGain;
	}

	PP.bOverride_ColorGain = true;
	PP.ColorGain = FVector4(
		Gain.X * FMath::Lerp(1.0f, TintGain.R, CurrentBlend),
		Gain.Y * FMath::Lerp(1.0f, TintGain.G, CurrentBlend),
		Gain.Z * FMath::Lerp(1.0f, TintGain.B, CurrentBlend),
		Gain.W);

	const float BaseVignette = PP.bOverride_VignetteIntensity ? PP.VignetteIntensity : 0.4f;
	PP.bOverride_VignetteIntensity = true;
	PP.VignetteIntensity = FMath::Lerp(BaseVignette, OutsideVignette, CurrentBlend);

	return false;
}
