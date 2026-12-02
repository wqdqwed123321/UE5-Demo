// Fill out your copyright notice in the Description page of Project Settings.

#include "Localization/LocalizationLibrary.h"

#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "Misc/ConfigCacheIni.h"

static const FString LanguageConfigSection = TEXT("PUBGLocalization");
static const FString LanguageConfigKey = TEXT("Language");

FString ULocalizationLibrary::GetCurrentLanguage()
{
	return FInternationalization::Get().GetCurrentCulture()->GetName().StartsWith(TEXT("en")) ? TEXT("en") : TEXT("zh");
}

void ULocalizationLibrary::SetLanguage(const FString& LanguageCode)
{

	const FString NewCulture = LanguageCode.StartsWith(TEXT("en")) ? TEXT("en") : TEXT("zh-Hans");
	FInternationalization::Get().SetCurrentCulture(NewCulture);
	GConfig->SetString(*LanguageConfigSection, *LanguageConfigKey, *NewCulture, GGameUserSettingsIni);
	GConfig->Flush(false, GGameUserSettingsIni);
}

void ULocalizationLibrary::ApplySavedLanguage()
{
	FString SavedCulture;
	if (GConfig->GetString(*LanguageConfigSection, *LanguageConfigKey, SavedCulture, GGameUserSettingsIni) && !SavedCulture.IsEmpty())
	{

		if (SavedCulture.StartsWith(TEXT("zh"))) SavedCulture = TEXT("zh-Hans");
		else if (SavedCulture.StartsWith(TEXT("en"))) SavedCulture = TEXT("en");

		const FString CurrentCulture = FInternationalization::Get().GetCurrentCulture()->GetName();
		if (CurrentCulture != SavedCulture)
		{
			FInternationalization::Get().SetCurrentCulture(SavedCulture);
		}
	}
}
