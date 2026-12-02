// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LocalizationLibrary.generated.h"

UCLASS()
class PUBG_API ULocalizationLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	static void SetLanguage(const FString& LanguageCode);

	UFUNCTION(BlueprintPure)
	static FString GetCurrentLanguage();

	static void ApplySavedLanguage();
};
