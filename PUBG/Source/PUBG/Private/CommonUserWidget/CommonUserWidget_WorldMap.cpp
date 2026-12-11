// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonUserWidget/CommonUserWidget_WorldMap.h"

#include "Actor/ZoneManager.h"
#include "Character/PlayerCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "Engine/Texture2D.h"
#include "EngineUtils.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "GameFramework/GameStateBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PlayerState/GlobalPlayerState.h"

void UCommonUserWidget_WorldMap::SetMatchHUDVisible(bool bVisible)
{
	bMatchHUDVisibleState = bVisible;
	ApplyMatchPhaseVisibility();
}

void UCommonUserWidget_WorldMap::ApplyMatchPhaseVisibility()
{
	bool bHide = !bMatchHUDVisibleState;
	if (bMinimapMode)
	{
		const AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(GetOwningPlayer());
		bHide = bHide || (GPC && (GPC->IsSpectating() || GPC->IsZombieMode()));

		if (const UWorld* World = GetWorld())
		{
			const FString MapName = World->GetMapName();
			bHide = bHide || MapName.Contains(TEXT("L_Lobby")) || MapName.Contains(TEXT("Untitled"));
		}
	}

	if (bHide)
	{
		if (!bHiddenByPhase)
		{
			bHiddenByPhase = true;
			SavedVisibilityBeforeHide = GetVisibility();
			SetVisibility(ESlateVisibility::Collapsed);

			if (bMinimapMode)
			{
				if (UPanelWidget* Parent = GetParent())
				{
					if (Cast<UBorder>(Parent))
					{
						HiddenParentBorder = Parent;
						SavedBorderVisibility = Parent->GetVisibility();
						Parent->SetVisibility(ESlateVisibility::Collapsed);
					}
				}
			}
		}
	}
	else if (bHiddenByPhase)
	{
		bHiddenByPhase = false;
		SetVisibility(SavedVisibilityBeforeHide);
		if (UPanelWidget* Border = HiddenParentBorder.Get())
		{
			Border->SetVisibility(SavedBorderVisibility);
			HiddenParentBorder.Reset();
		}
	}
}

void UCommonUserWidget_WorldMap::NativeConstruct()
{
	Super::NativeConstruct();

	if (bMinimapMode)
	{

		if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
		{
			UISub->RegisterEmbeddedWidget(this);
		}

		ApplyMatchPhaseVisibility();
	}

	if (Canvas_Map) Canvas_Map->SetClipping(EWidgetClipping::ClipToBounds);
	if (Canvas_Icons) Canvas_Icons->SetClipping(EWidgetClipping::ClipToBounds);

	if (Image_Map)
	{
		if (UCanvasPanelSlot* MapSlot = Cast<UCanvasPanelSlot>(Image_Map->Slot))
		{
			MapSlot->SetAnchors(FAnchors(0.f, 0.f));
			MapSlot->SetAlignment(FVector2D(0.f, 0.f));
			MapSlot->SetPosition(FVector2D(0.f, 0.f));
			MapSlot->SetAutoSize(true);
		}
		if (MapTexture)
		{
			Image_Map->SetBrushFromTexture(MapTexture);
			Image_Map->SetDesiredSizeOverride(FVector2D(MapResolution));
		}
		Image_Map->SetRenderTransformPivot(FVector2D(0.f, 0.f));
	}

	if (Canvas_Icons)
	{
		if (UCanvasPanelSlot* IconsSlot = Cast<UCanvasPanelSlot>(Canvas_Icons->Slot))
		{
			IconsSlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
			IconsSlot->SetOffsets(FMargin(0.f));
			IconsSlot->SetAlignment(FVector2D(0.f, 0.f));
		}
	}
}

void UCommonUserWidget_WorldMap::NativeOnActivated()
{
	Super::NativeOnActivated();

	ApplyMatchPhaseVisibility();

	if (!bMinimapMode)
	{
		bNeedFitInit = true;
	}
}

TOptional<FUIInputConfig> UCommonUserWidget_WorldMap::GetDesiredInputConfig() const
{
	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::NoCapture, false);
	Config.bIgnoreLookInput = true;
	Config.bIgnoreMoveInput  = false;

	return Config;
}

