// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "PUBGType.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

class UBackpackItemFragment_Throwable;
class UBackpackItemDefinition;
class APickupItem;
class UMotionWarpingComponent;
class UBackpackItemFragment_Weapon;
class USphereComponent;
class UBaseCommonActivatableWidget;
class UCommonActivatableWidget;
class UCharacterAnimInstance;
class USpringArmComponent;
class UCameraComponent;
class USplineMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class UInputAction;
class UNiagaraSystem;
class UStaticMeshComponent;
struct FInputActionInstance;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponSlotChanged);

UCLASS()
class PUBG_API APlayerCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	UPROPERTY(Transient)
	TObjectPtr<UAnimMontage> ActiveClimbMontage = nullptr;
	UFUNCTION(BlueprintCallable)
	void AnimNotify_AttachWeaponToBack();

	UFUNCTION(BlueprintCallable)
	void AnimNotify_AttachWeaponToHand();

	UFUNCTION(BlueprintCallable)
	void AnimNotify_ReloadMagGrab();

	UFUNCTION(BlueprintCallable)
	void AnimNotify_ReloadMagIn();

	UFUNCTION(BlueprintCallable)
	void AnimNotify_ReloadMagOut();

	void BeginClimbState();

	UFUNCTION()
	void Client_InitASC();

	UFUNCTION(Client, Reliable)
	void Client_ShowReviveCountdown();

	UFUNCTION(Client, Reliable)
	void Client_StopReviveCountdown();

	UPROPERTY(ReplicatedUsing = OnRep_ClimbWarpTarget)
	FVector_NetQuantize ClimbTopTarget = FVector::ZeroVector;
	UPROPERTY(ReplicatedUsing = OnRep_ClimbWarpTarget)
	FVector_NetQuantize ClimbWarpTarget = FVector::ZeroVector;
	UPROPERTY(EditDefaultsOnly)
	float CorpseLingerDuration = 3.f;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMesh> DeathBoxMesh;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> DeathMontage;

	void EndClimbState();

	virtual void FellOutOfWorld(const UDamageType& DmgType) override;

	APlayerCharacter* FindDownedTeammateForRevive() const;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	bool GetAttachToHandWhenNotifyFires() const { return bAttachToHandWhenNotifyFires; }

	ECharacterGait GetCharacterGait() const { return CharacterGait; }

	ECharacterHeldSlot GetCharacterHeldSlot() const { return CharacterHeldSlot; }

	ECharacterStance GetCharacterStance() const { return CharacterStance; }

	float GetControllerRotator_Pitch() const { return ControllerRotator_Pitch; }

	float GetControllerRotator_Yaw() const { return ControllerRotator_Yaw; }

	UFUNCTION(BlueprintPure)
	float GetCrosshairSpreadDegrees() const;

	EWeaponFireMode GetCurrentFireModeEnum() const;

	float GetCurrentLeanDirection() const { return CurrentLeanDirection; }

	FString GetCurrentWeaponName() const;

	int32 GetCurrentWeaponSlotIndex() const;

	USkeletalMeshComponent* GetHeldWeaponComp() const;

	bool GetIsReloading() const { return bIsReloading; }

	bool GetIsSwitchingWeapon() const { return bIsSwitchingWeapon; }

	bool GetIsTogglingFireMode() const { return bIsTogglingFireMode; }

	APlayerState* GetLastKillerPS() const { return LastKillerPS; }

	ECharacterLifeState GetLifeState() const { return LifeState; }

	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	APickupItem* GetPickupItemUnderCrosshair() const { return TracePickupItem(); }

	FName GetPrimaryWeaponSocket(int32 SlotIndex) const { return SlotIndex <= 0 ? Primary1Socket_Character : Primary2Socket_Character; }

	float GetReplicatedCtrlPitch() const { return ControllerRotator_Pitch; }

	float GetReplicatedCtrlYaw() const { return ControllerRotator_Yaw; }

	void HandleHealthZero();

	bool HasBloodImpactFX() const { return BloodImpactFX != nullptr; }

	bool HasLivingTeammate() const;

	bool IsBeingRevived() const { return bIsBeingRevived; }

	bool IsHealing() const { return bIsHealing; }

	bool IsHoldingFireArm() const;

	bool IsReviving() const { return bIsReviving; }

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayBloodImpact(FVector_NetQuantize ImpactPoint, FVector_NetQuantizeNormal ImpactNormal, float Scale);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayClimbMontage(UAnimMontage* Montage);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayDownedMontage();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayGrenadeMontage(UAnimMontage* MontageToPlay);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayHealMontage(UAnimMontage* MontageToPlay);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayHitReaction(const FVector_NetQuantize& DamageSourceLocation);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayImpactFX(FVector ImpactPoint, FVector ImpactNormal, UNiagaraSystem* ImpactFX, UMaterialInterface* BulletHoleDecal, float BulletHoleSize, float BulletHoleLifeSpan);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayImpactSound(USoundBase* ImpactSound, const FVector_NetQuantize& Location);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayPunchMontage(UAnimMontage* MontageToPlay);

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlaySwingSound(USoundBase* SwingSound, const FVector_NetQuantize& Location, bool bSkipOwningClient);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlaySwitchWeaponMontage(UAnimMontage* MontageToPlay, float PlayRate);

	void NotifyHeldWeaponSlotContentChanged(int32 SlotIndex);

	virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;

	virtual void OnRep_PlayerState() override;

	virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;

	UPROPERTY(BlueprintAssignable)
	FOnWeaponSlotChanged OnWeaponSlotChanged;

	void PlayHealMontageLocal(UAnimMontage* MontageToPlay);

	void PlayPunchMontage(UAnimMontage* MontageToPlay);

	void PlayPunchSwingSound(USoundBase* SwingSound, const FVector& Location, bool bSkipOwningClient = true);

	virtual void PossessedBy(AController* NewController) override;

	static constexpr float ReviveDurationSeconds = 9.f;
	UPROPERTY(EditDefaultsOnly, Category = "Revive")
	float ReviveHealthAfter = 20.f;
	UPROPERTY(EditDefaultsOnly, Category = "Revive")
	float ReviveMaxDistance = 110.f;
	UFUNCTION(Server, Reliable)
	void Server_CancelRevive();

	UFUNCTION()
	void Server_InitASC();

	UFUNCTION(Server, Reliable)
	void Server_PlayGrenadeMontage(UAnimMontage* MontageToPlay);

	UFUNCTION(Server, Reliable)
	void Server_SetThrowMode(EThrowMode NewMode);

	UFUNCTION(Server, Reliable)
	void Server_StartRevive(APlayerCharacter* Victim);

	UFUNCTION(Server, Reliable)
	void Server_ThrowGrenade(FVector_NetQuantizeNormal ThrowDirection, float RemainingFuse);

	void SetHealing(bool bNew);

	void SetLastKillerPS(APlayerState* InPS) { LastKillerPS = InPS; }

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	bool ShouldEnableUpperBodyAim() const;

	UFUNCTION(BlueprintPure)
	bool ShouldEnableWeaponIK() const;

	UFUNCTION(BlueprintPure)
	bool ShouldShowCrosshairBars() const;

	UFUNCTION(BlueprintPure)
	bool ShouldShowCrosshairCenter() const;

	void SuppressHeldWeaponFollow(float Seconds);

	virtual void Tick(float DeltaTime) override;

	void ToggleBackpackUI();

	void ToggleMapUI();

	UFUNCTION(BlueprintCallable, Category = "Revive")
	bool TryStartRevive();

	UPROPERTY(ReplicatedUsing = OnRep_IsClimbing)
	bool bIsClimbing = false;
	UPROPERTY(ReplicatedUsing = OnRep_IsHealing)
	bool bIsHealing = false;
	UPROPERTY(Replicated)
	bool bIsPunching = false;

