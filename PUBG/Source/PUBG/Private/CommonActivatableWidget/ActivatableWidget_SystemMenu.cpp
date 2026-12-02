// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_SystemMenu.h"

#include "CommonButtonBase.h"
#include "CommonButtonBase/CommonButton_General.h"
#include "Components/TextBlock.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PUBGGameplayTag.h"

UActivatableWidget_SystemMenu::UActivatableWidget_SystemMenu(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsFocusable = true;
	bIsBackHandler = true;
}

FReply UActivatableWidget_SystemMenu::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		HandleReturn();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

bool UActivatableWidget_SystemMenu::NativeOnHandleBackAction()
{
	HandleReturn();
	return true;
}

TOptional<FUIInputConfig> UActivatableWidget_SystemMenu::GetDesiredInputConfig() const
{
	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::NoCapture, false);
	Config.bIgnoreLookInput = true;
	return Config;
}

void UActivatableWidget_SystemMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		if (Button_Return)
		{
			Button_Return->OnClicked().AddUObject(this, &UActivatableWidget_SystemMenu::HandleReturn);
		}
		if (Button_Settings)
		{
			Button_Settings->OnClicked().AddUObject(this, &UActivatableWidget_SystemMenu::HandleSettings);
		}
		if (Button_KeyGuide)
		{
			Button_KeyGuide->OnClicked().AddUObject(this, &UActivatableWidget_SystemMenu::HandleKeyGuide);
		}
		if (Button_LeaveGame)
		{
			Button_LeaveGame->OnClicked().AddUObject(this, &UActivatableWidget_SystemMenu::HandleLeaveGame);
		}
		if (Button_QuitDesktop)
		{
			Button_QuitDesktop->OnClicked().AddUObject(this, &UActivatableWidget_SystemMenu::HandleQuitDesktop);
		}
	}

	auto SetLabel = [](UCommonButtonBase* Btn, const FText& Label)
	{
		if (UCommonButton_General* GeneralBtn = Cast<UCommonButton_General>(Btn))
		{
			GeneralBtn->SetButtonLabel(Label);
		}
	};
	SetLabel(Button_Return, NSLOCTEXT("PUBG.SystemMenu", "Return", "返回"));
	SetLabel(Button_Settings, NSLOCTEXT("PUBG.SystemMenu", "Settings", "设置"));
	SetLabel(Button_KeyGuide, NSLOCTEXT("PUBG.SystemMenu", "KeyGuide", "按键指南"));
	SetLabel(Button_LeaveGame, NSLOCTEXT("PUBG.SystemMenu", "LeaveGame", "离开游戏"));
	SetLabel(Button_QuitDesktop, NSLOCTEXT("PUBG.SystemMenu", "QuitDesktop", "退出至桌面"));

	if (UTextBlock* TitleText = Cast<UTextBlock>(GetWidgetFromName(TEXT("CommonTextBlock_32"))))
	{
		TitleText->SetText(NSLOCTEXT("PUBG.SystemMenu", "Title", "系统菜单"));
	}

	const bool bInMatch = UGameplayStatics::GetCurrentLevelName(this) != TEXT("L_Lobby");
	if (Button_LeaveGame)
	{
		Button_LeaveGame->SetIsEnabled(bInMatch);
	}
}

void UActivatableWidget_SystemMenu::HandleReturn()
{
	if (AGlobalPlayerController* PC = GetOwningPlayer<AGlobalPlayerController>())
	{
		if (PC->IsZombieMode() && GetWorld() && GetWorld()->GetNetMode() == NM_Standalone)
		{
			UGameplayStatics::SetGamePaused(this, false);
		}
	}
	DeactivateWidget();
}

void UActivatableWidget_SystemMenu::HandleSettings()
{
	OnSettingsClicked.Broadcast();

	if (!SettingsMenuClass.IsNull())
	{
		if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
		{
			UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Menu, SettingsMenuClass,
				[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget) {});
		}
	}
}

void UActivatableWidget_SystemMenu::HandleKeyGuide()
{
	OnKeyGuideClicked.Broadcast();
}

void UActivatableWidget_SystemMenu::HandleLeaveGame()
{
	OnLeaveGameClicked.Broadcast();

	if (UGameplayStatics::GetCurrentLevelName(this) == TEXT("L_Lobby")) return;

	if (AGlobalPlayerController* PC = GetOwningPlayer<AGlobalPlayerController>())
	{
		if (PC->IsZombieMode() && GetWorld() && GetWorld()->GetNetMode() == NM_Standalone)
		{
			UGameplayStatics::SetGamePaused(this, false);
		}
		DeactivateWidget();

		if (PC->IsInMatchWaiting())
		{
			PC->Server_RequestLeaveMatchWait();
			return;
		}

		PC->Server_RequestReturnToLobby();
	}
}

void UActivatableWidget_SystemMenu::HandleQuitDesktop()
{
	if (bQuitConfirmPending) return;

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || QuitConfirmDialogClass.IsNull())
	{
		UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
		return;
	}

	bQuitConfirmPending = true;

	UISub->PushSoftWidgetToStackAsync(PUBGGameplayTag::PUBG_UI_Stack_Modal, QuitConfirmDialogClass,
		[this](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
		{
			if (State == EAsyncPushWidgetState::OnCreatedBeforePush)
			{
				if (UActivatableWidget_ConfirmDialog* Dialog = Cast<UActivatableWidget_ConfirmDialog>(Widget))
				{
					Dialog->SetupDialog(
						NSLOCTEXT("PUBG.SystemMenu", "QuitTitle", "退出至桌面"),
						NSLOCTEXT("PUBG.SystemMenu", "QuitBody", "确定要退出游戏吗？"),
						EConfirmDialogType::ConfirmCancel,
						NSLOCTEXT("PUBG.SystemMenu", "Confirm", "确定"),
						FText::GetEmpty(),
						NSLOCTEXT("PUBG.SystemMenu", "Cancel", "取消"));
					Dialog->OnResult.RemoveAll(this);
					Dialog->OnResult.AddDynamic(this, &UActivatableWidget_SystemMenu::HandleQuitConfirmResult);
					Dialog->OnDeactivated().RemoveAll(this);
					Dialog->OnDeactivated().AddUObject(this, &UActivatableWidget_SystemMenu::HandleQuitConfirmClosed);
				}
			}
		});
}

void UActivatableWidget_SystemMenu::HandleQuitConfirmResult(EConfirmDialogResult Result)
{
	bQuitConfirmPending = false;

	if (Result == EConfirmDialogResult::Confirmed)
	{
		UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
	}
}

void UActivatableWidget_SystemMenu::HandleQuitConfirmClosed()
{
	bQuitConfirmPending = false;
}