void UCommonUserWidget_WorldMap::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	MapTickAccumulator += InDeltaTime;
	if (MapTickAccumulator < MapTickInterval) return;
	MapTickAccumulator = 0.f;

	if (bMinimapMode)
	{
		ApplyMatchPhaseVisibility();
		if (bHiddenByPhase) return;
	}

	APawn* OwningPawn = GetOwningPlayerPawn();

	APawn* FocusPawn = OwningPawn;
	if (AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(GetOwningPlayer()))
	{
		if (APlayerCharacter* SpectateTarget = GPC->GetSpectateTarget())
		{
			FocusPawn = SpectateTarget;
		}
	}

	if (bMinimapMode)
	{
		if (FocusPawn)
		{
			ViewCenterUV = WorldToMapUV(FocusPawn->GetActorLocation());
			TargetCenterUV = ViewCenterUV;
		}
		ViewZoom = MinimapZoom;
		TargetZoom = MinimapZoom;
	}
	else
	{
		if (bNeedFitInit)
		{
			const FVector2D WindowSize = Canvas_Map ? Canvas_Map->GetCachedGeometry().GetLocalSize() : FVector2D::ZeroVector;
			if (!WindowSize.IsNearlyZero())
			{
				const float FitZoom = FMath::Min(WindowSize.X, WindowSize.Y) / MapResolution;
				ViewZoom = TargetZoom = FitZoom;
				ViewCenterUV = TargetCenterUV = FVector2D(0.5, 0.5);
				bNeedFitInit = false;
			}
		}
		else
		{
			ViewZoom = TargetZoom;
			ViewCenterUV = TargetCenterUV = ClampCenter(TargetCenterUV, TargetZoom);
		}
	}

	ApplyViewTransform();
	UpdateIcons();
}

FVector2D UCommonUserWidget_WorldMap::WorldToMapUV(const FVector& WorldLocation) const
{
	const double RangeX = FMath::Max(1.0, WorldMax.X - WorldMin.X);
	const double RangeY = FMath::Max(1.0, WorldMax.Y - WorldMin.Y);
	return FVector2D(
		1.0 - (WorldLocation.X - WorldMin.X) / RangeX,
		1.0 - (WorldLocation.Y - WorldMin.Y) / RangeY);
}

FVector UCommonUserWidget_WorldMap::MapUVToWorld(const FVector2D& UV) const
{
	const double RangeX = FMath::Max(1.0, WorldMax.X - WorldMin.X);
	const double RangeY = FMath::Max(1.0, WorldMax.Y - WorldMin.Y);
	return FVector(
		WorldMin.X + (1.0 - UV.X) * RangeX,
		WorldMin.Y + (1.0 - UV.Y) * RangeY,
		0.0);
}

void UCommonUserWidget_WorldMap::HandleMarkerClick(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!Canvas_Map) return;

	const FVector2D WindowSize = Canvas_Map->GetCachedGeometry().GetLocalSize();
	if (WindowSize.IsNearlyZero()) return;

	const FVector2D CursorPos = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());
	const FVector2D UV = ViewCenterUV + (CursorPos - WindowSize * 0.5) / (MapResolution * ViewZoom);
	FVector WorldPos = MapUVToWorld(UV);

	if (UWorld* World = GetWorld())
	{
		FHitResult Hit;
		const FVector TraceStart(WorldPos.X, WorldPos.Y, 50000.0);
		const FVector TraceEnd(WorldPos.X, WorldPos.Y, -50000.0);
		if (World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility))
		{
			WorldPos.Z = Hit.ImpactPoint.Z;
		}
	}

	AGlobalPlayerState* PS = GetOwningPlayerState<AGlobalPlayerState>();
	if (!PS) return;

	const FMapMarkerInfo& Existing = PS->GetMapMarker();
	if (Existing.bHasMarker && FVector::Dist2D(Existing.Location, WorldPos) <= 1500.0)
	{
		PS->Server_ClearMapMarker();
	}
	else
	{
		PS->Server_SetMapMarker(WorldPos);
	}
}

FVector2D UCommonUserWidget_WorldMap::ClampCenter(const FVector2D& Center, float Zoom) const
{
	const FVector2D WindowSize = Canvas_Map ? Canvas_Map->GetCachedGeometry().GetLocalSize() : FVector2D::ZeroVector;
	if (WindowSize.IsNearlyZero()) return Center;

	const double HalfU = WindowSize.X * 0.5 / (MapResolution * Zoom);
	const double HalfV = WindowSize.Y * 0.5 / (MapResolution * Zoom);

	FVector2D Result = Center;
	Result.X = (HalfU >= 0.5) ? 0.5 : FMath::Clamp(Result.X, HalfU, 1.0 - HalfU);
	Result.Y = (HalfV >= 0.5) ? 0.5 : FMath::Clamp(Result.Y, HalfV, 1.0 - HalfV);
	return Result;
}