protected:
	void ApplyCameraState();

	void ApplyCharacterGait();

	static bool AreTeammates(const APlayerCharacter* A, const APlayerCharacter* B);

	void BeginCookGrenade();

	virtual void BeginPlay() override;

	void BeginSwitchWeapon(ECharacterHeldSlot NewSlot);

	void BleedTick();

	void BroadcastKillFeed(EKillFeedType FeedType);

	void CancelReviveInternal(bool bNotifyVictim);

	void ClearAttachmentsFromWeaponMesh(USkeletalMeshComponent* WeaponMesh);

	UFUNCTION(Client, Reliable)
	void Client_FireRejected();

	void EnableRagdoll();

	void EnterDead();

	void EnterDowned();

	void FireBurstShot();

	void FireOneShot();

	EWeaponFireMode GetCurrentFireMode(UBackpackItemInstance* WeaponItem, UBackpackItemFragment_Weapon* WeaponFrag) const;

	FVector GetGrenadeStartLocation(const FVector& ThrowDir) const;

	int32 GetHeldCurrentAmmo() const;

	UStaticMesh* GetHeldMagazineMesh() const;

	EInputMethod GetInputMethodSetting(EToggleableInputAction Action) const;

	UBackpackItemFragment_Throwable* GetThrowableFrag() const;

	UPROPERTY(EditDefaultsOnly, Category = "InitialEquipment")
	int32 InitialAmmoAmount = 100;

	bool IsSlotOccupied(ECharacterHeldSlot Slot) const;

	bool IsUnlimitedAmmoLevel() const;

	virtual void Landed(const FHitResult& Hit) override;

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_FireEffect(const FVector_NetQuantize& MuzzleLocation);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_HideCorpse();

	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_PlayDryFireSound();

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlayReloadMontage(UAnimMontage* MontageToPlay);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlaySwitchFireModeMontage(UAnimMontage* MontageToPlay);

	void OnAim(const FInputActionInstance& Value);

	void OnAutoMove(const FInputActionValue& Value);

	void OnCrouch(const FInputActionValue& Value);

	void OnCrouchCompleted(const FInputActionValue& Value);

	void OnFire(const FInputActionInstance& Value);

	void OnHolster(const FInputActionValue& Value);

	UFUNCTION()
	void OnInventoryChangedHandler();

	void OnJump(const FInputActionValue& Value);

	void OnLean(const FInputActionInstance& Value);

	void OnLook(const FInputActionValue& Value);

	void OnMapMarker(const FInputActionValue& Value);

	void OnMove(const FInputActionValue& Value);

	virtual void OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode) override;

	void OnPickup(const FInputActionValue& Value);

	void OnPunch(const FInputActionValue& Value);

	void OnReload(const FInputActionValue& Value);

	UFUNCTION()
	void OnReloadMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnRep_CharacterGait();

	UFUNCTION()
	void OnRep_CharacterHeldSlot();

	UFUNCTION()
	void OnRep_CharacterStance();

	UFUNCTION()
	void OnRep_ClimbWarpTarget();

	UFUNCTION()
	void OnRep_IsAiming();

	UFUNCTION()
	void OnRep_IsBeingRevived();

	UFUNCTION()
	void OnRep_IsClimbing();

	UFUNCTION()
	void OnRep_IsHealing();

	UFUNCTION()
	void OnRep_LifeState();

	UFUNCTION()
	void OnRep_ThrowMode();

	UFUNCTION()
	void OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void OnSprint(const FInputActionInstance& Value);

	UFUNCTION()
	void OnSwitchFireModeMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	void OnSwitchHeld(const FInputActionValue& Value);

	UFUNCTION()
	void OnSwitchWeaponMontageBlendOut(UAnimMontage* Montage, bool bInterrupted);

	UFUNCTION()
	void OnSwitchWeaponMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	void OnToggleBackpack(const FInputActionValue& Value);

	void OnToggleFireMode(const FInputActionValue& Value);

	void OnToggleLobbyMenu(const FInputActionValue& Value);

	void OnToggleMap(const FInputActionValue& Value);

	void OnTogglePerspective(const FInputActionValue& Value);

	void OnToggleSystemMenu(const FInputActionValue& Value);

	void OnUseHeal(const FInputActionValue& Value);

	void OnWalk(const FInputActionInstance& Value);

	UFUNCTION()
	void OnWeaponAttachmentsChangedHandler();

	void PlayDryFireSound();

	void PlayPendingEquip();

	void RefreshAttachmentsOnly();

	void RefreshEquipmentVisuals();

	void RefreshWeaponVisuals();

	void ReleaseGrenade();

	void ResetWeaponRuntimeState();

	USoundBase* ResolveDryFireSound() const;

	UAnimMontage* ResolveEquipMontage(ECharacterHeldSlot Slot) const;

	float ReviveElapsed = 0.f;

	void ReviveSelf(float ReviveHealthValue);

	void ReviveTick();

	FTimerHandle ReviveTimerHandle;
	UPROPERTY()
	TObjectPtr<APlayerCharacter> RevivingTarget;
	UFUNCTION(Server, Reliable)
	void Server_FinishReload();

	UFUNCTION(Server, Reliable)
	void Server_Fire(const FVector_NetQuantize& MuzzleLocation, const FVector_NetQuantize& AimPoint);

	UFUNCTION(Server, Unreliable)
	void Server_PlayDryFireSound();

	UFUNCTION(Server, Reliable)
	void Server_PlaySwitchWeaponMontage(UAnimMontage* MontageToPlay, float PlayRate);

	UFUNCTION(Server, Reliable)
	void Server_SetAiming(bool bNewAiming);

	UFUNCTION(Server, Reliable)
	void Server_SetCharacterGait(ECharacterGait NewCharacterGait);

	UFUNCTION(Server, Reliable)
	void Server_SetCharacterHeldSlot(ECharacterHeldSlot NewSlot);

	UFUNCTION(Server, Reliable)
	void Server_SetCharacterStance(ECharacterStance NewCharacterStance);

	UFUNCTION(Server, Unreliable)
	void Server_SetControllerRotator(float NewYaw, float NewPitch);

	UFUNCTION(Server, Unreliable)
	void Server_SetLeanDirection(float NewLeanDirection);

	UFUNCTION(Server, Reliable)
	void Server_StartReload(UAnimMontage* MontageToPlay);

	UFUNCTION(Server, Reliable)
	void Server_ToggleFireMode();

	UStaticMeshComponent* SpawnHandMagMesh(UStaticMesh* MagMesh);

	void ToggleThrowMode();

	APickupItem* TracePickupItem() const;

	bool TryStartReload();

	UPROPERTY(EditDefaultsOnly, Category = "InitialEquipment")
	TSoftClassPtr<UBackpackItemDefinition> InitialWeaponClass = TSoftClassPtr<UBackpackItemDefinition>(FSoftObjectPath(TEXT("/Game/PUBG/Blueprint/BackpackItemDefinition/BP_AKM.BP_AKM_C")));

	UPROPERTY(EditDefaultsOnly, Category = "InitialEquipment")
	TSoftClassPtr<UBackpackItemDefinition> InitialAmmoClass = TSoftClassPtr<UBackpackItemDefinition>(FSoftObjectPath(TEXT("/Game/PUBG/Blueprint/BackpackItemDefinition/BP_762.BP_762_C")));

	void UpdateCharacterHeldSlotAnimLayer();

	void UpdateGrenadeTrajectory();

	UPROPERTY(ReplicatedUsing = OnRep_IsBeingRevived)
	bool bIsBeingRevived = false;
	UPROPERTY(Transient)
	bool bIsReviving = false;

