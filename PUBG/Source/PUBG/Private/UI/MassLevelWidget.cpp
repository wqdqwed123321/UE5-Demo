// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/MassLevelWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Mass/MassCrowdSubsystem.h"

TSharedRef<SWidget> UMassLevelWidget::RebuildWidget()
{
	if (!WidgetTree)
	{
		WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
	}

	UCanvasPanel* Root = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = Root;

	UFont* Font = GEngine ? GEngine->GetMediumFont() : nullptr;
	if (!Font && GEngine)
	{
		Font = GEngine->GetLargeFont();
	}

	LevelText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LevelText"));
	LevelText->SetFont(FSlateFontInfo(Font, 54.f));
	LevelText->SetColorAndOpacity(FSlateColor(FLinearColor(1.f, 0.82f, 0.10f)));
	LevelText->SetShadowOffset(FVector2D(2.f, 2.f));
	LevelText->SetShadowColorAndOpacity(FLinearColor::Black);
	LevelText->SetJustification(ETextJustify::Center);

	UCanvasPanelSlot* LevelSlot = Root->AddChildToCanvas(LevelText);
	LevelSlot->SetAnchors(FAnchors(0.5f, 0.f));
	LevelSlot->SetAlignment(FVector2D(0.5f, 0.f));
	LevelSlot->SetPosition(FVector2D(0.f, 170.f));
	LevelSlot->SetAutoSize(true);

	SetVisibility(ESlateVisibility::HitTestInvisible);

	return Super::RebuildWidget();
}

void UMassLevelWidget::RefreshLevelDisplay()
{
	UWorld* World = GetWorld();
	UMassCrowdSubsystem* CrowdSubsystem = World ? World->GetSubsystem<UMassCrowdSubsystem>() : nullptr;
	if (!CrowdSubsystem || !LevelText) return;

	const int32 Target = CrowdSubsystem->GetLevelMaxCount();
	const double Elapsed = World->GetTimeSeconds() - CrowdSubsystem->GetLevelStartTime();
	const bool bVisible = Target > 0 && Elapsed < 3.0;
	SetVisibility(bVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	if (!bVisible) return;

	const FString LevelString = FString::Printf(TEXT("第 %d 关"), CrowdSubsystem->GetCurrentLevel());
	if (!LevelText->GetText().ToString().Equals(LevelString))
	{
		LevelText->SetText(FText::FromString(LevelString));
	}
}
