// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_WorldMarker.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/TextBlock.h"

void UCommonUserWidget_WorldMarker::InitMarker(const FVector& InWorldLocation, const FString& InOwnerName)
{
	WorldLocation = InWorldLocation;
	OwnerName = InOwnerName;
	SetVisibility(ESlateVisibility::HitTestInvisible);
	SetRenderOpacity(1.f);
}

void UCommonUserWidget_WorldMarker::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	APlayerController* PC = GetOwningPlayer();
	if (!PC) return;

	FVector CameraLocation;
	FRotator CameraRotation;
	PC->GetPlayerViewPoint(CameraLocation, CameraRotation);

	const bool bBehind = FVector::DotProduct(CameraRotation.Vector(), WorldLocation - CameraLocation) <= 0.f;

	FVector2D ScreenPosition;
	PC->ProjectWorldLocationToScreen(WorldLocation, ScreenPosition);

	const float ViewportScale = UWidgetLayoutLibrary::GetViewportScale(PC);

	int32 ViewportSizeX = 0;
	int32 ViewportSizeY = 0;
	PC->GetViewportSize(ViewportSizeX, ViewportSizeY);

	if (bBehind)
	{
		const FRotationMatrix CameraMatrix(CameraRotation);
		const FVector ToMarker = WorldLocation - CameraLocation;
		const float RightAmount = FVector::DotProduct(ToMarker, CameraMatrix.GetUnitAxis(EAxis::Y));
		const float UpAmount = FVector::DotProduct(ToMarker, CameraMatrix.GetUnitAxis(EAxis::Z));

		FVector2D EdgeDirection(RightAmount, -UpAmount);
		if (EdgeDirection.IsNearlyZero())
		{
			EdgeDirection = FVector2D(0.f, 1.f);
		}
		EdgeDirection.Normalize();

		ScreenPosition = FVector2D(ViewportSizeX, ViewportSizeY) * 0.5f + EdgeDirection * 100000.f;
	}

	const float Margin = 24.f * ViewportScale;
	ScreenPosition.X = FMath::Clamp(ScreenPosition.X, Margin, ViewportSizeX - Margin);
	ScreenPosition.Y = FMath::Clamp(ScreenPosition.Y, Margin, ViewportSizeY - Margin);

	SetRenderOpacity(1.f);
	SetRenderTranslation(ScreenPosition / ViewportScale - MyGeometry.GetLocalSize() * 0.5f);

	if (Text_Distance)
	{
		if (const APawn* Pawn = PC->GetPawn())
		{
			const float DistanceMeters = FVector::Dist(Pawn->GetActorLocation(), WorldLocation) / 100.f;
			Text_Distance->SetText(FText::FromString(FString::Printf(TEXT("%.0f m"), DistanceMeters)));
		}
	}
}
