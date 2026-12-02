// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_KeyBindRow.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "Settings/SettingsSubsystem.h"

UCommonUserWidget_KeyBindRow::UCommonUserWidget_KeyBindRow(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = true;
}

void UCommonUserWidget_KeyBindRow::NativeConstruct()
{
	Super::NativeConstruct();

	if (Button_PrimaryKey)
	{
		Button_PrimaryKey->OnClicked().AddUObject(this, &UCommonUserWidget_KeyBindRow::HandlePrimaryKeyClicked);
	}
	if (Button_SecondaryKey)
	{
		Button_SecondaryKey->OnClicked().AddUObject(this, &UCommonUserWidget_KeyBindRow::HandleSecondaryKeyClicked);
	}
}

FReply UCommonUserWidget_KeyBindRow::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (bListening)
	{
		const FKey PressedKey = InKeyEvent.GetKey();
		if (PressedKey == EKeys::Escape)
		{
			StopListening();
			return FReply::Handled();
		}
		if (PressedKey == EKeys::BackSpace)
		{
			if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
			{
				Settings->ClearMappingKey(MappingName, ListeningSlot);
			}
			StopListening();
			UpdateKeyLabels();
			return FReply::Handled();
		}
		if (PressedKey.IsValid() && !PressedKey.IsModifierKey())
		{
			UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: captured %s for %s"), *PressedKey.ToString(), *MappingName.ToString());
			if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
			{
				Settings->RebindMappingKey(MappingName, PressedKey, ListeningSlot);
			}
			StopListening();
			UpdateKeyLabels();
			return FReply::Handled();
		}
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

FReply UCommonUserWidget_KeyBindRow::NativeOnPreviewMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bListening)
	{
		const FKey PressedKey = InMouseEvent.GetEffectingButton();
		if (PressedKey.IsValid())
		{
			if (USettingsSubsystem* Settings = GetGameInstance()->GetSubsystem<USettingsSubsystem>())
			{
				Settings->RebindMappingKey(MappingName, PressedKey, ListeningSlot);
			}
			StopListening();
			UpdateKeyLabels();
		}
		return FReply::Handled();
	}
	return Super::NativeOnPreviewMouseButtonDown(InGeometry, InMouseEvent);
}

void UCommonUserWidget_KeyBindRow::SetupRow(FName InMappingName, const FText& InDisplayName)
{
	MappingName = InMappingName;

	if (Text_Name)
	{
		Text_Name->SetText(InDisplayName);
	}
	UpdateKeyLabels();
}

void UCommonUserWidget_KeyBindRow::RefreshKeys()
{
	UpdateKeyLabels();
}

void UCommonUserWidget_KeyBindRow::HandlePrimaryKeyClicked()
{
	BeginListening(EPlayerMappableKeySlot::First);
}

void UCommonUserWidget_KeyBindRow::HandleSecondaryKeyClicked()
{
	BeginListening(EPlayerMappableKeySlot::Second);
}

void UCommonUserWidget_KeyBindRow::BeginListening(EPlayerMappableKeySlot InSlot)
{
	bListening = true;
	ListeningSlot = InSlot;
	UE_LOG(LogTemp, Warning, TEXT("PUBGKeybind: begin listening %s"), *MappingName.ToString());

	const FText ListeningText = NSLOCTEXT("PUBG.KeyBind", "Listening", "...");
	if (UCommonButton_General* Btn = (InSlot == EPlayerMappableKeySlot::First) ? Button_PrimaryKey : Button_SecondaryKey)
	{
		Btn->SetButtonLabel(ListeningText);
	}
	SetKeyboardFocus();
}

void UCommonUserWidget_KeyBindRow::StopListening()
{
	bListening = false;
}

void UCommonUserWidget_KeyBindRow::NativeOnFocusLost(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnFocusLost(InFocusEvent);
	if (bListening)
	{
		StopListening();
		UpdateKeyLabels();
	}
}

void UCommonUserWidget_KeyBindRow::UpdateKeyLabels()
{
	if (bListening) return;

	UpdateKeySlotVisual(EPlayerMappableKeySlot::First, Button_PrimaryKey, Image_PrimaryKeyIcon);
	UpdateKeySlotVisual(EPlayerMappableKeySlot::Second, Button_SecondaryKey, Image_SecondaryKeyIcon);
}

