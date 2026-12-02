// Fill out your copyright notice in the Description page of Project Settings.

#include "Settings/PUBGGameUserSettings.h"

UPUBGGameUserSettings* UPUBGGameUserSettings::GetPUBGGameUserSettings()
{
	return Cast<UPUBGGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}

void UPUBGGameUserSettings::ApplyBrightness()
{
	if (GEngine)
	{
		GEngine->DisplayGamma = 1.2f + BrightnessSlider * 0.02f;
	}
}