private:
	float ADSAlignAlpha = 0.f;
	UPROPERTY(EditDefaultsOnly)
	float ADSAlignInterpSpeed = 12.f;
	UPROPERTY(EditDefaultsOnly)
	float ADSCameraInterpSpeed = 20.f;
	float AccumulatedRecoilPitch = 0.f;
	float AccumulatedRecoilYaw = 0.f;
	UPROPERTY(Transient)
	TObjectPtr<UAnimMontage> ActiveReloadMontage = nullptr;
	FTimerHandle AimHoldTimer;
	FQuat AppliedADSMeshDelta = FQuat::Identity;
	FTimerHandle AttachmentRefreshTimer;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> BackpackWidgetClass;
	float BaseBoomZ = 0.f;
	UPROPERTY(EditDefaultsOnly)
	float BleedDamagePerSecond = 5.f;
	FTimerHandle BleedTimerHandle;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	int32 BloodBurstCount = 1;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	float BloodBurstSpread = 0.f;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	float BloodDecalLifeSpan = 30.f;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	TObjectPtr<UMaterialInterface> BloodDecalMaterial;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	TObjectPtr<UNiagaraSystem> BloodImpactFX;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	TObjectPtr<USoundBase> BloodImpactSound;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	TObjectPtr<UMaterialInterface> BloodOverrideMaterial;
	float BoomZCompensation = 0.f;
	int32 BurstShotsRemaining = 0;
	float CachedRecoilRecoveryRatio = 0.6f;
	UPROPERTY()
	TArray<TObjectPtr<UBackpackItemInstance>> CachedWeaponSlotItems;
	UPROPERTY(EditDefaultsOnly)
	float CameraInterpSpeed = 10.f;
	UPROPERTY()
	TObjectPtr<UCharacterAnimInstance> CharacterAnimInstance;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_Downed;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_Melee;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_Pistol;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_Rifle;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_Throwable;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_ThrowableOverhand;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_ThrowableUnderhand;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UAnimInstance> CharacterAnimLayerInstance_Unarmed;
	UPROPERTY(ReplicatedUsing = OnRep_CharacterGait)
	ECharacterGait CharacterGait = ECharacterGait::Jog;
	UPROPERTY(ReplicatedUsing = OnRep_CharacterHeldSlot)
	ECharacterHeldSlot CharacterHeldSlot = ECharacterHeldSlot::Unarmed;
	UPROPERTY(ReplicatedUsing = OnRep_CharacterStance)
	ECharacterStance CharacterStance = ECharacterStance::Stand;

	void ClearPendingOldHeldMesh();

	int32 ConsecutiveShots = 0;
	UPROPERTY(Replicated)
	float ControllerRotator_Pitch;
	UPROPERTY(Replicated)
	float ControllerRotator_Yaw;
	FTimerHandle CorpseHideTimerHandle;
	UPROPERTY(EditDefaultsOnly)
	float CrouchCamInterpSpeed = 8.f;
	UPROPERTY()
	TObjectPtr<UBackpackItemInstance> CurrentHeldWeaponInstance;
	UPROPERTY(Replicated)
	float CurrentLeanDirection = 0.f;
	float CurrentLeanOffset = 0.f;
	float CurrentRecoilSpread = 0.f;
	UPROPERTY()
	TObjectPtr<UAnimMontage> CurrentSwitchWeaponMontage;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UDataTable> DT_CharacterGaitSettings;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UDataTable> DT_TPPCameraSettings;
	FVector DefaultFPPCameraRelativeLoc = FVector::ZeroVector;
	UPROPERTY(EditDefaultsOnly)
	float DownedHealthPool = 150.f;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> DownedMontage;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> EquipMeleeMontage;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> EquipPrimary1Montage;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> EquipPrimary2Montage;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> EquipSecondaryMontage;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> EquipThrowableMontage;
	UPROPERTY()
	TMap<EEquipmentSlot, TObjectPtr<USkeletalMeshComponent>> EquippedMeshComponents;
	float FOVInterpSpeed = 12.f;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	FVector BloodDecalSize = FVector(14.f, 22.f, 14.f);

	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	FVector2D BloodScaleRange = FVector2D(0.85f, 1.2f);

	UPROPERTY(EditDefaultsOnly)
	float FatalFallSpeed = 2100.f;
	FTimerHandle FireModeLockTimerHandle;
	FTimerHandle FireTimerHandle;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UCameraComponent> FirstPersonCamera;
	float GrenadeCookStartTime = 0.f;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> GrenadeLandingMarker;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<USoundAttenuation> GunFireAttenuation;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> HandMagMeshComp;
	UPROPERTY(EditDefaultsOnly)
	float HealMoveSpeedMultiplier = 0.5f;

	void HideGrenadeTrajectory();

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UCameraShakeBase> HitCameraShakeClass;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> HitReactMontage_Back;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> HitReactMontage_Front;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> HitReactMontage_Left;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UAnimMontage> HitReactMontage_Right;
	UPROPERTY(EditDefaultsOnly)
	float HitReactionCooldown = 0.4f;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Aim;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_AutoMove;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Back;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Crouch;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Fire;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Holster;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Jump;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Lean;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Look;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_MapMarker;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Move;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Pickup;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Punch;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Reload;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Sprint;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_SwitchHeld;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_ToggleBackpack;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_ToggleFireMode;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_ToggleLobbyMenu;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_ToggleMap;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_TogglePerspective;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_UseHeal;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> IA_Walk;
	float InterpAlpha;
	FVector InterpStartLoc;
	FRotator InterpStartRot;
	FName InterpTargetSocket;
	UPROPERTY()
	TObjectPtr<USkeletalMeshComponent> InterpWeaponMesh;
	float InventoryVisualCheckTimer = 0.f;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UMaterialInterface> LandingMarkerMaterial;
	float LastEmptySoundTime = 0.f;
	float LastFireTime = -100.f;
	float LastFireTimeForRecoil = -100.f;
	float LastFireTimeForSpread = -100.f;
	ECharacterHeldSlot LastHeldSlot = ECharacterHeldSlot::Unarmed;
	float LastHitReactionTime = -100.f;
	UPROPERTY(Replicated)
	TObjectPtr<APlayerState> LastKillerPS;
	int32 LastSeenInventoryVersion = -1;
	float LastSentControllerPitch;
	float LastSentControllerYaw;
	float LeanInputValue = 0.f;
	UPROPERTY(EditDefaultsOnly)
	float LeanInterpSpeed = 10.f;
	UPROPERTY(EditDefaultsOnly)
	float LeanOffsetDistance = 50.f;
	UPROPERTY(ReplicatedUsing = OnRep_LifeState)
	ECharacterLifeState LifeState = ECharacterLifeState::Alive;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> LobbyMenuWidgetClass;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> MapWidgetClass;
	float MaxFallSpeed = 0.f;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComp;
	FTimerHandle OldHeldMeshCleanupTimerHandle;

	void OnHeldWeaponRefreshSafety();

	bool PendingHeldSlotProcessing = false;
	UPROPERTY(Transient)
	TObjectPtr<USkeletalMeshComponent> PendingOldHeldMesh = nullptr;
	ECharacterHeldSlot PendingTargetSlot = ECharacterHeldSlot::Unarmed;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<USkeletalMeshComponent> PersonHead;
	UPROPERTY(EditDefaultsOnly)
	float PickupTraceDistance = 500.f;
	UPROPERTY(EditDefaultsOnly)
	FName Primary1Socket_Character;
	UPROPERTY(EditDefaultsOnly)
	FName Primary2Socket_Character;
	FTimerHandle PunchMontageTimerHandle;
	FTimerHandle RagdollTimerHandle;
	int32 ReloadingMagSlotIndex = -1;
	UPROPERTY(EditDefaultsOnly)
	float SafeFallSpeed = 900.f;

	void SanitizeWeaponVisuals();

	float SmoothGrenadeStartZ = 0.f;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<USphereComponent> Sphere;
	UPROPERTY(Replicated)
	float SuppressHeldWeaponFollowUntil = -100.f;
	UPROPERTY(EditDefaultsOnly)
	TSoftClassPtr<UBaseCommonActivatableWidget> SystemMenuWidgetClass;
	UPROPERTY(EditDefaultsOnly)
	FName AimCameraSocketName = TEXT("ScopeCamera_Socket");

	UPROPERTY(EditDefaultsOnly)
	FName ScopeAimCameraSocketName = TEXT("ScopeCamera_Socket_Scope");

	float TargetArmLength;
	float TargetFOV = 90.f;
	float TargetRecoilPitch = 0.f;
	float TargetRecoilYaw = 0.f;
	FVector TargetSocketOffset;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<UCameraComponent> ThirdPersonCamera;
	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<USpringArmComponent> ThirdPersonSpringArm;
	UPROPERTY(ReplicatedUsing = OnRep_ThrowMode)
	EThrowMode ThrowMode = EThrowMode::Overhand;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UMaterialInterface> TrajectoryMaterial;
	UPROPERTY(EditAnywhere)
	TObjectPtr<UStaticMesh> TrajectoryMesh;
	UPROPERTY()
	TArray<TObjectPtr<USplineMeshComponent>> TrajectorySegments;
	float TurnInPlaceExpectedYaw = 0.f;
	float TurnInPlaceIdleTime = 0.f;
	UPROPERTY(EditDefaultsOnly, Category = "TurnInPlace")
	float TurnInPlaceServerSpeed = 300.f;
	UPROPERTY(EditDefaultsOnly, Category = "TurnInPlace")
	float TurnInPlaceServerThreshold = 60.f;
	UPROPERTY()
	TArray<TObjectPtr<USkeletalMeshComponent>> WeaponMeshComponents;
	FTimerHandle WeaponSwitchSafetyTimerHandle;
	FTimerHandle WeaponVisualSanitizeTimerHandle;
	bool bAttachToHandWhenNotifyFires = true;
	bool bAutoMoveEnabled = false;
	UPROPERTY(EditDefaultsOnly, Category = "FX|Blood")
	bool bForceOverrideAllBloodSlots = false;
	bool bIsADS = false;
	UPROPERTY(ReplicatedUsing = OnRep_IsAiming)
	bool bIsAiming = false;
	bool bIsCookingGrenade = false;
	bool bIsHoldingFire = false;
	bool bIsInterpolatingWeapon = false;
	bool bIsReloading;
	bool bIsSoftAiming = false;
	bool bIsSwitchingWeapon = false;
	bool bIsTogglingFireMode = false;
	bool bPendingHeldWeaponRefresh = false;
	bool bPreADSFirstPerson = false;
	bool bReloadMagOut = false;
	bool bTurnInPlaceActive = false;
	bool bTurnInPlaceExpectRot = false;
	bool bWantsToSprint = false;
};
