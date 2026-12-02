// Fill out your copyright notice in the Description page of Project Settings.

#include "CommonActivatableWidget/ActivatableWidget_CharacterEquipment.h"

#include "ActorComponent/BackpackManagerComponent.h"
#include "Actor/CharacterPreview.h"
#include "Character/PlayerCharacter.h"
#include "CommonActivatableWidget/ActivatableWidget_EquipmentSlot.h"
#include "Components/Border.h"
#include "Components/Image.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/TextBlock.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Object/BackpackItemDefinition.h"
#include "Object/BackpackItemFragment_Attachment.h"
#include "Object/BackpackItemFragment_Mount.h"
#include "Object/BackpackItemInstance.h"
#include "PlayerController/GlobalPlayerController.h"
#include "PlayerState/GlobalPlayerState.h"
#include "PUBGGameplayTag.h"
#include "PUBGType.h"
#include "TimerManager.h"

void UActivatableWidget_CharacterEquipment::InitEquipment()
{
	if (WB_BodyEquipmentItem_Helmet)  WB_BodyEquipmentItem_Helmet->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Back)    WB_BodyEquipmentItem_Back->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Armor)   WB_BodyEquipmentItem_Armor->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Head)    WB_BodyEquipmentItem_Head->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Glasses) WB_BodyEquipmentItem_Glasses->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Mask)    WB_BodyEquipmentItem_Mask->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Shirt)   WB_BodyEquipmentItem_Shirt->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Jacket)  WB_BodyEquipmentItem_Jacket->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Glove)   WB_BodyEquipmentItem_Glove->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Legs)    WB_BodyEquipmentItem_Legs->InitEquipmentSlot();
	if (WB_BodyEquipmentItem_Shoes)   WB_BodyEquipmentItem_Shoes->InitEquipmentSlot();

	if (APlayerController* PC = GetOwningPlayer())
	{

		AGlobalPlayerState* PS = nullptr;
		if (const AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(PC))
		{
			PS = GPC->GetViewedPlayerState();
		}
		else
		{
			PS = PC->GetPlayerState<AGlobalPlayerState>();
		}
		if (PS)
		{
			UBackpackManagerComponent* NewComp = PS->FindComponentByClass<UBackpackManagerComponent>();
			if (CachedComp && CachedComp != NewComp)
			{
				CachedComp->OnInventoryChanged.RemoveDynamic(this, &UActivatableWidget_CharacterEquipment::OnInventoryChangedHandler);
			}
			CachedComp = NewComp;
			if (CachedComp)
			{

				CachedComp->OnInventoryChanged.RemoveDynamic(this, &UActivatableWidget_CharacterEquipment::OnInventoryChangedHandler);
				CachedComp->OnInventoryChanged.AddDynamic(this, &UActivatableWidget_CharacterEquipment::OnInventoryChangedHandler);
				CachedComp->OnWeaponAttachmentsChanged.RemoveDynamic(this, &UActivatableWidget_CharacterEquipment::OnWeaponAttachmentsChangedHandler);
				CachedComp->OnWeaponAttachmentsChanged.AddDynamic(this, &UActivatableWidget_CharacterEquipment::OnWeaponAttachmentsChangedHandler);
			}
		}
	}

	UpdateShieldUI();

	SetupCharacterPreview();
	RefreshCharacterPreview();
}

void UActivatableWidget_CharacterEquipment::DestroyCharacterPreview()
{
	bPreviewDragging = false;

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(PreviewRefreshTimer);
	}

	if (PreviewActor)
	{
		PreviewActor->Destroy();
		PreviewActor = nullptr;
	}

	CachedPreviewSignature.Empty();
}

void UActivatableWidget_CharacterEquipment::NativeOnDeactivated()
{
	DestroyCharacterPreview();
	Super::NativeOnDeactivated();
}

void UActivatableWidget_CharacterEquipment::NativeOnActivated()
{
	Super::NativeOnActivated();

	SetupCharacterPreview();
	RefreshCharacterPreview();
}