void UCommonUserWidget_WorldMap::ApplyViewTransform()
{
	if (!Canvas_Map || !Image_Map) return;

	const FVector2D WindowSize = Canvas_Map->GetCachedGeometry().GetLocalSize();
	if (WindowSize.IsNearlyZero()) return;

	FWidgetTransform ViewTransform;
	ViewTransform.Translation = WindowSize * 0.5 - ViewCenterUV * MapResolution * ViewZoom;
	ViewTransform.Scale = FVector2D(ViewZoom);

	Image_Map->SetRenderTransform(ViewTransform);
}

UImage* UCommonUserWidget_WorldMap::AcquireIcon(int32 Index, UTexture2D* IconTexture)
{
	while (IconPool.Num() <= Index)
	{
		UImage* NewIcon = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass());
		Canvas_Icons->AddChild(NewIcon);
		if (UCanvasPanelSlot* IconSlot = Cast<UCanvasPanelSlot>(NewIcon->Slot))
		{
			IconSlot->SetAlignment(FVector2D(0.5f, 0.5f));
			IconSlot->SetAutoSize(true);
			IconSlot->SetZOrder(10);
		}
		NewIcon->SetRenderTransformPivot(FVector2D(0.5f, 0.5f));
		IconPool.Add(NewIcon);
	}

	UImage* Icon = IconPool[Index];
	Icon->SetRenderTransformAngle(0.f);
	if (IconTexture) Icon->SetBrushFromTexture(IconTexture);
	Icon->SetDesiredSizeOverride(IconSize);
	Icon->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	return Icon;
}

void UCommonUserWidget_WorldMap::UpdateZoneCircles(const FVector2D& WindowSize)
{
	if (!Canvas_Icons) return;

	if (!ZoneManagerCache.IsValid())
	{
		if (UWorld* World = GetWorld())
		{
			for (TActorIterator<AZoneManager> It(World); It; ++It)
			{
				ZoneManagerCache = *It;
				break;
			}
		}
	}

	AZoneManager* Zone = ZoneManagerCache.Get();

	static float DebugTime = 0.f;
	DebugTime += 1.f / 60.f;
	if (DebugTime >= 2.f)
	{
		DebugTime = 0.f;
	}

	if (!Zone || !ZoneOverlayMaterial)
	{
		if (CurrentZoneImage) CurrentZoneImage->SetVisibility(ESlateVisibility::Collapsed);
		if (TargetZoneImage) TargetZoneImage->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	const double RangeX = FMath::Max(1.0, WorldMax.X - WorldMin.X);
	const FVector2D MapSizePx = FVector2D(MapResolution * ViewZoom);
	const FVector2D MapPos = WindowSize * 0.5 - ViewCenterUV * MapSizePx;

	const float LineWidthUV = 2.5f / FMath::Max(1.f, MapSizePx.X);

	const auto EnsureZoneImage = [this](TObjectPtr<UImage>& Img, TObjectPtr<UMaterialInstanceDynamic>& MID, int32 ZOrder) -> UImage*
	{
		if (!Img)
		{
			Img = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass());
			Canvas_Icons->AddChild(Img);
			if (UCanvasPanelSlot* S = Cast<UCanvasPanelSlot>(Img->Slot))
			{
				S->SetAlignment(FVector2D(0.f, 0.f));
				S->SetAutoSize(false);
				S->SetZOrder(ZOrder);
			}
			MID = UMaterialInstanceDynamic::Create(ZoneOverlayMaterial, this);
			Img->SetBrushFromMaterial(MID);
		}
		return Img;
	};

	const auto PlaceCircle = [&](UImage* Img, UMaterialInstanceDynamic* MID,
		const FVector& Center, double Radius,
		const FLinearColor& LineColor, float ZoneAlpha)
	{
		if (UCanvasPanelSlot* S = Cast<UCanvasPanelSlot>(Img->Slot))
		{
			S->SetPosition(MapPos);
			S->SetSize(MapSizePx);
		}
		Img->SetVisibility(ESlateVisibility::SelfHitTestInvisible);

		if (MID)
		{
			const FVector2D CenterUV = WorldToMapUV(Center);
			MID->SetVectorParameterValue(TEXT("ZoneCenter"), FLinearColor(CenterUV.X, CenterUV.Y, 0.f, 0.f));
			MID->SetScalarParameterValue(TEXT("ZoneRadius"), static_cast<float>(Radius / RangeX));
			MID->SetScalarParameterValue(TEXT("LineWidth"), LineWidthUV);
			MID->SetScalarParameterValue(TEXT("ZoneAlpha"), ZoneAlpha);
			MID->SetVectorParameterValue(TEXT("LineColor"), LineColor);
		}
	};

	PlaceCircle(EnsureZoneImage(CurrentZoneImage, CurrentZoneMID, 5), CurrentZoneMID,
		Zone->GetCurrentCenter(), Zone->GetCurrentRadius(),
		FLinearColor(0.15f, 0.45f, 1.f, 1.f), 0.35f);
	PlaceCircle(EnsureZoneImage(TargetZoneImage, TargetZoneMID, 6), TargetZoneMID,
		Zone->GetTargetCenter(), Zone->GetTargetRadius(),
		FLinearColor(1.f, 1.f, 1.f, 1.f), 0.f);
}

