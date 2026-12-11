// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "Interface/MatchPhaseWidget.h"
#include "CommonUserWidget_WorldMap.generated.h"

class UCanvasPanel;
class UImage;
class UTexture2D;

UCLASS()
class PUBG_API UCommonUserWidget_WorldMap : public UBaseCommonActivatableWidget, public IMatchPhaseWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual FReply NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	virtual void NativeOnActivated() override;

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	virtual void SetMatchHUDVisible(bool bVisible) override;

protected:
	FVector2D WorldToMapUV(const FVector& WorldLocation) const;

	FVector MapUVToWorld(const FVector2D& UV) const;

	void HandleMarkerClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

	FVector2D ClampCenter(const FVector2D& Center, float Zoom) const;

	void ApplyViewTransform();

	void UpdateIcons();

	void UpdateZoneCircles(const FVector2D& WindowSize);

	UImage* AcquireIcon(int32 Index, UTexture2D* IconTexture);

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> Canvas_Map;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Image_Map;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCanvasPanel> Canvas_Icons;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTexture2D> MapTexture;
	UPROPERTY(EditAnywhere)
	FVector2D WorldMin = FVector2D(-50400.0, -50400.0);

	UPROPERTY(EditAnywhere)
	FVector2D WorldMax = FVector2D(50400.0, 50400.0);

	UPROPERTY(EditAnywhere)
	float MapResolution = 1024.f;
	UPROPERTY(EditAnywhere)
	bool bMinimapMode = false;
	UPROPERTY(EditAnywhere)
	float MinimapZoom = 4.f;
	UPROPERTY(EditAnywhere)
	float MaxZoom = 8.f;
	UPROPERTY(EditAnywhere)
	float MapTickInterval = 0.033f;
	float MapTickAccumulator = 0.f;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTexture2D> PlayerIcon;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTexture2D> TeammateIcon;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UTexture2D> MarkerIcon;
	UPROPERTY(EditAnywhere)
	FVector2D IconSize = FVector2D(40.f, 40.f);

private:
	void ApplyMatchPhaseVisibility();

	bool bMatchHUDVisibleState = true;
	ESlateVisibility SavedVisibilityBeforeHide = ESlateVisibility::Visible;
	bool bHiddenByPhase = false;
	TWeakObjectPtr<UPanelWidget> HiddenParentBorder;
	ESlateVisibility SavedBorderVisibility = ESlateVisibility::Visible;

	FVector2D ViewCenterUV = FVector2D(0.5, 0.5);

	FVector2D TargetCenterUV = FVector2D(0.5, 0.5);

	float ViewZoom = 1.f;
	float TargetZoom = 1.f;
	bool bNeedFitInit = false;
	bool bDragging = false;
	FVector2D DragMouseStart = FVector2D::ZeroVector;
	FVector2D DragCenterStart = FVector2D::ZeroVector;
	TArray<TObjectPtr<UImage>> IconPool;
	TObjectPtr<UImage> PlayerIconWidget;
	UPROPERTY(EditAnywhere)
	TObjectPtr<class UMaterialInterface> ZoneOverlayMaterial;
	TObjectPtr<UImage> CurrentZoneImage;
	TObjectPtr<UImage> TargetZoneImage;
	TObjectPtr<class UMaterialInstanceDynamic> CurrentZoneMID;
	TObjectPtr<class UMaterialInstanceDynamic> TargetZoneMID;
	TWeakObjectPtr<class AZoneManager> ZoneManagerCache;
};
