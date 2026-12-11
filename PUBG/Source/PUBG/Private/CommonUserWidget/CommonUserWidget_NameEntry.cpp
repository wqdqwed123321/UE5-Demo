// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_NameEntry.h"

#include "CommonButtonBase/CommonButton_General.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"
#include "Framework/Application/SlateApplication.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "SaveGame/PlayerNameSaveGame.h"

static const FString PlayerNameSlotName = TEXT("PlayerNameSlot");
static const int32 PlayerNameSlotIndex = 0;
static const int32 MaxPlayerNameLength = 16;

FString UCommonUserWidget_NameEntry::LoadPlayerName(const UObject* WorldContextObject)
{
	if (UGameplayStatics::DoesSaveGameExist(PlayerNameSlotName, PlayerNameSlotIndex))
	{
		if (UPlayerNameSaveGame* Save = Cast<UPlayerNameSaveGame>(UGameplayStatics::LoadGameFromSlot(PlayerNameSlotName, PlayerNameSlotIndex)))
		{
			return Save->PlayerName;
		}
	}
	return FString();
}

void UCommonUserWidget_NameEntry::ShowIfNeeded(APlayerController* PC)
{
	if (!PC || !PC->IsLocalController()) return;

	const FString SavedName = LoadPlayerName(PC);
	if (!SavedName.IsEmpty())
	{
		if (APlayerState* PS = PC->GetPlayerState<APlayerState>()) PS->SetPlayerName(SavedName);
		return;
	}

	static const FSoftClassPath WidgetPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_CommonUserWidget_NameEntry.WBP_CommonUserWidget_NameEntry_C"));
	TSubclassOf<UCommonUserWidget_NameEntry> WidgetClass = WidgetPath.TryLoadClass<UCommonUserWidget_NameEntry>();
	if (!WidgetClass) return;

	UCommonUserWidget_NameEntry* Widget = CreateWidget<UCommonUserWidget_NameEntry>(PC, WidgetClass);
	if (!Widget) return;
	Widget->AddToViewport(100);
	Widget->FocusNameBox();
}

void UCommonUserWidget_NameEntry::FocusNameBox()
{
	APlayerController* PC = GetOwningPlayer();
	if (!PC || !EditableTextBox_Name)
	{
		return;
	}

	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetWidgetToFocus(EditableTextBox_Name->TakeWidget());

	PC->SetShowMouseCursor(true);
	PC->SetInputMode(InputMode);
	EditableTextBox_Name->SetKeyboardFocus();
}

void UCommonUserWidget_NameEntry::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	APlayerController* PC = GetOwningPlayer();
	if (!PC || !EditableTextBox_Name)
	{
		return;
	}

	FSlateApplication& SlateApp = FSlateApplication::Get();

	if (SlateApp.GetPressedMouseButtons().Num() > 0)
	{
		return;
	}

	if (PC->ShouldShowMouseCursor() && SlateApp.GetKeyboardFocusedWidget().IsValid())
	{
		return;
	}

	if (EditableTextBox_Name->HasKeyboardFocus() && PC->ShouldShowMouseCursor())
	{
		return;
	}

	FocusNameBox();
}

void UCommonUserWidget_NameEntry::NativeConstruct()
{
	Super::NativeConstruct();

	EditableTextBox_Name->SetHintText(NSLOCTEXT("PUBG", "NE_Hint", "输入你的昵称"));
	EditableTextBox_Name->OnTextCommitted.AddDynamic(this, &UCommonUserWidget_NameEntry::OnTextCommitted);
	Button_Confirm->SetButtonLabel(NSLOCTEXT("PUBG", "NE_Confirm", "确 定"));
	Button_Confirm->OnClicked().AddUObject(this, &UCommonUserWidget_NameEntry::HandleConfirm);
	Text_Hint->SetText(NSLOCTEXT("PUBG", "NE_FirstRun", "首次进入游戏，请设置你的昵称"));
}

void UCommonUserWidget_NameEntry::HandleConfirm()
{
	const FString Name = EditableTextBox_Name->GetText().ToString().TrimStartAndEnd();
	if (Name.Len() == 0 || Name.Len() > MaxPlayerNameLength)
	{
		Text_Hint->SetColorAndOpacity(FSlateColor(FLinearColor(0.9f, 0.2f, 0.15f, 1.f)));
		Text_Hint->SetText(Name.Len() == 0
			? NSLOCTEXT("PUBG", "NE_Empty", "昵称不能为空")
			: FText::Format(NSLOCTEXT("PUBG", "NE_TooLong", "昵称最多 {0} 个字符"), FText::AsNumber(MaxPlayerNameLength)));
		return;
	}
	CloseAndSave(Name);
}

void UCommonUserWidget_NameEntry::OnTextCommitted(const FText& InText, ETextCommit::Type CommitType)
{
	if (CommitType == ETextCommit::OnEnter) HandleConfirm();
}

void UCommonUserWidget_NameEntry::CloseAndSave(const FString& InName)
{
	if (bSaved) return;
	bSaved = true;

	if (UPlayerNameSaveGame* Save = Cast<UPlayerNameSaveGame>(UGameplayStatics::CreateSaveGameObject(UPlayerNameSaveGame::StaticClass())))
	{
		Save->PlayerName = InName;
		UGameplayStatics::SaveGameToSlot(Save, PlayerNameSlotName, PlayerNameSlotIndex);
	}

	APlayerController* PC = GetOwningPlayer();
	if (APlayerState* PS = PC ? PC->GetPlayerState<APlayerState>() : nullptr)
	{
		PS->SetPlayerName(InName);
	}

	RemoveFromParent();
	if (PC)
	{
		PC->SetShowMouseCursor(false);
		PC->SetInputMode(FInputModeGameOnly());
	}
}