void UCommonUserWidget_WorldMap::UpdateIcons()
{
	if (!Canvas_Map || !Canvas_Icons) return;

	const FVector2D WindowSize = Canvas_Map->GetCachedGeometry().GetLocalSize();
	if (WindowSize.IsNearlyZero()) return;

	UpdateZoneCircles(WindowSize);

	APawn* OwningPawn = GetOwningPlayerPawn();
	AGameStateBase* GameState = GetWorld() ? GetWorld()->GetGameState() : nullptr;

	APawn* FocusPawn = OwningPawn;
	if (AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(GetOwningPlayer()))
	{
		if (APlayerCharacter* SpectateTarget = GPC->GetSpectateTarget())
		{
			FocusPawn = SpectateTarget;
		}
	}

	const auto PlaceIconInWindow = [this, &WindowSize](UImage* Icon, const FVector2D& UV)
	{
		const FVector2D WindowPos = WindowSize * 0.5 + (UV - ViewCenterUV) * MapResolution * ViewZoom;
		if (UCanvasPanelSlot* IconSlot = Cast<UCanvasPanelSlot>(Icon->Slot))
		{
			IconSlot->SetPosition(WindowPos);
		}
		const float Margin = FMath::Max(IconSize.X, IconSize.Y);
		const bool bInside = WindowPos.X >= -Margin && WindowPos.Y >= -Margin
			&& WindowPos.X <= WindowSize.X + Margin && WindowPos.Y <= WindowSize.Y + Margin;
		Icon->SetVisibility(bInside ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	};

	if (FocusPawn && PlayerIcon)
	{
		if (!PlayerIconWidget)
		{
			PlayerIconWidget = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass());
			Canvas_Icons->AddChild(PlayerIconWidget);
			if (UCanvasPanelSlot* PlayerSlot = Cast<UCanvasPanelSlot>(PlayerIconWidget->Slot))
			{
				PlayerSlot->SetAlignment(FVector2D(0.5f, 0.5f));
				PlayerSlot->SetAutoSize(true);
				PlayerSlot->SetZOrder(10);
			}
			PlayerIconWidget->SetBrushFromTexture(PlayerIcon);
			PlayerIconWidget->SetRenderTransformPivot(FVector2D(0.5f, 0.5f));
		}

		PlaceIconInWindow(PlayerIconWidget, WorldToMapUV(FocusPawn->GetActorLocation()));
		PlayerIconWidget->SetDesiredSizeOverride(IconSize);
		const APlayerController* OwningPC = GetOwningPlayer();

		const bool bSpectateFocus = (FocusPawn != OwningPawn);
		const float ViewYaw = bSpectateFocus
			? FocusPawn->GetActorRotation().Yaw
			: (OwningPC ? OwningPC->GetControlRotation().Yaw : FocusPawn->GetActorRotation().Yaw);
		const float ArrowAngle = ViewYaw - 90.f;
		PlayerIconWidget->SetRenderTransformAngle(ArrowAngle);
	}
	else if (PlayerIconWidget)
	{
		PlayerIconWidget->SetVisibility(ESlateVisibility::Collapsed);
	}

	int32 IconIndex = 0;

	if (GameState)
	{
		const APlayerState* LocalPS = GetOwningPlayerState();
		for (APlayerState* PS : GameState->PlayerArray)
		{
			AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS);
			if (!GPS) continue;

			const AGlobalPlayerState* LocalGPS = Cast<AGlobalPlayerState>(LocalPS);
			const bool bSameTeam = LocalGPS && LocalGPS->GetTeamId() != FGenericTeamId::NoTeam
				&& LocalGPS->GetTeamId() == GPS->GetTeamId();
			const bool bCanSee = (PS == LocalPS) || bSameTeam;

			const FMapMarkerInfo& Marker = GPS->GetMapMarker();
			if (bCanSee && Marker.bHasMarker && MarkerIcon)
			{
				UImage* Icon = AcquireIcon(IconIndex++, MarkerIcon);
				PlaceIconInWindow(Icon, WorldToMapUV(Marker.Location));
			}

		}

		const AGlobalPlayerState* LocalGPS = Cast<AGlobalPlayerState>(LocalPS);
		if (!LocalGPS)
		{
			if (APawn* OwnPawn = GetOwningPlayerPawn())
			{
				LocalGPS = OwnPawn->GetPlayerState<AGlobalPlayerState>();
			}
		}
		FGuid LocalParty = LocalGPS ? LocalGPS->GetPartyID() : FGuid();
		if (UMatchSessionSubsystem* SessionSub = GetGameInstance()->GetSubsystem<UMatchSessionSubsystem>())
		{
			const FGuid& PersistentParty = SessionSub->GetOrCreatePersonalPartyID();
			if (!LocalParty.IsValid() && PersistentParty.IsValid())
			{
				LocalParty = PersistentParty;
			}
		}
		UTexture2D* MateIcon = TeammateIcon ? TeammateIcon : PlayerIcon;
		if (MateIcon)
		{
			for (TActorIterator<APlayerCharacter> It(GetWorld()); It; ++It)
			{
				APlayerCharacter* TeammatePawn = *It;
				if (!TeammatePawn || TeammatePawn == FocusPawn || TeammatePawn->GetLifeState() == ECharacterLifeState::Dead) continue;
				const AGlobalPlayerState* GPS = TeammatePawn->GetPlayerState<AGlobalPlayerState>();
				if (!GPS || GPS == LocalGPS) continue;

				const bool bSameParty = LocalParty.IsValid() && GPS->GetPartyID() == LocalParty;
				const bool bSameTeam = LocalGPS && LocalGPS->GetTeamId() != FGenericTeamId::NoTeam && GPS->GetTeamId() == LocalGPS->GetTeamId();
				if (!bSameParty && !bSameTeam) continue;

				UImage* Icon = AcquireIcon(IconIndex++, MateIcon);
				PlaceIconInWindow(Icon, WorldToMapUV(TeammatePawn->GetActorLocation()));
				Icon->SetRenderTransformAngle(TeammatePawn->GetActorRotation().Yaw - 90.f);
			}
		}
	}

	for (int32 i = IconIndex; i < IconPool.Num(); ++i)
	{
		IconPool[i]->SetVisibility(ESlateVisibility::Collapsed);
	}
}

