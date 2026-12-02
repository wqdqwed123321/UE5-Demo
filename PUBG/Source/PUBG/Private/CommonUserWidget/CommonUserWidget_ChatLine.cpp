// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_ChatLine.h"

#include "CommonTextBlock.h"

void UCommonUserWidget_ChatLine::SetupChatLine(const FText& SenderName, const FText& Message)
{
	Text_Sender->SetText(FText::FromString(SenderName.ToString() + TEXT("：")));
	Text_Message->SetText(Message);
}

void UCommonUserWidget_ChatLine::SetupSystemLine(const FText& Message)
{
	if (Text_Sender)
	{
		Text_Sender->SetText(FText::GetEmpty());
	}
	Text_Message->SetText(Message);
}