void UActivatableWidget_CharacterEquipment::NativeDestruct()
{
	DestroyCharacterPreview();

	if (CachedComp)
	{
		CachedComp->OnInventoryChanged.RemoveDynamic(this, &UActivatableWidget_CharacterEquipment::OnInventoryChangedHandler);
		CachedComp->OnWeaponAttachmentsChanged.RemoveDynamic(this, &UActivatableWidget_CharacterEquipment::OnWeaponAttachmentsChangedHandler);
		CachedComp = nullptr;
	}
	Super::NativeDestruct();
}

void UActivatableWidget_CharacterEquipment::OnInventoryChangedHandler()
{
	UpdateShieldUI();

	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(PreviewRefreshTimer);
		World->GetTimerManager().SetTimer(PreviewRefreshTimer, this, &UActivatableWidget_CharacterEquipment::RefreshCharacterPreviewDeferred, 0.1f, false);
	}
}

void UActivatableWidget_CharacterEquipment::OnWeaponAttachmentsChangedHandler()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(PreviewRefreshTimer);
		World->GetTimerManager().SetTimer(PreviewRefreshTimer, this, &UActivatableWidget_CharacterEquipment::RefreshCharacterPreviewDeferred, 0.1f, false);
	}
}

void UActivatableWidget_CharacterEquipment::RefreshCharacterPreviewDeferred()
{
	RefreshCharacterPreview();
}