void UCommonUserWidget_KeyBindRow::UpdateKeySlotVisual(EPlayerMappableKeySlot InSlot, UCommonButton_General* Btn, UImage* Icon)
{
	USettingsSubsystem* Settings = GetGameInstance() ? GetGameInstance()->GetSubsystem<USettingsSubsystem>() : nullptr;
	if (!Settings) return;

	const FKey Key = Settings->GetMappingKey(MappingName, InSlot);

	if (Icon)
	{
		Icon->SetVisibility(ESlateVisibility::Hidden);
	}
	if (Btn)
	{
		const FText Fallback = InSlot == EPlayerMappableKeySlot::First ? NSLOCTEXT("PUBG.KeyBind", "Unbound", "-") : FText::GetEmpty();
		Btn->SetButtonLabel(Key.IsValid() ? Key.GetDisplayName() : Fallback);
	}
}

UTexture2D* UCommonUserWidget_KeyBindRow::LoadKeyIcon(const FKey& Key)
{
	if (!Key.IsValid()) return nullptr;

	const FName KeyName = Key.GetFName();
	FString BaseName;

	static const TMap<FName, FString> SpecialKeys = {
		{TEXT("LeftMouseButton"), TEXT("Mouse_Left")},
		{TEXT("RightMouseButton"), TEXT("Mouse_Right")},
		{TEXT("MiddleMouseButton"), TEXT("Mouse_Middle")},
		{TEXT("Escape"), TEXT("Esc")},
		{TEXT("SpaceBar"), TEXT("Space")},
		{TEXT("LeftShift"), TEXT("Shift")}, {TEXT("RightShift"), TEXT("Shift")},
		{TEXT("LeftControl"), TEXT("Ctrl")}, {TEXT("RightControl"), TEXT("Ctrl")},
		{TEXT("LeftAlt"), TEXT("Alt")}, {TEXT("RightAlt"), TEXT("Alt")},
		{TEXT("Tab"), TEXT("Tab")},
		{TEXT("CapsLock"), TEXT("Caps_Lock")},
		{TEXT("BackSpace"), TEXT("Backspace")},
		{TEXT("Enter"), TEXT("Enter")},
		{TEXT("Delete"), TEXT("Del")},
		{TEXT("Insert"), TEXT("Insert")},
		{TEXT("Home"), TEXT("Home")}, {TEXT("End"), TEXT("End")},
		{TEXT("PageUp"), TEXT("Page_Up")}, {TEXT("PageDown"), TEXT("Page_Down")},
		{TEXT("Up"), TEXT("Arrow_Up")}, {TEXT("Down"), TEXT("Arrow_Down")},
		{TEXT("Left"), TEXT("Arrow_Left")}, {TEXT("Right"), TEXT("Arrow_Right")},
		{TEXT("NumLock"), TEXT("Num_Lock")},
		{TEXT("Tilde"), TEXT("Tilda")},
		{TEXT("Minus"), TEXT("Minus")},
		{TEXT("Semicolon"), TEXT("Semicolon")},
		{TEXT("Slash"), TEXT("Slash")},
		{TEXT("Quote"), TEXT("Quote")},
		{TEXT("LeftBracket"), TEXT("Bracket_Left")}, {TEXT("RightBracket"), TEXT("Bracket_Right")},
		{TEXT("PrintScreen"), TEXT("Print_Screen")},
	};

	if (const FString* Found = SpecialKeys.Find(KeyName))
	{
		BaseName = *Found;
	}
	else
	{
		const FString NameStr = KeyName.ToString();
		static const TCHAR* DigitNames[] = {TEXT("Zero"), TEXT("One"), TEXT("Two"), TEXT("Three"), TEXT("Four"), TEXT("Five"), TEXT("Six"), TEXT("Seven"), TEXT("Eight"), TEXT("Nine")};
		bool bMatched = false;
		for (int32 i = 0; i < 10; ++i)
		{
			if (NameStr == DigitNames[i])
			{
				BaseName = FString::FromInt(i);
				bMatched = true;
				break;
			}
		}
		if (!bMatched)
		{
			const bool bSingleLetter = NameStr.Len() == 1 && FChar::IsAlpha(NameStr[0]);
			const bool bFunctionKey = NameStr.Len() >= 2 && NameStr.Len() <= 3 && NameStr.StartsWith(TEXT("F")) && FCString::IsNumeric(*NameStr.Right(NameStr.Len() - 1));
			if (bSingleLetter || bFunctionKey)
			{
				BaseName = NameStr.ToUpper();
			}
		}
	}

	if (BaseName.IsEmpty()) return nullptr;

	const FString AssetPath = FString::Printf(TEXT("/Game/Assets/ControllerIcons/MouseKeyboard/%s_Key_Dark.%s_Key_Dark"), *BaseName, *BaseName);
	return LoadObject<UTexture2D>(nullptr, *AssetPath);
}
