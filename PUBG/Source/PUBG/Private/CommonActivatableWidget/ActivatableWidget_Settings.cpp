// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_Settings.h"

TOptional<FUIInputConfig> UActivatableWidget_Settings::GetDesiredInputConfig() const
{
	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::NoCapture, false);
	Config.bIgnoreLookInput = true;
	return Config;
}
