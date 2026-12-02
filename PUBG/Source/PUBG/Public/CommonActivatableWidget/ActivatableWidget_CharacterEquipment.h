// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCommonActivatableWidget.h"
#include "ActivatableWidget_CharacterEquipment.generated.h"

class UBackpackManagerComponent;
class UBorder;
class UImage;
class UTextBlock;
class UActivatableWidget_EquipmentSlot;
class ACharacterPreview;
class APlayerCharacter;
class UTextureRenderTarget2D;

UCLASS()
class PUBG_API UActivatableWidget_CharacterEquipment : public UBaseCommonActivatableWidget
{
	GENERATED_BODY()

public:
	void InitEquipment();

	UFUNCTION(BlueprintCallable, Category = "Preview")
	void AddPreviewYaw(float DeltaYaw);

	UFUNCTION(BlueprintCallable, Category = "Preview")
	void SetPreviewYaw(float NewYaw);

protected:
	virtual void NativeDestruct() override;
	virtual void NativeOnDeactivated() override;
	virtual void NativeOnActivated() override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION()
	void OnWeaponAttachmentsChangedHandler();

	UFUNCTION()
	void OnInventoryChangedHandler();

private:
	void UpdateShieldUI();

	void SetupCharacterPreview();
	void RefreshCharacterPreview();
	void RefreshCharacterPreviewDeferred();

	APlayerCharacter* GetViewedCharacter() const;

	UPROPERTY()
	TObjectPtr<UBackpackManagerComponent> CachedComp;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Helmet;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Back;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Armor;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Head;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Glasses;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Mask;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Shirt;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Jacket;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Glove;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Legs;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UActivatableWidget_EquipmentSlot> WB_BodyEquipmentItem_Shoes;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UBorder> Border_HelmetShield;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TextBlock_HelmetShield;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UBorder> Border_ArmorShield;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TextBlock_ArmorShield;


	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	TSubclassOf<ACharacterPreview> PreviewActorClass;

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	TObjectPtr<UTextureRenderTarget2D> RenderTargetAsset;

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	FName PreviewPrimary1Socket = TEXT("Primary1_Socket");

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	FName PreviewPrimary2Socket = TEXT("Primary2_Socket");

	UPROPERTY()
	TObjectPtr<ACharacterPreview> PreviewActor;

	FTimerHandle PreviewRefreshTimer;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Image_VisCharacter;

	UPROPERTY(EditDefaultsOnly, Category = "Preview")
	float PreviewDragDegreesPerPixel = -0.6f;

	bool bPreviewDragging = false;

	void DestroyCharacterPreview();

	FString CachedPreviewSignature;

	bool IsPointerOnPreviewImage(const FVector2D& ScreenPos) const;
};
