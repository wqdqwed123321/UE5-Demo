// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_Chat.h"

#include "Components/Button.h"
#include "Components/EditableText.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "CommonUserWidget/CommonUserWidget_ChatLine.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "PlayerState/GlobalPlayerState.h"

void UActivatableWidget_Chat::NativeConstruct()
{
	Super::NativeConstruct();

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		UISub->RegisterEmbeddedWidget(this);
	}

	if (!bHandlersBound)
	{
		bHandlersBound = true;
		Button_Send->OnClicked.AddDynamic(this, &UActivatableWidget_Chat::HandleSendClicked);
		EditableText_Input->OnTextCommitted.AddDynamic(this, &UActivatableWidget_Chat::HandleInputCommitted);
	}
	Text_SendLabel->SetText(NSLOCTEXT("PUBG", "Chat_Send", "发送"));
}

void UActivatableWidget_Chat::AddChatLine(const FText& SenderName, const FText& Message)
{
	if (!ChatLineClass) return;

	UCommonUserWidget_ChatLine* Line = CreateWidget<UCommonUserWidget_ChatLine>(GetOwningPlayer(), ChatLineClass);
	if (!Line) return;

	Line->SetupChatLine(SenderName, Message);
	ScrollBox_Messages->AddChild(Line);
	ScrollBox_Messages->ScrollToEnd();
}

void UActivatableWidget_Chat::AddSystemLine(const FText& Message)
{
	if (!ChatLineClass) return;

	UCommonUserWidget_ChatLine* Line = CreateWidget<UCommonUserWidget_ChatLine>(GetOwningPlayer(), ChatLineClass);
	if (!Line) return;

	Line->SetupSystemLine(Message);
	ScrollBox_Messages->AddChild(Line);
	ScrollBox_Messages->ScrollToEnd();
}

void UActivatableWidget_Chat::ClearChatLines()
{
	if (ScrollBox_Messages)
	{
		ScrollBox_Messages->ClearChildren();
	}
}

void UActivatableWidget_Chat::HandleSendClicked()
{
	SendCurrentInput();
}

void UActivatableWidget_Chat::HandleInputCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		SendCurrentInput();
	}
}

void UActivatableWidget_Chat::SendCurrentInput()
{
	const FString Message = EditableText_Input->GetText().ToString().TrimStartAndEnd();
	if (Message.IsEmpty()) return;

	if (APlayerController* PC = GetOwningPlayer())
	{
		if (AGlobalPlayerState* PS = PC->GetPlayerState<AGlobalPlayerState>())
		{
			PS->Server_SendChatMessage(Message);
		}
	}
	EditableText_Input->SetText(FText::GetEmpty());
}