void UActivatableWidget_CharacterEquipment::UpdateShieldUI()
{
	if (!CachedComp) return;

	UBackpackItemInstance* HelmetItem = CachedComp->GetEquipmentItem(EEquipmentSlot::Helmet);

	if (Border_HelmetShield)
	{
		Border_HelmetShield->SetVisibility(HelmetItem ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	if (TextBlock_HelmetShield)
	{
		if (HelmetItem)
		{
			float Durability = HelmetItem->GetItemAttribute(PUBGGameplayTag::PUBG_BackpackItemInstance_HelmetDurability);
			TextBlock_HelmetShield->SetText(FText::AsNumber(FMath::RoundToInt(Durability)));
		}
	}

	UBackpackItemInstance* ArmorItem = CachedComp->GetEquipmentItem(EEquipmentSlot::Vest);

	if (Border_ArmorShield)
	{
		Border_ArmorShield->SetVisibility(ArmorItem ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	if (TextBlock_ArmorShield)
	{
		if (ArmorItem)
		{
			float Durability = ArmorItem->GetItemAttribute(PUBGGameplayTag::PUBG_BackpackItemInstance_VestDurability);
			TextBlock_ArmorShield->SetText(FText::AsNumber(FMath::RoundToInt(Durability)));
		}
	}
}

APlayerCharacter* UActivatableWidget_CharacterEquipment::GetViewedCharacter() const
{
	if (APlayerController* PC = GetOwningPlayer())
	{
		AGlobalPlayerState* PS = nullptr;
		if (const AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(PC))
		{
			PS = GPC->GetViewedPlayerState();
		}
		else
		{
			PS = PC->GetPlayerState<AGlobalPlayerState>();
		}
		if (PS)
		{
			return Cast<APlayerCharacter>(PS->GetPawn());
		}
	}
	return nullptr;
}

void UActivatableWidget_CharacterEquipment::SetupCharacterPreview()
{
	if (PreviewActor || !PreviewActorClass || !GetWorld()) return;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	CachedPreviewSignature.Empty();

	PreviewActor = GetWorld()->SpawnActor<ACharacterPreview>(PreviewActorClass, FVector(0.f, 0.f, -10000.f), FRotator::ZeroRotator, Params);

	if (PreviewActor && RenderTargetAsset)
	{
		PreviewActor->SetRenderTarget(RenderTargetAsset);
	}
}

void UActivatableWidget_CharacterEquipment::RefreshCharacterPreview()
{
	if (!PreviewActor || !RenderTargetAsset) return;

	USkeletalMesh* BodyMesh = nullptr;
	if (APlayerCharacter* ViewedChar = GetViewedCharacter())
	{
		if (ViewedChar->GetMesh())
		{
			BodyMesh = ViewedChar->GetMesh()->GetSkeletalMeshAsset();
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("CharacterPreview: viewed character is null (PS/Pawn 未就绪)"));
	}

	PreviewActor->SetRenderTarget(RenderTargetAsset);

	TArray<FCharacterPreviewMount> Mounts;

	if (CachedComp)
	{
		for (int32 i = 1; i <= static_cast<int32>(EEquipmentSlot::Mask); ++i)
		{
			UBackpackItemInstance* Item = CachedComp->GetEquipmentItem(static_cast<EEquipmentSlot>(i));
			if (!Item || !Item->Definition) continue;

			UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(
				UBackpackItemDefinition::FindBackpackItemFragmentByClass(Item->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
			if (!MountFrag || !MountFrag->EquipmentMesh) continue;

			FCharacterPreviewMount Entry;
			Entry.Mesh = MountFrag->EquipmentMesh;
			Entry.SocketName = MountFrag->AttachSocketName;
			Mounts.Add(Entry);
		}

		for (int32 i = 0; i < 5; ++i)
		{
			UBackpackItemInstance* WeaponItem = CachedComp->GetWeaponSlotItem(i);
			if (!WeaponItem || !WeaponItem->Definition) continue;

			UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(
				UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
			if (!MountFrag || !MountFrag->EquipmentMesh) continue;

			FCharacterPreviewMount Entry;
			Entry.Mesh = MountFrag->EquipmentMesh;
			FName DesiredSocket = NAME_None;
			if (i == 0) DesiredSocket = GetViewedCharacter() ? GetViewedCharacter()->GetPrimaryWeaponSocket(0) : PreviewPrimary1Socket;
			else if (i == 1) DesiredSocket = GetViewedCharacter() ? GetViewedCharacter()->GetPrimaryWeaponSocket(1) : PreviewPrimary2Socket;
			else DesiredSocket = MountFrag->AttachSocketName;

			TArray<FName> SocketCandidates;
			SocketCandidates.Add(DesiredSocket);
			if (i == 0)
			{
				SocketCandidates.Add(PreviewPrimary1Socket);
				SocketCandidates.Add(MountFrag->AttachSocketName);
			}
			else if (i == 1)
			{
				SocketCandidates.Add(PreviewPrimary2Socket);
				SocketCandidates.Add(MountFrag->AttachSocketName);
			}
			else
			{
				SocketCandidates.Add(MountFrag->HeldSocketName);
			}

			FName FinalSocket = NAME_None;
			for (FName Candidate : SocketCandidates)
			{
				if (Candidate == NAME_None) continue;
				if (!PreviewActor->HasSocket(Candidate)) continue;
				FinalSocket = Candidate;
				break;
			}

			if (FinalSocket == NAME_None)
			{
				UE_LOG(LogTemp, Warning, TEXT("[CharacterPreview] 武器槽 %d 找不到可用 socket（角色配置=%s / 物品配置=%s），这件武器不会出现在预览里"),
					i, *DesiredSocket.ToString(), *MountFrag->AttachSocketName.ToString());
				continue;
			}

			Entry.SocketName = FinalSocket;

			TSet<EAttachmentSlot> ProcessedSlots;
			for (const FItemAttachment& Attach : WeaponItem->ItemAttachments)
			{
				if (!Attach.ItemInstance || !Attach.ItemInstance->Definition) continue;
				if (ProcessedSlots.Contains(Attach.Slot)) continue;
				ProcessedSlots.Add(Attach.Slot);

				UBackpackItemFragment_Attachment* AttachFrag = Cast<UBackpackItemFragment_Attachment>(
					UBackpackItemDefinition::FindBackpackItemFragmentByClass(Attach.ItemInstance->Definition->GetClass(), UBackpackItemFragment_Attachment::StaticClass()));
				if (!AttachFrag) continue;

				FName AttachSocket = NAME_None;
				switch (AttachFrag->TargetSlot)
				{
				case EAttachmentSlot::Scope:    AttachSocket = TEXT("Scope_Socket"); break;
				case EAttachmentSlot::Muzzle:   AttachSocket = TEXT("Muzzle_Socket"); break;
				case EAttachmentSlot::Grip:     AttachSocket = TEXT("Grip_Socket"); break;
				case EAttachmentSlot::Magazine: AttachSocket = TEXT("Gun_Mag_Socket"); break;
				case EAttachmentSlot::Stock:    AttachSocket = TEXT("Gun_Stock_Socket"); break;
				default: break;
				}
				if (AttachSocket == NAME_None) continue;

				FCharacterPreviewAttachment AttachEntry;
				AttachEntry.Mesh = Attach.ItemInstance->Definition->WorldMesh;
				AttachEntry.SocketName = AttachSocket;
				Entry.Attachments.Add(AttachEntry);
			}

			Mounts.Add(Entry);
		}
	}

	FString NewSignature;
	NewSignature.Append(GetPathNameSafe(BodyMesh));
	NewSignature.AppendChar(TEXT('|'));
	for (const FCharacterPreviewMount& Mount : Mounts)
	{
		NewSignature.Append(GetPathNameSafe(Mount.Mesh.Get()));
		NewSignature.AppendChar(TEXT(':'));
		NewSignature.Append(Mount.SocketName.ToString());
		NewSignature.AppendChar(TEXT('|'));
		for (const FCharacterPreviewAttachment& Attachment : Mount.Attachments)
		{
			NewSignature.Append(GetPathNameSafe(Attachment.Mesh.Get()));
			NewSignature.AppendChar(TEXT('@'));
			NewSignature.Append(Attachment.SocketName.ToString());
			NewSignature.AppendChar(TEXT('|'));
		}
	}

	if (NewSignature == CachedPreviewSignature)
	{
		return;
	}
	CachedPreviewSignature = NewSignature;

	PreviewActor->SetPreviewMesh(BodyMesh);
	PreviewActor->ApplyMounts(Mounts);

	PreviewActor->RefreshPreview();
}

void UActivatableWidget_CharacterEquipment::AddPreviewYaw(float DeltaYaw)
{
	if (!PreviewActor || FMath::IsNearlyZero(DeltaYaw)) return;

	PreviewActor->AddPreviewYaw(DeltaYaw);
	PreviewActor->RefreshPreview();
}

void UActivatableWidget_CharacterEquipment::SetPreviewYaw(float NewYaw)
{
	if (!PreviewActor) return;

	PreviewActor->SetPreviewYaw(NewYaw);
	PreviewActor->RefreshPreview();
}

bool UActivatableWidget_CharacterEquipment::IsPointerOnPreviewImage(const FVector2D& ScreenPos) const
{
	if (!Image_VisCharacter) return false;

	const FGeometry& ImageGeometry = Image_VisCharacter->GetCachedGeometry();
	if (ImageGeometry.GetLocalSize().IsNearlyZero()) return false;

	return ImageGeometry.IsUnderLocation(ScreenPos);
}

FReply UActivatableWidget_CharacterEquipment::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bPreviewDragging)
	{
		bPreviewDragging = false;
		if (PreviewActor) PreviewActor->SetCaptureEveryFrame(false);
	}

	if (PreviewActor && !bPreviewDragging
		&& InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton
		&& IsPointerOnPreviewImage(InMouseEvent.GetScreenSpacePosition()))
	{
		bPreviewDragging = true;
		PreviewActor->SetCaptureEveryFrame(true);
		return FReply::Handled().CaptureMouse(TakeWidget());
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UActivatableWidget_CharacterEquipment::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bPreviewDragging && InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		bPreviewDragging = false;
		if (PreviewActor) PreviewActor->SetCaptureEveryFrame(false);
		return FReply::Handled().ReleaseMouseCapture();
	}

	return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}

FReply UActivatableWidget_CharacterEquipment::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (bPreviewDragging && PreviewActor)
	{
		const float DeltaX = InMouseEvent.GetCursorDelta().X;
		if (!FMath::IsNearlyZero(DeltaX))
		{
			PreviewActor->AddPreviewYaw(DeltaX * PreviewDragDegreesPerPixel);
		}

		return FReply::Handled();
	}

	return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}
