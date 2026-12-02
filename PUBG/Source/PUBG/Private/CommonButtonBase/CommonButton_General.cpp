// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonButtonBase/CommonButton_General.h"

#include "Components/TextBlock.h"

void UCommonButton_General::SetButtonLabel(const FText& InText)
{
	if (TextBlock_Label)
	{
		TextBlock_Label->SetText(InText);
	}
}

void UCommonButton_General::SetButtonLabelColor(const FLinearColor& InColor)
{
	if (TextBlock_Label)
	{
		TextBlock_Label->SetColorAndOpacity(FSlateColor(InColor));
	}
}