FReply UCommonUserWidget_WorldMap::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bMinimapMode && InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		HandleMarkerClick(InGeometry, InMouseEvent);
		return FReply::Handled();
	}
	if (!bMinimapMode && InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bDragging = true;
		DragMouseStart = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());
		DragCenterStart = TargetCenterUV;
		return FReply::Handled().CaptureMouse(TakeWidget());
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UCommonUserWidget_WorldMap::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bDragging && InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bDragging = false;
		return FReply::Handled().ReleaseMouseCapture();
	}
	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

FReply UCommonUserWidget_WorldMap::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bMinimapMode && bDragging)
	{
		const FVector2D CursorPos = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());
		const FVector2D Delta = CursorPos - DragMouseStart;
		TargetCenterUV = ClampCenter(DragCenterStart - Delta / (MapResolution * TargetZoom), TargetZoom);
		return FReply::Handled();
	}
	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

FReply UCommonUserWidget_WorldMap::NativeOnMouseWheel(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bMinimapMode) return Super::NativeOnMouseWheel(InGeometry, InMouseEvent);

	const FVector2D WindowSize = Canvas_Map ? Canvas_Map->GetCachedGeometry().GetLocalSize() : FVector2D::ZeroVector;
	if (WindowSize.IsNearlyZero()) return FReply::Handled();

	const FVector2D CursorPos = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());
	const float FitZoom = FMath::Min(WindowSize.X, WindowSize.Y) / MapResolution;
	const float ZoomFactor = FMath::Pow(1.25f, InMouseEvent.GetWheelDelta());
	const float NewZoom = FMath::Clamp(TargetZoom * ZoomFactor, FitZoom, MaxZoom);

	const FVector2D UVAtCursor = ViewCenterUV + (CursorPos - WindowSize * 0.5) / (MapResolution * ViewZoom);
	TargetZoom = NewZoom;
	TargetCenterUV = ClampCenter(UVAtCursor - (CursorPos - WindowSize * 0.5) / (MapResolution * NewZoom), NewZoom);

	return FReply::Handled();
}
