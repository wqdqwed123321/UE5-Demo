// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/PlayerCharacter.h"

#include "EnhancedInputComponent.h"
#include "EngineUtils.h"
#include "MotionWarpingComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PUBGGameplayTag.h"
#include "Settings/SettingsSubsystem.h"
#include "AbilitySystemComponent/CharacterAbilitySystemComponent.h"
#include "Actor/BulletProjectile.h"
#include "Actor/GrenadeProjectile.h"
#include "Actor/PickupItem.h"
#include "ActorComponent/BackpackManagerComponent.h"
#include "Actor/DeathBox.h"
#include "AnimInstance/CharacterAnimInstance.h"
#include "AttributeSet/CharacterAttributeSet.h"
#include "Camera/CameraComponent.h"
#include "CommonActivatableWidget/BaseCommonActivatableWidget.h"
#include "CommonActivatableWidget/ActivatableWidget_Countdown.h"
#include "CommonActivatableWidget/ActivatableWidget_DeathScreen.h"
#include "CommonActivatableWidget/ActivatableWidget_ChickenDinner.h"
#include "CommonActivatableWidget/ActivatableWidget_SystemMenu.h"
#include "CommonUserWidget/CommonUserWidget_NameEntry.h"
#include "Localization/LocalizationLibrary.h"
#include "CommonActivatableWidget/ActivatableWidget_AmmoDrop.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "Components/SplineMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameInstanceSubsystem/UIGameInstanceSubsystem.h"
#include "GameInstanceSubsystem/OnlineSessionSubsystem.h"
#include "GameInstanceSubsystem/MatchSessionSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Net/UnrealNetwork.h"
#include "Object/BackpackItemDefinition.h"
#include "Object/BackpackItemFragment_Ammo.h"
#include "Object/BackpackItemFragment_Mount.h"
#include "Object/BackpackItemFragment_Weapon.h"
#include "Object/BackpackItemInstance.h"
#include "PlayerState/GlobalPlayerState.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/GameStateBase.h"
#include "GameMode/LobbyGameMode.h"
#include "GameMode/PlayGameMode.h"
#include "Object/BackpackItemFragment_Attachment.h"
#include "Object/BackpackItemFragment_Throwable.h"
#include "PlayerController/GlobalPlayerController.h"
#include "Subsystem/LagCompensationSubsystem.h"
#include "DrawDebugHelpers.h"
#include "HAL/IConsoleManager.h"

static float GLagCompTestRewindSeconds = 0.f;
static FAutoConsoleVariableRef CVarLagCompTestRewindSeconds(
	TEXT("PUBG.LagComp.TestRewind"),
	GLagCompTestRewindSeconds,
	TEXT(">0 时用固定回退秒数替代 ping 计算，仅用于本地测试"),
	ECVF_Cheat);

void APlayerCharacter::FellOutOfWorld(const UDamageType& DmgType)
{
	if (ALobbyGameMode* LobbyMode = GetWorld() ? GetWorld()->GetAuthGameMode<ALobbyGameMode>() : nullptr)
	{
		LobbyMode->RespawnFromVoid(this);
		return;
	}
	Super::FellOutOfWorld(DmgType);
}

void APlayerCharacter::HandleHealthZero()
{
	if (!HasAuthority() || LifeState == ECharacterLifeState::Dead) return;

	if (LifeState == ECharacterLifeState::Downed)
	{
		EnterDead();
		return;
	}

	const bool bHasTeammate = HasLivingTeammate();

	if (bHasTeammate) EnterDowned();
	else EnterDead();
}

void APlayerCharacter::Multicast_PlayDownedMontage_Implementation()
{
	if (!DownedMontage || !GetMesh()) return;
	if (UAnimInstance* AnimInst = GetMesh()->GetAnimInstance())
	{
		AnimInst->Montage_Play(DownedMontage);
	}
}

void APlayerCharacter::OnRep_LifeState()
{
	if (LifeState == ECharacterLifeState::Downed)
	{
		if (CharacterAnimInstance && CharacterAnimLayerInstance_Downed)
		{
			CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Downed);
		}
	}
	else if (LifeState == ECharacterLifeState::Alive)
	{
		if (GetCapsuleComponent()) GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		if (GetCharacterMovement()) GetCharacterMovement()->SetMovementMode(MOVE_Walking);
		bIsClimbing = false;

		UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
		if (AnimInst) AnimInst->Montage_Stop(0.2f);

		if (CharacterAnimInstance)
		{
			if (CharacterAnimLayerInstance_Downed)
			{
				CharacterAnimInstance->UnlinkAnimClassLayers(CharacterAnimLayerInstance_Downed);
			}
			UpdateCharacterHeldSlotAnimLayer();
		}
	}
	else if (LifeState == ECharacterLifeState::Dead)
	{
		if (GetCapsuleComponent()) GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (GetCharacterMovement()) GetCharacterMovement()->DisableMovement();

		UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
		if (DeathMontage && AnimInst)
		{
			AnimInst->Montage_Play(DeathMontage);
			const float RagdollDelay = DeathMontage->GetPlayLength() * 0.7f;
			GetWorldTimerManager().SetTimer(RagdollTimerHandle, this, &APlayerCharacter::EnableRagdoll, RagdollDelay, false);
		}
		else
		{
			EnableRagdoll();
		}

		if (IsLocallyControlled())
		{
			if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
			{
				if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(PUBGGameplayTag::PUBG_UI_Stack_Menu))
				{
					TopWidget->DeactivateWidget();
				}
			}

			if (AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(GetController()))
			{
				PC->StartDeathCamSequence();
			}
		}
	}
}

void APlayerCharacter::EnterDowned()
{

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		FGameplayTagContainer HealTag(PUBGGameplayTag::PUBG_Ability_HealItem_Bandage);
		ASC->CancelAbilities(&HealTag);
	}
	SetHealing(false);

	LifeState = ECharacterLifeState::Downed;
	OnRep_LifeState();

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetDownedMaxHealthAttribute(), DownedHealthPool);
		ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetDownedHealthAttribute(), DownedHealthPool);
	}

	Multicast_PlayDownedMontage();

	const float BleedStartDelay = DownedMontage ? DownedMontage->GetPlayLength() : 0.1f;
	GetWorldTimerManager().SetTimer(BleedTimerHandle, this, &APlayerCharacter::BleedTick, 0.1f, true, BleedStartDelay);

	BroadcastKillFeed(EKillFeedType::Knock);
}

void APlayerCharacter::EnterDead()
{
	GetWorldTimerManager().ClearTimer(BleedTimerHandle);

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		FGameplayTagContainer HealTag(PUBGGameplayTag::PUBG_Ability_HealItem_Bandage);
		ASC->CancelAbilities(&HealTag);
	}
	SetHealing(false);

	LifeState = ECharacterLifeState::Dead;
	OnRep_LifeState();

	BroadcastKillFeed(EKillFeedType::Eliminate);

	FVector BoxLoc = GetActorLocation();
	if (GetCapsuleComponent())
	{
		BoxLoc.Z -= GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	}

	FActorSpawnParameters BoxSpawnParams;
	BoxSpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ADeathBox* Box = GetWorld() ? GetWorld()->SpawnActor<ADeathBox>(ADeathBox::StaticClass(), BoxLoc, FRotator::ZeroRotator, BoxSpawnParams) : nullptr;
	if (Box && DeathBoxMesh)
	{
		Box->SetBoxMesh(DeathBoxMesh);
	}

	if (Box)
	{
		if (APlayerState* PS = GetPlayerState())
		{
			if (UBackpackManagerComponent* Comp = PS->FindComponentByClass<UBackpackManagerComponent>())
			{
				Comp->MoveAllItemsToDeathBox(Box);
			}
		}
	}

	GetWorldTimerManager().SetTimer(CorpseHideTimerHandle, this, &APlayerCharacter::Multicast_HideCorpse, CorpseLingerDuration, false);
}

void APlayerCharacter::Multicast_HideCorpse_Implementation()
{
	if (LifeState != ECharacterLifeState::Dead) return;

	if (GetMesh())
	{
		GetMesh()->SetSimulatePhysics(false);
		GetMesh()->SetVisibility(false, true);
	}
	if (PersonHead)
	{
		PersonHead->SetCastShadow(false);
	}
	if (GetCapsuleComponent())
	{
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void APlayerCharacter::BleedTick()
{
	if (LifeState != ECharacterLifeState::Downed)
	{
		GetWorldTimerManager().ClearTimer(BleedTimerHandle);
		return;
	}

	if (bIsBeingRevived) return;

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;

	const float NewHealth = ASC->GetNumericAttribute(UCharacterAttributeSet::GetDownedHealthAttribute()) - BleedDamagePerSecond * 0.1f;
	ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetDownedHealthAttribute(), FMath::Max(0.f, NewHealth));

	if (NewHealth <= 0.f)
	{
		GetWorldTimerManager().ClearTimer(BleedTimerHandle);
		EnterDead();
	}
}

bool APlayerCharacter::HasLivingTeammate() const
{
	if (!GetWorld()) return false;

	for (TActorIterator<APlayerCharacter> It(GetWorld()); It; ++It)
	{
		APlayerCharacter* OtherChar = *It;
		if (!OtherChar || OtherChar == this || OtherChar->LifeState == ECharacterLifeState::Dead) continue;
		if (AreTeammates(this, OtherChar)) return true;
	}
	return false;
}

bool APlayerCharacter::AreTeammates(const APlayerCharacter* A, const APlayerCharacter* B)
{
	if (!A || !B || A == B) return false;

	const AGlobalPlayerState* PSA = A->GetPlayerState<AGlobalPlayerState>();
	const AGlobalPlayerState* PSB = B->GetPlayerState<AGlobalPlayerState>();

	if (!PSA || !PSB) return true;

	const FGenericTeamId TeamA = PSA->GetTeamId();
	const FGenericTeamId TeamB = PSB->GetTeamId();

	if (TeamA == FGenericTeamId::NoTeam && TeamB == FGenericTeamId::NoTeam) return true;

	return TeamA == TeamB;
}

APlayerCharacter* APlayerCharacter::FindDownedTeammateForRevive() const
{
	if (!GetWorld()) return nullptr;

	APlayerCharacter* Best = nullptr;
	float BestDist = ReviveMaxDistance;
	const FVector MyLoc = GetActorLocation();

	for (TActorIterator<APlayerCharacter> It(GetWorld()); It; ++It)
	{
		APlayerCharacter* Other = *It;
		if (!Other || Other == this) continue;
		if (Other->GetLifeState() != ECharacterLifeState::Downed) continue;
		if (!AreTeammates(this, Other)) continue;

		const float Dist = FVector::Dist(MyLoc, Other->GetActorLocation());
		if (Dist > BestDist) continue;

		BestDist = Dist;
		Best = Other;
	}
	return Best;
}

bool APlayerCharacter::TryStartRevive()
{
	if (LifeState != ECharacterLifeState::Alive) return false;

	APlayerCharacter* Target = FindDownedTeammateForRevive();
	if (!Target) return false;

	Server_StartRevive(Target);
	return true;
}

void APlayerCharacter::Server_StartRevive_Implementation(APlayerCharacter* Victim)
{
	if (!HasAuthority() || !Victim || Victim == this) return;
	if (LifeState != ECharacterLifeState::Alive) return;
	if (Victim->GetLifeState() != ECharacterLifeState::Downed) return;
	if (!AreTeammates(this, Victim)) return;
	if (FVector::Dist(GetActorLocation(), Victim->GetActorLocation()) > ReviveMaxDistance * 1.2f) return;

	CancelReviveInternal(true);

	RevivingTarget = Victim;
	ReviveElapsed = 0.f;

	Victim->bIsBeingRevived = true;
	Victim->ForceNetUpdate();

	Client_ShowReviveCountdown();

	Victim->Client_ShowReviveCountdown();

	GetWorldTimerManager().SetTimer(ReviveTimerHandle, this, &APlayerCharacter::ReviveTick, 0.1f, true, 0.f);

}

void APlayerCharacter::Server_CancelRevive_Implementation()
{
	if (!HasAuthority()) return;
	if (!RevivingTarget) return;
	CancelReviveInternal(true);
}

void APlayerCharacter::ReviveTick()
{
	if (!HasAuthority())
	{
		GetWorldTimerManager().ClearTimer(ReviveTimerHandle);
		return;
	}

	if (!RevivingTarget
		|| RevivingTarget->GetLifeState() != ECharacterLifeState::Downed
		|| LifeState != ECharacterLifeState::Alive
		|| FVector::Dist(GetActorLocation(), RevivingTarget->GetActorLocation()) > ReviveMaxDistance * 1.1f)
	{
		CancelReviveInternal(true);
		return;
	}

	ReviveElapsed += 0.1f;
	if (ReviveElapsed < ReviveDurationSeconds) return;

	APlayerCharacter* Victim = RevivingTarget;
	GetWorldTimerManager().ClearTimer(ReviveTimerHandle);
	RevivingTarget = nullptr;
	ReviveElapsed = 0.f;

	Client_StopReviveCountdown();

	if (Victim)
	{
		Victim->Client_StopReviveCountdown();
		Victim->ReviveSelf(ReviveHealthAfter);
		Victim->bIsBeingRevived = false;
		Victim->ForceNetUpdate();

	}
}

void APlayerCharacter::CancelReviveInternal(bool bNotifyVictim)
{
	GetWorldTimerManager().ClearTimer(ReviveTimerHandle);

	if (bNotifyVictim && RevivingTarget)
	{
		RevivingTarget->bIsBeingRevived = false;
		RevivingTarget->Client_StopReviveCountdown();
		RevivingTarget->ForceNetUpdate();
	}

	RevivingTarget = nullptr;
	ReviveElapsed = 0.f;

	Client_StopReviveCountdown();
}

void APlayerCharacter::Client_ShowReviveCountdown_Implementation()
{
	bIsReviving = true;

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_Countdown* Countdown = UISub->GetEmbeddedWidget<UActivatableWidget_Countdown>())
		{
			Countdown->StartCountdownWithDuration(ReviveDurationSeconds);
		}
	}
}

void APlayerCharacter::Client_StopReviveCountdown_Implementation()
{
	bIsReviving = false;

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UActivatableWidget_Countdown* Countdown = UISub->GetEmbeddedWidget<UActivatableWidget_Countdown>())
		{
			Countdown->ResetCountdown();
		}
	}
}

void APlayerCharacter::ReviveSelf(float ReviveHealthValue)
{
	if (!HasAuthority() || LifeState != ECharacterLifeState::Downed) return;

	GetWorldTimerManager().ClearTimer(BleedTimerHandle);
	bIsBeingRevived = false;

	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		const float MaxHP = ASC->GetNumericAttribute(UCharacterAttributeSet::GetMaxHealthAttribute());
		const float NewHP = FMath::Clamp(ReviveHealthValue, 0.f, MaxHP > 0.f ? MaxHP : ReviveHealthValue);

		ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetHealthAttribute(), NewHP);
		ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetDownedHealthAttribute(), 0.f);
	}

	LifeState = ECharacterLifeState::Alive;
	OnRep_LifeState();
	ForceNetUpdate();
}

void APlayerCharacter::OnRep_IsBeingRevived()
{
	if (bIsBeingRevived && IsLocallyControlled())
	{
	}
}

void APlayerCharacter::EnableRagdoll()
{
	if (!GetMesh()) return;

	if (UAnimInstance* AnimInst = GetMesh()->GetAnimInstance())
	{
		AnimInst->Montage_Stop(0.15f);
	}

	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
	GetMesh()->SetSimulatePhysics(true);
}

FVector APlayerCharacter::GetGrenadeStartLocation(const FVector& ThrowDir) const
{
	const FVector RightDir = FVector::CrossProduct(FVector::UpVector, ThrowDir).GetSafeNormal();
	const FVector Loc = GetActorLocation();

	return FVector(Loc.X, Loc.Y, SmoothGrenadeStartZ) + RightDir * 10.f;
}

void APlayerCharacter::BroadcastKillFeed(EKillFeedType FeedType)
{
	if (!HasAuthority()) return;
	AGlobalPlayerState* VictimPS = GetPlayerState<AGlobalPlayerState>();
	if (!VictimPS || !GetWorld() || !GetWorld()->GetGameState()) return;

	AGlobalPlayerState* KillerPS = Cast<AGlobalPlayerState>(LastKillerPS);

	const bool bNoKiller = (KillerPS == nullptr);
	if (bNoKiller)
	{
		KillerPS = VictimPS;
	}

	const AGlobalPlayerController* VictimPC = Cast<AGlobalPlayerController>(VictimPS->GetPlayerController());
	const bool bZombieDeath = VictimPC && VictimPC->IsZombieMode();
	const bool bZoneDeath = bNoKiller && !bZombieDeath;
	const FString KillerName = bZombieDeath ? NSLOCTEXT("PUBG", "Kill_Zombie", "丧尸").ToString() : KillerPS->GetPlayerName();
	const FString VictimName = VictimPS->GetPlayerName();

	const bool bKnock = (FeedType == EKillFeedType::Knock);
	const bool bFriendlyFire = !bZombieDeath && KillerPS != VictimPS
		&& KillerPS->GetTeamId() != FGenericTeamId::NoTeam
		&& KillerPS->GetTeamId() == VictimPS->GetTeamId();

	if (bFriendlyFire)
	{
		return;
	}

	VictimPS->Multicast_KillFeed(bZoneDeath ? FString() : KillerName, VictimName, FeedType, bZoneDeath);

	if (!bKnock && !bZombieDeath && KillerPS != VictimPS)
	{
		KillerPS->AddKillCount();
	}

	FString WeaponName;
	if (bZombieDeath)
	{
		WeaponName = NSLOCTEXT("PUBG", "Kill_Fist", "拳头").ToString();
	}
	else if (bNoKiller)
	{
		WeaponName = NSLOCTEXT("PUBG", "Kill_Zone", "毒圈").ToString();
	}
	else if (APlayerCharacter* KillerChar = Cast<APlayerCharacter>(KillerPS->GetPawn()))
	{
		WeaponName = KillerChar->GetCurrentWeaponName();
	}

	const FGenericTeamId KillerTeam = bZombieDeath ? FGenericTeamId::NoTeam : KillerPS->GetTeamId();

	for (APlayerState* PS : GetWorld()->GetGameState()->PlayerArray)
	{
		AGlobalPlayerState* GPS = Cast<AGlobalPlayerState>(PS);
		if (!GPS) continue;

		EKillMessageRole MsgRole;
		if (GPS == VictimPS && (bZombieDeath || bZoneDeath))
		{
			MsgRole = EKillMessageRole::Victim;
		}
		else if (GPS == KillerPS)
		{
			MsgRole = EKillMessageRole::Killer;
		}
		else if (GPS == VictimPS)
		{
			MsgRole = EKillMessageRole::Victim;
		}
		else if (KillerTeam != FGenericTeamId::NoTeam && GPS->GetTeamId() == KillerTeam)
		{
			MsgRole = EKillMessageRole::Teammate;
		}
		else
		{
			continue;
		}

		if (AGlobalPlayerController* PC = Cast<AGlobalPlayerController>(GPS->GetPlayerController()))
		{
			PC->Client_KillMessage(KillerName, VictimName, WeaponName, bKnock, bFriendlyFire, KillerPS->GetKillCount(), MsgRole, bZoneDeath);
		}
	}
}

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	PersonHead = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
	PersonHead->SetupAttachment(GetMesh());
	PersonHead->SetLeaderPoseComponent(GetMesh());
	PersonHead->SetCastShadow(true);
	PersonHead->bCastHiddenShadow = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetMesh(), TEXT("Socket_FirstPersonCamera"));
	FirstPersonCamera->bUsePawnControlRotation = true;

	ThirdPersonSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("ThirdPersonSpringArm"));
	ThirdPersonSpringArm->SetupAttachment(RootComponent);
	ThirdPersonSpringArm->bUsePawnControlRotation = true;

	ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ThirdPersonCamera"));
	ThirdPersonCamera->SetupAttachment(ThirdPersonSpringArm, USpringArmComponent::SocketName);

	Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("Sphere"));
	Sphere->SetupAttachment(GetCapsuleComponent());
	Sphere->InitSphereRadius(200.f);
	Sphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Sphere->SetCollisionObjectType(ECC_GameTraceChannel1);
	Sphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	Sphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	Sphere->SetGenerateOverlapEvents(true);

	MotionWarpingComp = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComp"));

	GrenadeLandingMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GrenadeLandingMarker"));
	GrenadeLandingMarker->SetupAttachment(RootComponent);
	GrenadeLandingMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GrenadeLandingMarker->SetHiddenInGame(true);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMeshFinder(TEXT("/Engine/BasicShapes/Cylinder"));
	if (CylinderMeshFinder.Succeeded())
	{
		TrajectoryMesh = CylinderMeshFinder.Object;
		GrenadeLandingMarker->SetStaticMesh(CylinderMeshFinder.Object);
		GrenadeLandingMarker->SetWorldScale3D(FVector(0.3f, 0.3f, 0.02f));
	}

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->NavAgentProps.bCanCrouch = true;

	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> DefaultBloodFXFinder(TEXT("/Game/MyPUBG/Assets/Effects/Niagara/System/Hit/NS_HitDirt"));
	if (DefaultBloodFXFinder.Succeeded())
	{
		BloodImpactFX = DefaultBloodFXFinder.Object;
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> DefaultBloodMatFinder(TEXT("/Game/MyPUBG/Assets/Effects/Niagara/Material/Hit/M_BloodMist"));
	if (DefaultBloodMatFinder.Succeeded())
	{
		BloodOverrideMaterial = DefaultBloodMatFinder.Object;
	}

	LastSentControllerYaw = 0.f;
	LastSentControllerPitch = 0.f;
	TargetArmLength = 300.f;
	bIsReloading = false;
	bIsAiming = false;
	bIsTogglingFireMode = false;
	bIsSwitchingWeapon = false;
	PendingHeldSlotProcessing = false;
	ConsecutiveShots = 0;
	TargetRecoilPitch = 0.f;
	TargetRecoilYaw = 0.f;
	AccumulatedRecoilPitch = 0.f;
	AccumulatedRecoilYaw = 0.f;
	LastFireTimeForRecoil = -100.f;
	bWantsToSprint = false;
	bIsInterpolatingWeapon = false;
	InterpAlpha = 0.f;
	bAttachToHandWhenNotifyFires = true;
	bIsHoldingFire = false;
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(WeaponVisualSanitizeTimerHandle, this, &APlayerCharacter::SanitizeWeaponVisuals, 0.4f, true);

	UClass* InitialWeapon = InitialWeaponClass.LoadSynchronous();
	if (HasAuthority() && UGameplayStatics::GetCurrentLevelName(this) == TEXT("Test") && InitialWeapon)
	{
		APlayerState* PS = GetPlayerState();
		UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
		if (Comp)
		{
			Comp->GiveInitialWeapon(InitialWeapon);
			CurrentHeldWeaponInstance = Comp->GetWeaponSlotItem(0);
			if (CurrentHeldWeaponInstance)
			{
				UBackpackItemFragment_Weapon* InitialWeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
				if (InitialWeaponFrag && InitialWeaponFrag->SupportedFireModes.Contains(EWeaponFireMode::FullAuto))
				{
					bool bFoundFireMode = false;
					for (FItemAttribute& Attr : CurrentHeldWeaponInstance->ItemAttributes)
					{
						if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentFireMode)
						{
							Attr.Value = static_cast<float>(EWeaponFireMode::FullAuto);
							bFoundFireMode = true;
							break;
						}
					}
					if (!bFoundFireMode)
					{
						FItemAttribute FireModeAttr;
						FireModeAttr.Tag = PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentFireMode;
						FireModeAttr.Value = static_cast<float>(EWeaponFireMode::FullAuto);
						CurrentHeldWeaponInstance->ItemAttributes.Add(FireModeAttr);
					}
					if (Comp->WeaponSlots.Entries.IsValidIndex(0))
					{
						Comp->WeaponSlots.MarkItemDirty(Comp->WeaponSlots.Entries[0]);
					}
					Comp->OnInventoryChanged.Broadcast();
				}

				CharacterHeldSlot = ECharacterHeldSlot::Primary1;
				RefreshWeaponVisuals();
				UpdateCharacterHeldSlotAnimLayer();
				OnWeaponSlotChanged.Broadcast();
			}
		}
	}

	ULocalizationLibrary::ApplySavedLanguage();

	CharacterAnimInstance = Cast<UCharacterAnimInstance>(GetMesh()->GetAnimInstance());
	FirstPersonCamera->SetActive(false);
	ThirdPersonCamera->SetActive(true);
	PersonHead->SetOwnerNoSee(false);

	if (UCharacterMovementComponent* CMC = GetCharacterMovement())
	{
		CMC->MaxAcceleration = 2048.f;
		CMC->BrakingDecelerationWalking = 2048.f;
		CMC->GroundFriction = 8.f;
		CMC->RotationRate = FRotator(0.f, 540.f, 0.f);
		CMC->JumpZVelocity = 420.f;
		CMC->AirControl = 0.2f;
	}

	ApplyCharacterGait();
	UpdateCharacterHeldSlotAnimLayer();
	DefaultFPPCameraRelativeLoc = FirstPersonCamera->GetRelativeLocation();
	ApplyCameraState();

	if (GetCapsuleComponent())
	{
		GetCapsuleComponent()->TransformUpdated.AddLambda([this](USceneComponent*, EUpdateTransformFlags UpdateFlags, ETeleportType Teleport)
		{
			const float YawNow = GetActorRotation().Yaw;
			if (bTurnInPlaceExpectRot)
			{
				bTurnInPlaceExpectRot = false;
				TurnInPlaceExpectedYaw = YawNow;
				return;
			}
			const float Drift = FRotator::NormalizeAxis(YawNow - TurnInPlaceExpectedYaw);
			if (bTurnInPlaceActive && FMath::Abs(Drift) > 0.01f)
			{
				FRotator Restore = GetActorRotation();
				Restore.Yaw = TurnInPlaceExpectedYaw;
				bTurnInPlaceExpectRot = true;
				SetActorRotation(Restore);
			}
		});
	}

	if (Sphere)
	{
		Sphere->OnComponentBeginOverlap.AddDynamic(this, &APlayerCharacter::OnSphereBeginOverlap);
		Sphere->OnComponentEndOverlap.AddDynamic(this, &APlayerCharacter::OnSphereEndOverlap);
	}

	if (APlayerState* PS = GetPlayerState())
	{
		if (UBackpackManagerComponent* Comp = PS->FindComponentByClass<UBackpackManagerComponent>())
		{
			Comp->OnInventoryChanged.RemoveDynamic(this, &APlayerCharacter::OnInventoryChangedHandler);
			Comp->OnInventoryChanged.AddDynamic(this, &APlayerCharacter::OnInventoryChangedHandler);
			Comp->OnWeaponAttachmentsChanged.RemoveDynamic(this, &APlayerCharacter::OnWeaponAttachmentsChangedHandler);
			Comp->OnWeaponAttachmentsChanged.AddDynamic(this, &APlayerCharacter::OnWeaponAttachmentsChangedHandler);
			RefreshEquipmentVisuals();
		}
	}

	BaseBoomZ = ThirdPersonSpringArm->GetRelativeLocation().Z;
	SmoothGrenadeStartZ = GetActorLocation().Z + GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * 0.667f;

	if (IsLocallyControlled())
	{
		UCommonUserWidget_NameEntry::ShowIfNeeded(Cast<APlayerController>(GetController()));
	}
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	InventoryVisualCheckTimer += DeltaTime;
	if (InventoryVisualCheckTimer >= 0.2f)
	{
		InventoryVisualCheckTimer = 0.f;
		if (APlayerState* PS = GetPlayerState())
		{
			if (UBackpackManagerComponent* Comp = PS->FindComponentByClass<UBackpackManagerComponent>())
			{
				if (Comp->GetInventoryVersion() != LastSeenInventoryVersion)
				{
					LastSeenInventoryVersion = Comp->GetInventoryVersion();
					RefreshEquipmentVisuals();
					RefreshWeaponVisuals();
				}
			}
		}
	}

	if (UCharacterMovementComponent* CMC = GetCharacterMovement())
	{
		if (CMC->IsFalling())
		{
			MaxFallSpeed = FMath::Max(MaxFallSpeed, -GetVelocity().Z);
		}
	}

	if (IsLocallyControlled())
	{
		if (bAutoMoveEnabled && LifeState == ECharacterLifeState::Alive)
		{
			const FRotator YawRotation(0.f, GetControlRotation().Yaw, 0.f);
			AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), 1.f);
		}

		ControllerRotator_Yaw = GetControlRotation().Yaw;
		ControllerRotator_Pitch = GetControlRotation().Pitch;
		if (FMath::Abs(ControllerRotator_Yaw - LastSentControllerYaw) > 0.5f || FMath::Abs(ControllerRotator_Pitch - LastSentControllerPitch) > 0.5f)
		{
			Server_SetControllerRotator(ControllerRotator_Yaw, ControllerRotator_Pitch);
			LastSentControllerYaw = ControllerRotator_Yaw;
			LastSentControllerPitch = ControllerRotator_Pitch;
		}

		if (FMath::Abs(TargetRecoilPitch) > 0.01f || FMath::Abs(TargetRecoilYaw) > 0.01f)
		{
			float ConsumePitch = FMath::FInterpTo(0.f, TargetRecoilPitch, DeltaTime, 30.f);
			float ConsumeYaw = FMath::FInterpTo(0.f, TargetRecoilYaw, DeltaTime, 30.f);
			AddControllerPitchInput(-ConsumePitch);
			AddControllerYawInput(ConsumeYaw);
			TargetRecoilPitch -= ConsumePitch;
			TargetRecoilYaw -= ConsumeYaw;
			AccumulatedRecoilPitch += ConsumePitch * CachedRecoilRecoveryRatio;
			AccumulatedRecoilYaw += ConsumeYaw * CachedRecoilRecoveryRatio;
		}

		ADSAlignAlpha = FMath::FInterpTo(ADSAlignAlpha, bIsADS ? 1.f : 0.f, DeltaTime, ADSAlignInterpSpeed);
		if (ADSAlignAlpha > 0.001f || !AppliedADSMeshDelta.IsIdentity(0.001f))
		{
			USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp();
			bool bApplied = false;
			if (WeaponMesh && GetMesh())
			{
				FName SocketToUse = AimCameraSocketName;
				if (CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->GetItemAttachment(EAttachmentSlot::Scope))
				{
					SocketToUse = ScopeAimCameraSocketName;
				}
				if (!WeaponMesh->DoesSocketExist(SocketToUse)) SocketToUse = AimCameraSocketName;
				if (WeaponMesh->DoesSocketExist(SocketToUse))
				{

					const FTransform SocketCur = WeaponMesh->GetSocketTransform(SocketToUse);
					FRotator FullDeltaRot = (GetControlRotation().Quaternion() * SocketCur.GetRotation().Inverse() * AppliedADSMeshDelta).Rotator();
					FullDeltaRot.Pitch = 0.f;
					FullDeltaRot.Roll = 0.f;
					const FQuat FullDelta = FullDeltaRot.Quaternion();
					const FQuat TargetDelta = FQuat::Slerp(FQuat::Identity, FullDelta, ADSAlignAlpha);
					const FQuat StepDelta = TargetDelta * AppliedADSMeshDelta.Inverse();
					if (!StepDelta.IsIdentity(0.0001f))
					{

						GetMesh()->SetWorldRotation(StepDelta * GetMesh()->GetComponentQuat());
						AppliedADSMeshDelta = TargetDelta;
					}
					bApplied = true;
				}
			}
			if (!bApplied && GetMesh())
			{

				const FQuat TargetDelta = FQuat::Slerp(AppliedADSMeshDelta, FQuat::Identity, FMath::Clamp(DeltaTime * ADSAlignInterpSpeed, 0.f, 1.f));
				const FQuat StepDelta = TargetDelta * AppliedADSMeshDelta.Inverse();
				if (!StepDelta.IsIdentity(0.0001f))
				{
					GetMesh()->SetWorldRotation(StepDelta * GetMesh()->GetComponentQuat());
					AppliedADSMeshDelta = TargetDelta;
				}
				else
				{
					AppliedADSMeshDelta = FQuat::Identity;
				}
			}
		}

		if (bWantsToSprint && CharacterGait != ECharacterGait::Sprint && CharacterGait != ECharacterGait::Walk)
		{
			float Now = GetWorld()->GetTimeSeconds();
			bool bIsFiring = GetWorldTimerManager().IsTimerActive(FireTimerHandle) || (Now - LastFireTimeForSpread < 0.2f);
			bool bCanSprint = !bIsFiring && (!CharacterAnimInstance || CharacterAnimInstance->GetCharacterDirection() == ECharacterDirection::Forward);
			if (bCanSprint)
			{
				CharacterGait = ECharacterGait::Sprint;
				Server_SetCharacterGait(CharacterGait);
				ApplyCharacterGait();
			}
		}
		else if (CharacterGait == ECharacterGait::Sprint)
		{
			const float Now = GetWorld()->GetTimeSeconds();
			const bool bIsFiring = GetWorldTimerManager().IsTimerActive(FireTimerHandle) || (Now - LastFireTimeForSpread < 0.2f);
			const ECharacterDirection Dir = CharacterAnimInstance ? CharacterAnimInstance->GetCharacterDirection() : ECharacterDirection::Forward;
			if (!bWantsToSprint || bIsFiring || Dir != ECharacterDirection::Forward)
			{
				CharacterGait = ECharacterGait::Jog;
				Server_SetCharacterGait(CharacterGait);
				ApplyCharacterGait();
			}
		}
	}

	if (HasAuthority() || IsLocallyControlled())
	{
		if (!bIsClimbing && GetVelocity().Size() > 0.f)
		{
			FRotator TargetRotation = GetControlRotation();
			TargetRotation.Pitch = 0.f;
			TargetRotation.Roll = 0.f;
			SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRotation, DeltaTime, 15.f));
		}
	}

	if (IsLocallyControlled() && CharacterAnimInstance)
	{
		const float TurnYawDelta = CharacterAnimInstance->GetTurnYawCurveDeltaValue();

		if (!FMath::IsNearlyZero(TurnYawDelta) && GetVelocity().SizeSquared() < 25.f)
		{
			if (!bTurnInPlaceActive)
			{
				bTurnInPlaceActive = true;
				TurnInPlaceExpectedYaw = GetActorRotation().Yaw;
			}
			TurnInPlaceIdleTime = 0.f;

			FRotator TargetRotation = GetActorRotation();
			TargetRotation.Yaw = FRotator::NormalizeAxis(TargetRotation.Yaw - TurnYawDelta);
			bTurnInPlaceExpectRot = true;
			SetActorRotation(TargetRotation);
		}
		else if (bTurnInPlaceActive)
		{
			TurnInPlaceIdleTime += DeltaTime;
			if (TurnInPlaceIdleTime > 0.25f)
			{
				bTurnInPlaceActive = false;
			}
		}
	}
	else if (HasAuthority() && !bIsClimbing && GetCharacterMovement() && GetCharacterMovement()->IsMovingOnGround()
		&& GetVelocity().SizeSquared() < 25.f)
	{
		const float YawDiff = FRotator::NormalizeAxis(ControllerRotator_Yaw - GetActorRotation().Yaw);
		if (FMath::Abs(YawDiff) > TurnInPlaceServerThreshold)
		{
			const float MaxStep = TurnInPlaceServerSpeed * DeltaTime;
			FRotator NewRotation = GetActorRotation();
			NewRotation.Yaw = FRotator::NormalizeAxis(NewRotation.Yaw + FMath::Clamp(YawDiff, -MaxStep, MaxStep));
			SetActorRotation(NewRotation);
		}
	}

	if (IsLocallyControlled())
	{
		const FVector RelTarget = (FirstPersonCamera->GetAttachParent() != GetMesh()) ? FVector::ZeroVector : DefaultFPPCameraRelativeLoc;
		if (!FirstPersonCamera->GetRelativeLocation().Equals(RelTarget, 0.1f))
		{
			const FVector NewRelLoc = FMath::VInterpTo(FirstPersonCamera->GetRelativeLocation(), RelTarget, DeltaTime, ADSCameraInterpSpeed);
			FirstPersonCamera->SetRelativeLocation(NewRelLoc);
			if (NewRelLoc.Equals(RelTarget, 0.1f)) FirstPersonCamera->SetRelativeLocation(RelTarget);
		}

		UCameraComponent* ActiveCam = FirstPersonCamera->IsActive() ? (UCameraComponent*)FirstPersonCamera.Get() : (UCameraComponent*)ThirdPersonCamera.Get();
    	ActiveCam->SetFieldOfView(FMath::FInterpTo(ActiveCam->FieldOfView, TargetFOV, DeltaTime, FOVInterpSpeed));

		CurrentLeanOffset = FMath::FInterpTo(CurrentLeanOffset, CurrentLeanDirection * LeanOffsetDistance, DeltaTime, LeanInterpSpeed);

		if (ThirdPersonSpringArm)
		{
			FVector DesiredSocketOffset = TargetSocketOffset;
			DesiredSocketOffset.Y += CurrentLeanOffset;

			bool bNeedsInterp = !FMath::IsNearlyEqual(ThirdPersonSpringArm->TargetArmLength, TargetArmLength, 0.1f) || !ThirdPersonSpringArm->SocketOffset.Equals(DesiredSocketOffset, 0.1f);
			if (bNeedsInterp)
			{
				ThirdPersonSpringArm->TargetArmLength = FMath::FInterpTo(ThirdPersonSpringArm->TargetArmLength, TargetArmLength, DeltaTime, CameraInterpSpeed);
				ThirdPersonSpringArm->SocketOffset = FMath::VInterpTo(ThirdPersonSpringArm->SocketOffset, DesiredSocketOffset, DeltaTime, CameraInterpSpeed);
			}
			else
			{
				ThirdPersonSpringArm->TargetArmLength = TargetArmLength;
				ThirdPersonSpringArm->SocketOffset = DesiredSocketOffset;
			}
		}
	}

	if (CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->Definition)
	{
		UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
		if (WeaponFrag)
		{
			float Now = GetWorld()->GetTimeSeconds();

			if (Now - LastFireTimeForSpread > WeaponFrag->SpreadSettings.SpreadRecoveryDelay)
			{
				CurrentRecoilSpread = FMath::FInterpTo(CurrentRecoilSpread, 0.f, DeltaTime, WeaponFrag->SpreadSettings.SpreadRecoverySpeed);
			}

			if (Now - LastFireTimeForRecoil > WeaponFrag->RecoilSettings.RecoilRecoveryDelay)
			{
				if (IsLocallyControlled() && (FMath::Abs(AccumulatedRecoilPitch) > 0.01f || FMath::Abs(AccumulatedRecoilYaw) > 0.01f))
				{
					const float Step = WeaponFrag->RecoilSettings.RecoilRecoverySpeed * DeltaTime;
					const float BackPitch = FMath::Min(Step, AccumulatedRecoilPitch);
					const float BackYaw = FMath::Min(Step, FMath::Abs(AccumulatedRecoilYaw));

					AddControllerPitchInput(BackPitch);
					AddControllerYawInput(-FMath::Sign(AccumulatedRecoilYaw) * BackYaw);

					AccumulatedRecoilPitch -= BackPitch;
					AccumulatedRecoilYaw -= FMath::Sign(AccumulatedRecoilYaw) * BackYaw;
				}
			}
		}
	}

	if (bIsInterpolatingWeapon)
	{
		USkeletalMeshComponent* WeaponMesh = InterpWeaponMesh ? InterpWeaponMesh.Get() : GetHeldWeaponComp();
		if (WeaponMesh && GetMesh())
		{
			FVector TargetLoc = GetMesh()->GetSocketLocation(InterpTargetSocket);
			FRotator TargetRot = GetMesh()->GetSocketRotation(InterpTargetSocket);

			InterpAlpha = FMath::Min(1.f, InterpAlpha + DeltaTime / 0.15f);
			float SmoothAlpha = FMath::InterpEaseOut(0.f, 1.f, InterpAlpha, 2.f);

			FVector NewLoc = FMath::Lerp(InterpStartLoc, TargetLoc, SmoothAlpha);
			FQuat NewQuat = FQuat::Slerp(InterpStartRot.Quaternion(), TargetRot.Quaternion(), SmoothAlpha);
			WeaponMesh->SetWorldLocationAndRotation(NewLoc, NewQuat.Rotator());

			if (InterpAlpha >= 1.f)
			{
				WeaponMesh->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, InterpTargetSocket);
				bIsInterpolatingWeapon = false;
				InterpWeaponMesh = nullptr;
				RefreshWeaponVisuals();
			}
		}
		else
		{
			bIsInterpolatingWeapon = false;
			InterpWeaponMesh = nullptr;
		}
	}

	if (IsLocallyControlled() && bIsCookingGrenade)
	{
		UpdateGrenadeTrajectory();
	}

	if (!FMath::IsNearlyZero(BoomZCompensation, 0.01f))
	{
		BoomZCompensation = FMath::FInterpTo(BoomZCompensation, 0.f, DeltaTime, CrouchCamInterpSpeed);
	}
	ThirdPersonSpringArm->SetRelativeLocation(FVector(0.f, 0.f, BaseBoomZ + BoomZCompensation));

	const float GrenadeRatio = (ThrowMode == EThrowMode::Overhand) ? 0.667f : 0.25f;
	const float GrenadeTargetZ = GetActorLocation().Z + GetCapsuleComponent()->GetScaledCapsuleHalfHeight() * GrenadeRatio;
	SmoothGrenadeStartZ = FMath::FInterpTo(SmoothGrenadeStartZ, GrenadeTargetZ, DeltaTime, 3.f);
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(IA_Crouch, ETriggerEvent::Started, this, &APlayerCharacter::OnCrouch);
		EnhancedInputComponent->BindAction(IA_Crouch, ETriggerEvent::Completed, this, &APlayerCharacter::OnCrouchCompleted);
		EnhancedInputComponent->BindAction(IA_Jump, ETriggerEvent::Started, this, &APlayerCharacter::OnJump);
		EnhancedInputComponent->BindAction(IA_Look, ETriggerEvent::Triggered, this, &APlayerCharacter::OnLook);
		EnhancedInputComponent->BindAction(IA_Move, ETriggerEvent::Triggered, this, &APlayerCharacter::OnMove);
		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Started, this, &APlayerCharacter::OnSprint);
		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Triggered, this, &APlayerCharacter::OnSprint);
		EnhancedInputComponent->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &APlayerCharacter::OnSprint);
		EnhancedInputComponent->BindAction(IA_SwitchHeld, ETriggerEvent::Started, this, &APlayerCharacter::OnSwitchHeld);
		EnhancedInputComponent->BindAction(IA_TogglePerspective, ETriggerEvent::Started, this, &APlayerCharacter::OnTogglePerspective);
		EnhancedInputComponent->BindAction(IA_ToggleBackpack, ETriggerEvent::Started, this, &APlayerCharacter::OnToggleBackpack);
		EnhancedInputComponent->BindAction(IA_Walk, ETriggerEvent::Started, this, &APlayerCharacter::OnWalk);
		EnhancedInputComponent->BindAction(IA_Walk, ETriggerEvent::Completed, this, &APlayerCharacter::OnWalk);
		EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Started, this, &APlayerCharacter::OnFire);
		EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Triggered, this, &APlayerCharacter::OnFire);
		EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Completed, this, &APlayerCharacter::OnFire);
		EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Canceled, this, &APlayerCharacter::OnFire);
		EnhancedInputComponent->BindAction(IA_Aim, ETriggerEvent::Started, this, &APlayerCharacter::OnAim);
		EnhancedInputComponent->BindAction(IA_Aim, ETriggerEvent::Completed, this, &APlayerCharacter::OnAim);
		EnhancedInputComponent->BindAction(IA_Reload, ETriggerEvent::Started, this, &APlayerCharacter::OnReload);
		EnhancedInputComponent->BindAction(IA_Holster, ETriggerEvent::Started, this, &APlayerCharacter::OnHolster);
		EnhancedInputComponent->BindAction(IA_ToggleFireMode, ETriggerEvent::Started, this, &APlayerCharacter::OnToggleFireMode);
		EnhancedInputComponent->BindAction(IA_Lean, ETriggerEvent::Started, this, &APlayerCharacter::OnLean);
		EnhancedInputComponent->BindAction(IA_Lean, ETriggerEvent::Triggered, this, &APlayerCharacter::OnLean);
		EnhancedInputComponent->BindAction(IA_Lean, ETriggerEvent::Completed, this, &APlayerCharacter::OnLean);
		EnhancedInputComponent->BindAction(IA_Pickup, ETriggerEvent::Started, this, &APlayerCharacter::OnPickup);
		EnhancedInputComponent->BindAction(IA_MapMarker, ETriggerEvent::Started, this, &APlayerCharacter::OnMapMarker);
		EnhancedInputComponent->BindAction(IA_ToggleMap, ETriggerEvent::Started, this, &APlayerCharacter::OnToggleMap);
		if (IA_Back) IA_Back->bTriggerWhenPaused = false;
		EnhancedInputComponent->BindAction(IA_Back, ETriggerEvent::Started, this, &APlayerCharacter::OnToggleSystemMenu);
		EnhancedInputComponent->BindAction(IA_ToggleLobbyMenu, ETriggerEvent::Started, this, &APlayerCharacter::OnToggleLobbyMenu);
		EnhancedInputComponent->BindAction(IA_AutoMove, ETriggerEvent::Started, this, &APlayerCharacter::OnAutoMove);
		EnhancedInputComponent->BindAction(IA_Punch, ETriggerEvent::Started, this, &APlayerCharacter::OnPunch);
		EnhancedInputComponent->BindAction(IA_UseHeal, ETriggerEvent::Started, this, &APlayerCharacter::OnUseHeal);
	}
}

UAbilitySystemComponent* APlayerCharacter::GetAbilitySystemComponent() const
{
	if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>()) return PS->GetAbilitySystemComponent();
	return nullptr;
}

bool APlayerCharacter::ShouldShowCrosshairBars() const
{
	if (bIsADS) return false;
	if (CharacterGait == ECharacterGait::Sprint) return false;
	if (bIsHealing) return false;
	if (bIsReviving) return false;
	if (!IsHoldingFireArm()) return false;
	return true;
}

bool APlayerCharacter::ShouldShowCrosshairCenter() const
{
	if (bIsADS) return false;
	if (CharacterGait == ECharacterGait::Sprint) return false;
	if (bIsHealing) return false;
	if (bIsReviving) return false;
	return true;
}

void APlayerCharacter::AnimNotify_ReloadMagOut()
{
	if (!bIsReloading || bReloadMagOut) return;
	bReloadMagOut = true;
	ReloadingMagSlotIndex = GetCurrentWeaponSlotIndex();

	GetWorldTimerManager().ClearTimer(AttachmentRefreshTimer);
	RefreshAttachmentsOnly();

	UStaticMesh* MagMesh = GetHeldMagazineMesh();
	USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp();

	if (GetHeldCurrentAmmo() <= 0)
	{
		if (MagMesh && WeaponMesh)
		{
			const FVector Loc = WeaponMesh->GetSocketLocation(TEXT("Gun_Mag_Socket"));
			const FRotator Rot = WeaponMesh->GetSocketRotation(TEXT("Gun_Mag_Socket"));

			UStaticMeshComponent* DroppedMag = NewObject<UStaticMeshComponent>(this);
			DroppedMag->RegisterComponent();
			DroppedMag->SetStaticMesh(MagMesh);
			DroppedMag->SetWorldLocationAndRotation(Loc, Rot);
			DroppedMag->SetCollisionEnabled(ECollisionEnabled::PhysicsOnly);
			DroppedMag->SetSimulatePhysics(true);
			DroppedMag->AddImpulse(GetActorForwardVector() * 120.f + FVector::UpVector * 60.f);

			FTimerHandle DropTimer;
			TWeakObjectPtr<UStaticMeshComponent> WeakDropped = DroppedMag;
			GetWorldTimerManager().SetTimer(DropTimer, FTimerDelegate::CreateLambda([WeakDropped]()
			{
				if (WeakDropped.IsValid()) WeakDropped->DestroyComponent();
			}), 10.f, false);
		}
	}
	else
	{
		SpawnHandMagMesh(MagMesh);
	}
}

void APlayerCharacter::AnimNotify_ReloadMagIn()
{
	if (!bReloadMagOut) return;
	if (HandMagMeshComp != nullptr)
	{
		HandMagMeshComp->DestroyComponent();
		HandMagMeshComp = nullptr;
	}
	bReloadMagOut = false;
	ReloadingMagSlotIndex = -1;
	RefreshAttachmentsOnly();
}
void APlayerCharacter::AnimNotify_ReloadMagGrab()
{
	if (!bReloadMagOut || HandMagMeshComp != nullptr) return;
	SpawnHandMagMesh(GetHeldMagazineMesh());
}

float APlayerCharacter::GetCrosshairSpreadDegrees() const
{
	if (!CurrentHeldWeaponInstance || !CurrentHeldWeaponInstance->Definition) return 0.f;
	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag) return 0.f;
	float Spread = WeaponFrag->SpreadSettings.BaseSpreadAngle;
	if (CharacterStance == ECharacterStance::Crouch) Spread *= WeaponFrag->SpreadSettings.CrouchMultiplier;
	if (GetCharacterMovement()->IsFalling()) Spread *= WeaponFrag->SpreadSettings.AirMultiplier;
	else if (GetVelocity().Size() > 10.f)
	{
		if (CharacterGait == ECharacterGait::Walk) Spread *= WeaponFrag->SpreadSettings.WalkMultiplier;
		else Spread *= WeaponFrag->SpreadSettings.MoveMultiplier;
	}
	if (bIsAiming) Spread *= WeaponFrag->SpreadSettings.ADSSpreadMultiplier;
	Spread += CurrentRecoilSpread;
	return FMath::Min(Spread, WeaponFrag->SpreadSettings.MaxSpreadAngle);
}

void APlayerCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APlayerCharacter, CharacterGait)
	DOREPLIFETIME(APlayerCharacter, bIsAiming)
	DOREPLIFETIME(APlayerCharacter, CharacterStance)
	DOREPLIFETIME(APlayerCharacter, CharacterHeldSlot)
	DOREPLIFETIME(APlayerCharacter, ControllerRotator_Yaw)
	DOREPLIFETIME(APlayerCharacter, ControllerRotator_Pitch)
	DOREPLIFETIME(APlayerCharacter, CurrentLeanDirection);
	DOREPLIFETIME(APlayerCharacter, ClimbWarpTarget);
	DOREPLIFETIME(APlayerCharacter, ClimbTopTarget);
	DOREPLIFETIME(APlayerCharacter, bIsClimbing);
	DOREPLIFETIME(APlayerCharacter, bIsPunching);
	DOREPLIFETIME(APlayerCharacter, bIsHealing);
	DOREPLIFETIME(APlayerCharacter, ThrowMode);
	DOREPLIFETIME(APlayerCharacter, LifeState);
	DOREPLIFETIME(APlayerCharacter, bIsBeingRevived);
	DOREPLIFETIME(APlayerCharacter, LastKillerPS);
	DOREPLIFETIME(APlayerCharacter, SuppressHeldWeaponFollowUntil);
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (HasAuthority()) Server_InitASC();
}

void APlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	Client_InitASC();
	if (APlayerState* PS = GetPlayerState())
	{
		if (UBackpackManagerComponent* Comp = PS->FindComponentByClass<UBackpackManagerComponent>())
		{
			Comp->OnInventoryChanged.RemoveDynamic(this, &APlayerCharacter::OnInventoryChangedHandler);
			Comp->OnInventoryChanged.AddDynamic(this, &APlayerCharacter::OnInventoryChangedHandler);
			Comp->OnWeaponAttachmentsChanged.RemoveDynamic(this, &APlayerCharacter::OnWeaponAttachmentsChangedHandler);
			Comp->OnWeaponAttachmentsChanged.AddDynamic(this, &APlayerCharacter::OnWeaponAttachmentsChangedHandler);
			RefreshEquipmentVisuals();
			RefreshWeaponVisuals();
		}
	}
}

void APlayerCharacter::OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);

	BoomZCompensation += ScaledHalfHeightAdjust;
}

void APlayerCharacter::OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);

	BoomZCompensation -= ScaledHalfHeightAdjust;
}

void APlayerCharacter::Server_InitASC()
{
	if (UCharacterAbilitySystemComponent* CharacterAbilitySystemComponent = Cast<UCharacterAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		CharacterAbilitySystemComponent->InitAbilityActorInfo(GetPlayerState(), this);
		CharacterAbilitySystemComponent->ApplyEffects();
		CharacterAbilitySystemComponent->ApplyAbilities();
	}
}

void APlayerCharacter::Client_InitASC()
{

	if (GetLocalRole() != ROLE_AutonomousProxy) return;

	if (UCharacterAbilitySystemComponent* CharacterAbilitySystemComponent = Cast<UCharacterAbilitySystemComponent>(GetAbilitySystemComponent()))
	{
		CharacterAbilitySystemComponent->InitAbilityActorInfo(GetPlayerState(), this);

		CharacterAbilitySystemComponent->ApplyAbilities();
	}
}

void APlayerCharacter::RefreshEquipmentVisuals()
{
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp || !GetMesh()) return;

	for (int32 i = 0; i <= static_cast<int32>(EEquipmentSlot::Mask); ++i)
	{
		EEquipmentSlot SlotType = static_cast<EEquipmentSlot>(i);
		UBackpackItemInstance* EquipItem = Comp->GetEquipmentItem(SlotType);
		bool bHasMesh = EquippedMeshComponents.Contains(SlotType) && IsValid(EquippedMeshComponents[SlotType]);

		if (!EquipItem)
		{
			if (bHasMesh)
			{
				EquippedMeshComponents[SlotType]->DestroyComponent();
				EquippedMeshComponents.Remove(SlotType);
			}
			continue;
		}
		if (EquipItem && EquipItem->Definition)
		{
			UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(EquipItem->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
			if (!MountFrag || !MountFrag->EquipmentMesh)
			{
				if (bHasMesh)
				{
					EquippedMeshComponents[SlotType]->DestroyComponent();
					EquippedMeshComponents.Remove(SlotType);
				}
				continue;
			}
			if (bHasMesh && EquippedMeshComponents[SlotType]->GetSkeletalMeshAsset() == MountFrag->EquipmentMesh) continue;
			if (bHasMesh)
			{
				EquippedMeshComponents[SlotType]->DestroyComponent();
				EquippedMeshComponents.Remove(SlotType);
			}
			USkeletalMeshComponent* NewMeshComp = NewObject<USkeletalMeshComponent>(this);
			if (NewMeshComp)
			{
				NewMeshComp->RegisterComponent();
				NewMeshComp->SetSkeletalMesh(MountFrag->EquipmentMesh);
				NewMeshComp->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, MountFrag->AttachSocketName);
				NewMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				EquippedMeshComponents.Add(SlotType, NewMeshComp);
			}
		}
	}
}

void APlayerCharacter::RefreshWeaponVisuals()
{
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp || !GetMesh()) return;

	if (IsHoldingFireArm())
	{
		const int32 HeldIdx = GetCurrentWeaponSlotIndex();
		if (HeldIdx != -1 && Comp->GetWeaponSlotItem(HeldIdx))
		{
			CurrentHeldWeaponInstance = Comp->GetWeaponSlotItem(HeldIdx);
		}
	}

	if (!bIsInterpolatingWeapon)
	{
		if (WeaponMeshComponents.Num() < 5) WeaponMeshComponents.SetNum(5);

		int32 HeldIndex = -1;
		switch (CharacterHeldSlot)
		{
		case ECharacterHeldSlot::Primary1:  HeldIndex = 0; break;
		case ECharacterHeldSlot::Primary2:  HeldIndex = 1; break;
		case ECharacterHeldSlot::Secondary: HeldIndex = 2; break;
		case ECharacterHeldSlot::Melee:     HeldIndex = 3; break;
		case ECharacterHeldSlot::Throwable: HeldIndex = 4; break;
		default: break;
		}

		for (int32 i = 0; i < 5; ++i)
		{
			UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(i);

			if (i == HeldIndex && bPendingHeldWeaponRefresh)
			{
				if (IsValid(WeaponMeshComponents[i]))
				{
					ClearAttachmentsFromWeaponMesh(WeaponMeshComponents[i]);
					WeaponMeshComponents[i]->DestroyComponent();
					WeaponMeshComponents[i] = nullptr;
				}
				continue;
			}

			if (!WeaponItem || !WeaponItem->Definition)
			{
				if (IsValid(WeaponMeshComponents[i]))
				{
					ClearAttachmentsFromWeaponMesh(WeaponMeshComponents[i]);
					WeaponMeshComponents[i]->DestroyComponent();
					WeaponMeshComponents[i] = nullptr;
				}
				continue;
			}

			UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
			if (!MountFrag || !MountFrag->EquipmentMesh) continue;

			USceneComponent* TargetParent = GetMesh();

			FName TargetSocket = NAME_None;
			if (i == 0) TargetSocket = Primary1Socket_Character;
			else if (i == 1) TargetSocket = Primary2Socket_Character;
			else TargetSocket = MountFrag->AttachSocketName;

			if (i == HeldIndex)
			{
				const bool bTransitioning = bIsSwitchingWeapon || bIsInterpolatingWeapon || PendingHeldSlotProcessing;
				if (!bTransitioning || !IsValid(WeaponMeshComponents[i]))
				{
					TargetSocket = MountFrag->HeldSocketName;
				}
				else
				{
					TargetSocket = WeaponMeshComponents[i]->GetAttachSocketName();
				}
			}

			if (TargetSocket == NAME_None) continue;

			bool bAlreadySpawned = IsValid(WeaponMeshComponents[i])
				&& WeaponMeshComponents[i]->GetSkeletalMeshAsset() == MountFrag->EquipmentMesh
				&& WeaponMeshComponents[i]->GetAttachSocketName() == TargetSocket;

			if (!bAlreadySpawned)
			{
				if (IsValid(WeaponMeshComponents[i]))
				{
					ClearAttachmentsFromWeaponMesh(WeaponMeshComponents[i]);
					WeaponMeshComponents[i]->DestroyComponent();
				}

				USkeletalMeshComponent* NewMeshComp = NewObject<USkeletalMeshComponent>(this);
				NewMeshComp->RegisterComponent();
				NewMeshComp->SetSkeletalMesh(MountFrag->EquipmentMesh);
				UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
				if (WeaponFrag && WeaponFrag->WeaponAnimInstanceClass)
				{
					NewMeshComp->SetAnimInstanceClass(WeaponFrag->WeaponAnimInstanceClass);
				}
				NewMeshComp->AttachToComponent(TargetParent, FAttachmentTransformRules::SnapToTargetNotIncludingScale, TargetSocket);
				NewMeshComp->ComponentTags.AddUnique(TEXT("WeaponVisual"));
				NewMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
				NewMeshComp->SetVisibility(true);
				WeaponMeshComponents[i] = NewMeshComp;
			}

			if (IsValid(WeaponMeshComponents[i]))
			{
				WeaponMeshComponents[i]->SetComponentTickEnabled(i == HeldIndex);
			}
		}
	}

	RefreshAttachmentsOnly();
	SanitizeWeaponVisuals();
}

void APlayerCharacter::SanitizeWeaponVisuals()
{
	if (!GetMesh()) return;

	int32 PrunedCount = 0;
	const TArray<USceneComponent*>& MeshChildren = GetMesh()->GetAttachChildren();
	for (USceneComponent* Child : MeshChildren)
	{
		USkeletalMeshComponent* ChildMesh = Cast<USkeletalMeshComponent>(Child);
		if (!ChildMesh) continue;

		const FName AttachedSocket = ChildMesh->GetAttachSocketName();
		const bool bIsWeaponVisual = ChildMesh->ComponentHasTag(TEXT("WeaponVisual"))
			|| AttachedSocket == Primary1Socket_Character
			|| AttachedSocket == Primary2Socket_Character;

		if (!bIsWeaponVisual) continue;
		if (ChildMesh == PendingOldHeldMesh || ChildMesh == InterpWeaponMesh.Get()) continue;
		if (WeaponMeshComponents.Contains(ChildMesh)) continue;
		bool bIsEquipment = false;
		for (const TPair<EEquipmentSlot, TObjectPtr<USkeletalMeshComponent>>& Pair : EquippedMeshComponents)
		{
			if (Pair.Value == ChildMesh) { bIsEquipment = true; break; }
		}
		if (bIsEquipment) continue;

		ClearAttachmentsFromWeaponMesh(ChildMesh);
		ChildMesh->DestroyComponent();
		++PrunedCount;
	}

	if (PrunedCount > 0)
	{
	}
}

void APlayerCharacter::RefreshAttachmentsOnly()
{
    APlayerState* PS = GetPlayerState();
    UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
    if (!Comp) return;

    for (int32 i = 0; i < 5; ++i)
    {
        USkeletalMeshComponent* WeaponMesh = WeaponMeshComponents.IsValidIndex(i) ? WeaponMeshComponents[i] : nullptr;
        if (!IsValid(WeaponMesh)) continue;

        UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(i);

        TMap<FName, UStaticMesh*> Desired;
        if (WeaponItem && WeaponItem->Definition)
        {
            TSet<EAttachmentSlot> ProcessedSlots;
            for (const FItemAttachment& Attach : WeaponItem->ItemAttachments)
            {
                if (!Attach.ItemInstance || !Attach.ItemInstance->Definition) continue;
                if (ProcessedSlots.Contains(Attach.Slot)) continue;
                ProcessedSlots.Add(Attach.Slot);

                UBackpackItemFragment_Attachment* AttachFrag = Cast<UBackpackItemFragment_Attachment>(
                    UBackpackItemDefinition::FindBackpackItemFragmentByClass(Attach.ItemInstance->Definition->GetClass(), UBackpackItemFragment_Attachment::StaticClass()));
                if (!AttachFrag) continue;

            	if (AttachFrag->TargetSlot == EAttachmentSlot::Magazine && bReloadMagOut && i == ReloadingMagSlotIndex)
                {
                    continue;
                }

                UStaticMesh* AttachMesh = Attach.ItemInstance->Definition->WorldMesh;
                if (!AttachMesh) continue;

                FName Socket = NAME_None;
                switch (AttachFrag->TargetSlot)
                {
                case EAttachmentSlot::Scope:    Socket = TEXT("Scope_Socket"); break;
                case EAttachmentSlot::Muzzle:   Socket = TEXT("Muzzle_Socket"); break;
                case EAttachmentSlot::Grip:     Socket = TEXT("Grip_Socket"); break;
                case EAttachmentSlot::Magazine: Socket = TEXT("Gun_Mag_Socket"); break;
                case EAttachmentSlot::Stock:    Socket = TEXT("Gun_Stock_Socket"); break;
                default: break;
                }
                if (Socket == NAME_None) continue;

                if (UStaticMesh** Found = Desired.Find(Socket)) *Found = AttachMesh;
                else Desired.Add(Socket, AttachMesh);
            }
        }

    	TMap<FName, UStaticMeshComponent*> Existing;
    	TArray<USceneComponent*> AttachChildren;
    	WeaponMesh->GetChildrenComponents(true, AttachChildren);
    	for (USceneComponent* Child : AttachChildren)
        {
            UStaticMeshComponent* SM = Cast<UStaticMeshComponent>(Child);
            if (!SM) continue;

            if (Existing.Contains(SM->GetAttachSocketName()))
            {
                SM->DestroyComponent();
            }
            else
            {
                Existing.Add(SM->GetAttachSocketName(), SM);
            }
        }

        for (const auto& Pair : Desired)
        {
            UStaticMeshComponent* SM = nullptr;
            if (UStaticMeshComponent** Found = Existing.Find(Pair.Key)) SM = *Found;
            Existing.Remove(Pair.Key);

            if (IsValid(SM))
            {
                if (SM->GetStaticMesh() != Pair.Value) SM->SetStaticMesh(Pair.Value);
            }
            else
            {
                UStaticMeshComponent* NewComp = NewObject<UStaticMeshComponent>(WeaponMesh);
                NewComp->RegisterComponent();
                NewComp->SetStaticMesh(Pair.Value);
                NewComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
                NewComp->SetVisibility(true);
                NewComp->AttachToComponent(WeaponMesh, FAttachmentTransformRules::SnapToTargetNotIncludingScale, Pair.Key);
                NewComp->SetRelativeLocationAndRotation(FVector::ZeroVector, FRotator::ZeroRotator);
            }
        }

        for (const auto& Pair : Existing)
        {
            if (IsValid(Pair.Value)) Pair.Value->DestroyComponent();
        }
    }
}

void APlayerCharacter::OnWeaponAttachmentsChangedHandler()
{
	GetWorldTimerManager().ClearTimer(AttachmentRefreshTimer);
	GetWorldTimerManager().SetTimer(AttachmentRefreshTimer, this, &APlayerCharacter::RefreshAttachmentsOnly, 0.2f, false);

	if (bIsADS)
	{
		ApplyCameraState();
	}
}

void APlayerCharacter::FireOneShot()
{
	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	if (SlotIndex == -1) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag) return;

	int32 CurrentAmmo = 0;
	for (const FItemAttribute& Attr : WeaponItem->ItemAttributes)
	{
		if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo)
		{
			CurrentAmmo = FMath::RoundToInt(Attr.Value);
			break;
		}
	}

	if (CurrentAmmo <= 0)
	{
		GetWorldTimerManager().ClearTimer(FireTimerHandle);
		BurstShotsRemaining = 0;
		if (IsLocallyControlled() && !bIsReloading && !TryStartReload())
		{
			PlayDryFireSound();
		}
		return;
	}

	if (IsLocallyControlled() && !HasAuthority())
	{
		bool bLocalDeducted = false;
		for (FItemAttribute& Attr : WeaponItem->ItemAttributes)
		{
			if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo)
			{
				if (Attr.Value > 0)
				{
					Attr.Value -= 1.f;
					bLocalDeducted = true;
				}
				break;
			}
		}

		if (bLocalDeducted)
		{
			Comp->OnInventoryChanged.Broadcast();
		}
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC) return;
	FVector CamLoc; FRotator CamRot;
	PC->GetPlayerViewPoint(CamLoc, CamRot);
	float CurrentSpread = WeaponFrag->SpreadSettings.BaseSpreadAngle;
	if (CharacterStance == ECharacterStance::Crouch) CurrentSpread *= WeaponFrag->SpreadSettings.CrouchMultiplier;
	if (GetCharacterMovement()->IsFalling()) CurrentSpread *= WeaponFrag->SpreadSettings.AirMultiplier;
	else if (GetVelocity().Size() > 10.f)
	{
		if (CharacterGait == ECharacterGait::Walk) CurrentSpread *= WeaponFrag->SpreadSettings.WalkMultiplier;
		else CurrentSpread *= WeaponFrag->SpreadSettings.MoveMultiplier;
	}
	if (bIsAiming) CurrentSpread *= WeaponFrag->SpreadSettings.ADSSpreadMultiplier;

	CurrentSpread += CurrentRecoilSpread;
	CurrentSpread = FMath::Min(CurrentSpread, WeaponFrag->SpreadSettings.MaxSpreadAngle);

	FVector SpreadDirection = FMath::VRandCone(CamRot.Vector(), FMath::DegreesToRadians(CurrentSpread));
	float MaxTrace = WeaponFrag->MaxRange > 0.f ? WeaponFrag->MaxRange : 100000.f;
	FHitResult ViewHit;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	bool bViewHit = GetWorld()->LineTraceSingleByChannel(ViewHit, CamLoc, CamLoc + SpreadDirection * MaxTrace, ECC_Visibility, QueryParams);
	FVector AimPoint = bViewHit ? ViewHit.ImpactPoint : (CamLoc + SpreadDirection * MaxTrace);

	USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp();
	FVector MuzzleLoc = (WeaponMesh && WeaponFrag->MuzzleSocketName != NAME_None && WeaponMesh->DoesSocketExist(WeaponFrag->MuzzleSocketName)) ? WeaponMesh->GetSocketLocation(WeaponFrag->MuzzleSocketName) : (WeaponMesh ? WeaponMesh->GetComponentLocation() : CamLoc);

	Server_Fire(MuzzleLoc, AimPoint);

	if (CurrentAmmo > 0)
	{
		float StanceMultiplier = 1.0f;
		if (CharacterStance == ECharacterStance::Crouch) StanceMultiplier *= WeaponFrag->RecoilSettings.CrouchMultiplier;
		if (bIsAiming) StanceMultiplier *= WeaponFrag->RecoilSettings.ADSRecoilMultiplier;

		const float Now = GetWorld()->GetTimeSeconds();
		if (Now - LastFireTimeForRecoil > WeaponFrag->RecoilSettings.RecoilResetWindow) ConsecutiveShots = 0;

		ConsecutiveShots++;
		const float Decay = FMath::Max(WeaponFrag->RecoilSettings.MinDecay, 1.f - WeaponFrag->RecoilSettings.PerShotDecay * ConsecutiveShots);
		float VerticalStep = WeaponFrag->RecoilSettings.VerticalRecoil * Decay * StanceMultiplier;
		float HorizontalStep = FMath::FRandRange(-WeaponFrag->RecoilSettings.HorizontalRecoil, WeaponFrag->RecoilSettings.HorizontalRecoil) * StanceMultiplier;
		CachedRecoilRecoveryRatio = WeaponFrag->RecoilSettings.RecoveryRatio;

		TargetRecoilPitch = FMath::Min(TargetRecoilPitch + VerticalStep, WeaponFrag->RecoilSettings.MaxVerticalRecoil);
		TargetRecoilYaw += HorizontalStep;
		LastFireTimeForRecoil = Now;

		CurrentRecoilSpread = FMath::Min(CurrentRecoilSpread + WeaponFrag->SpreadSettings.SpreadPerShot, WeaponFrag->SpreadSettings.MaxSpreadAngle);
		LastFireTimeForSpread = Now;
	}
}

void APlayerCharacter::FireBurstShot()
{
	if (BurstShotsRemaining > 0)
	{
		FireOneShot();
		BurstShotsRemaining--;
		if (BurstShotsRemaining > 0)
		{
			float FireInterval = 0.1f;
			if (CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->Definition)
			{
				UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
				if (WeaponFrag) FireInterval = 60.f / FMath::Max(WeaponFrag->RoundsPerMinute, 1.f);
			}
			GetWorldTimerManager().SetTimer(FireTimerHandle, this, &APlayerCharacter::FireBurstShot, FireInterval, false);
		}
	}
}

EWeaponFireMode APlayerCharacter::GetCurrentFireMode(UBackpackItemInstance* WeaponItem, UBackpackItemFragment_Weapon* WeaponFrag) const
{
	if (!WeaponItem || !WeaponFrag) return EWeaponFireMode::SemiAuto;
	for (const FItemAttribute& Attr : WeaponItem->ItemAttributes)
	{
		if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentFireMode)
			return static_cast<EWeaponFireMode>(FMath::RoundToInt(Attr.Value));
	}
	if (WeaponFrag->SupportedFireModes.Num() > 0) return WeaponFrag->SupportedFireModes[0];
	return EWeaponFireMode::SemiAuto;
}

USkeletalMeshComponent* APlayerCharacter::GetHeldWeaponComp() const
{
	int32 HeldIndex = -1;
	switch (CharacterHeldSlot)
	{
	case ECharacterHeldSlot::Primary1:  HeldIndex = 0; break;
	case ECharacterHeldSlot::Primary2:  HeldIndex = 1; break;
	case ECharacterHeldSlot::Secondary: HeldIndex = 2; break;
	case ECharacterHeldSlot::Melee:     HeldIndex = 3; break;
	case ECharacterHeldSlot::Throwable: HeldIndex = 4; break;
	default: break;
	}
	if (WeaponMeshComponents.IsValidIndex(HeldIndex)) return WeaponMeshComponents[HeldIndex];
	return nullptr;
}

void APlayerCharacter::OnRep_CharacterGait() { ApplyCharacterGait(); }
void APlayerCharacter::OnRep_IsAiming() { ApplyCharacterGait(); }
void APlayerCharacter::OnRep_CharacterStance() { ApplyCharacterGait(); }

void APlayerCharacter::OnInventoryChangedHandler()
{
	RefreshEquipmentVisuals();

	APlayerState* DropPS = GetPlayerState();
	UBackpackManagerComponent* DropComp = DropPS ? DropPS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (DropComp)
	{
		auto SlotToIndex = [](ECharacterHeldSlot Slot) -> int32
		{
			switch (Slot)
			{
			case ECharacterHeldSlot::Primary1:  return 0;
			case ECharacterHeldSlot::Primary2:  return 1;
			case ECharacterHeldSlot::Secondary: return 2;
			case ECharacterHeldSlot::Melee:     return 3;
			case ECharacterHeldSlot::Throwable: return 4;
			default: return -1;
			}
		};

		bool bSilentSlotMove = false;
		if (CurrentHeldWeaponInstance && !bIsSwitchingWeapon && !PendingHeldSlotProcessing
			&& (GetWorld() == nullptr || GetWorld()->GetTimeSeconds() >= SuppressHeldWeaponFollowUntil))
		{
			const int32 CurIdx = SlotToIndex(CharacterHeldSlot);
			int32 MovedToIdx = -1;
			for (int32 i = 0; i < 5; ++i)
			{
				if (DropComp->GetWeaponSlotItem(i) == CurrentHeldWeaponInstance) { MovedToIdx = i; break; }
			}
			if (CurIdx != -1 && MovedToIdx != -1 && MovedToIdx != CurIdx)
			{
				if (WeaponMeshComponents.Num() < 5) WeaponMeshComponents.SetNum(5);
				USkeletalMeshComponent* HandMesh = WeaponMeshComponents.IsValidIndex(CurIdx) ? WeaponMeshComponents[CurIdx] : nullptr;
				USkeletalMeshComponent* OtherMesh = WeaponMeshComponents[MovedToIdx];
				WeaponMeshComponents[MovedToIdx] = HandMesh;
				WeaponMeshComponents[CurIdx] = OtherMesh;

				switch (MovedToIdx)
				{
				case 0: CharacterHeldSlot = ECharacterHeldSlot::Primary1; break;
				case 1: CharacterHeldSlot = ECharacterHeldSlot::Primary2; break;
				case 2: CharacterHeldSlot = ECharacterHeldSlot::Secondary; break;
				case 3: CharacterHeldSlot = ECharacterHeldSlot::Melee; break;
				case 4: CharacterHeldSlot = ECharacterHeldSlot::Throwable; break;
				default: break;
				}
				if (IsLocallyControlled() && !HasAuthority())
				{
					Server_SetCharacterHeldSlot(CharacterHeldSlot);
				}
				RefreshWeaponVisuals();
				UpdateCharacterHeldSlotAnimLayer();
				bSilentSlotMove = true;
			}
		}

		if (!bSilentSlotMove)
		{
		const int32 HeldIdx = SlotToIndex(CharacterHeldSlot);
		const bool bHeldDropped = HeldIdx != -1 && !DropComp->GetWeaponSlotItem(HeldIdx);

		const int32 PendIdx = PendingHeldSlotProcessing ? SlotToIndex(PendingTargetSlot) : -1;
		const bool bPendingDropped = PendIdx != -1 && !DropComp->GetWeaponSlotItem(PendIdx);

		if (bHeldDropped || bPendingDropped)
		{
			ResetWeaponRuntimeState();
			PendingHeldSlotProcessing = false;
			bIsSwitchingWeapon = false;
			CurrentSwitchWeaponMontage = nullptr;
			GetWorldTimerManager().ClearTimer(WeaponSwitchSafetyTimerHandle);
			if (HandMagMeshComp) { HandMagMeshComp->DestroyComponent(); HandMagMeshComp = nullptr; }
			bReloadMagOut = false;
			ReloadingMagSlotIndex = -1;
			bIsADS = false;
			bIsSoftAiming = false;
			bIsAiming = false;
			ApplyCameraState();
			Server_SetAiming(false);
			ApplyCharacterGait();

			if (UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr)
			{
				AnimInst->Montage_Stop(0.1f);
			}

			CharacterHeldSlot = ECharacterHeldSlot::Unarmed;
			CurrentHeldWeaponInstance = nullptr;
			if (IsLocallyControlled() && !HasAuthority())
			{
				Server_SetCharacterHeldSlot(ECharacterHeldSlot::Unarmed);
			}

			RefreshWeaponVisuals();
			UpdateCharacterHeldSlotAnimLayer();
		}

		if (CachedWeaponSlotItems.Num() != 5) CachedWeaponSlotItems.SetNum(5);

		if (CharacterHeldSlot == ECharacterHeldSlot::Unarmed && !bIsSwitchingWeapon && !PendingHeldSlotProcessing
			&& LifeState == ECharacterLifeState::Alive && !bIsClimbing && IsLocallyControlled())
		{
			for (int32 i = 0; i < 5; ++i)
			{
				if (DropComp->GetWeaponSlotItem(i) && CachedWeaponSlotItems[i] == nullptr)
				{
					ECharacterHeldSlot NewSlot = ECharacterHeldSlot::Unarmed;
					switch (i)
					{
					case 0: NewSlot = ECharacterHeldSlot::Primary1; break;
					case 1: NewSlot = ECharacterHeldSlot::Primary2; break;
					case 2: NewSlot = ECharacterHeldSlot::Secondary; break;
					case 3: NewSlot = ECharacterHeldSlot::Melee; break;
					case 4: NewSlot = ECharacterHeldSlot::Throwable; break;
					}

					ResetWeaponRuntimeState();
					BeginSwitchWeapon(NewSlot);
					break;
				}
			}
		}
		else
		{
			const int32 CurHeldIdx = SlotToIndex(CharacterHeldSlot);
			if (CurHeldIdx != -1 && !bIsSwitchingWeapon && !PendingHeldSlotProcessing)
			{
				UBackpackItemInstance* NowItem = DropComp->GetWeaponSlotItem(CurHeldIdx);
				if (NowItem && NowItem != CurrentHeldWeaponInstance)
				{
					bool bOldStillInSlots = false;
					if (CurrentHeldWeaponInstance)
					{
						for (int32 i = 0; i < 5; ++i)
						{
							if (DropComp->GetWeaponSlotItem(i) == CurrentHeldWeaponInstance)
							{
								bOldStillInSlots = true;
								break;
							}
						}
					}

					if (!bOldStillInSlots)
					{
						CurrentHeldWeaponInstance = NowItem;
						OnWeaponSlotChanged.Broadcast();

						if (UAnimMontage* EquipMontage = ResolveEquipMontage(CharacterHeldSlot))
						{
							CurrentSwitchWeaponMontage = EquipMontage;
							bAttachToHandWhenNotifyFires = true;
							bIsSwitchingWeapon = true;

							const float PlayRate = (CharacterHeldSlot == ECharacterHeldSlot::Primary1
								|| CharacterHeldSlot == ECharacterHeldSlot::Primary2
								|| CharacterHeldSlot == ECharacterHeldSlot::Secondary) ? -1.f : 1.f;

							if (IsLocallyControlled() || HasAuthority())
							{
								Multicast_PlaySwitchWeaponMontage(EquipMontage, PlayRate);
								Server_PlaySwitchWeaponMontage(EquipMontage, PlayRate);
							}
						}
						else
						{
							RefreshWeaponVisuals();
							UpdateCharacterHeldSlotAnimLayer();
						}
					}
				}
			}
		}

		}

		for (int32 i = 0; i < 5; ++i)
		{
			CachedWeaponSlotItems[i] = DropComp->GetWeaponSlotItem(i);
		}
	}

	if (CurrentHeldWeaponInstance && IsHoldingFireArm())
	{
		APlayerState* PS = GetPlayerState();
		UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
		if (Comp)
		{
			int32 NewIndex = -1;
			for (int32 i = 0; i < 5; ++i)
			{
				if (Comp->GetWeaponSlotItem(i) == CurrentHeldWeaponInstance) { NewIndex = i; break; }
			}

			const int32 OldIndex = GetCurrentWeaponSlotIndex();
			if (NewIndex != -1 && NewIndex != OldIndex)
			{
				if (WeaponMeshComponents.Num() < 5) WeaponMeshComponents.SetNum(5);
				USkeletalMeshComponent* HandMesh = WeaponMeshComponents.IsValidIndex(OldIndex) ? WeaponMeshComponents[OldIndex] : nullptr;
				USkeletalMeshComponent* OtherMesh = WeaponMeshComponents[NewIndex];
				WeaponMeshComponents[NewIndex] = HandMesh;
				WeaponMeshComponents[OldIndex] = OtherMesh;

				switch (NewIndex)
				{
				case 0: CharacterHeldSlot = ECharacterHeldSlot::Primary1; break;
				case 1: CharacterHeldSlot = ECharacterHeldSlot::Primary2; break;
				case 2: CharacterHeldSlot = ECharacterHeldSlot::Secondary; break;
				default: break;
				}

				if (IsLocallyControlled() && !HasAuthority())
				{
					Server_SetCharacterHeldSlot(CharacterHeldSlot);
				}

				UpdateCharacterHeldSlotAnimLayer();
			}
		}
	}

	GetWorldTimerManager().ClearTimer(AttachmentRefreshTimer);
	GetWorldTimerManager().SetTimer(AttachmentRefreshTimer, this, &APlayerCharacter::RefreshWeaponVisuals, 0.2f, false);
}

void APlayerCharacter::OnRep_CharacterHeldSlot()
{
	if (bIsSwitchingWeapon || PendingHeldSlotProcessing) return;

	int32 HeldIndex = GetCurrentWeaponSlotIndex();
	if (HeldIndex != -1 && CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->Definition)
	{
		UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
		if (MountFrag)
		{
			if (WeaponMeshComponents.Num() < 5) WeaponMeshComponents.SetNum(5);
			for (int32 i = 0; i < 5; ++i)
			{
				USkeletalMeshComponent* HeldMesh = WeaponMeshComponents[i];
				if (IsValid(HeldMesh) && HeldMesh->GetAttachSocketName() == MountFrag->HeldSocketName && i != HeldIndex)
				{
					USkeletalMeshComponent* Tmp = WeaponMeshComponents[HeldIndex];
					WeaponMeshComponents[HeldIndex] = HeldMesh;
					WeaponMeshComponents[i] = Tmp;
					break;
				}
			}
		}
	}

	RefreshWeaponVisuals();
	UpdateCharacterHeldSlotAnimLayer();
}

void APlayerCharacter::OnRep_ClimbWarpTarget()
{
	if (MotionWarpingComp)
	{
		MotionWarpingComp->AddOrUpdateWarpTargetFromLocation(TEXT("ClimbTop"), ClimbTopTarget);
		MotionWarpingComp->AddOrUpdateWarpTargetFromLocation(TEXT("ClimbTarget"), ClimbWarpTarget);
	}

}

void APlayerCharacter::OnReloadMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (!bIsReloading) return;
	if (Montage != ActiveReloadMontage) return;

	bIsReloading = false;
	ActiveReloadMontage = nullptr;
	const bool bWasMagOut = bReloadMagOut;
	bReloadMagOut = false;
	ReloadingMagSlotIndex = -1;

	if (bWasMagOut) RefreshAttachmentsOnly();

	if (HandMagMeshComp != nullptr)
	{
		HandMagMeshComp->DestroyComponent();
		HandMagMeshComp = nullptr;
	}

	if (bInterrupted || !HasAuthority()) return;

	const int32 SlotIndex = GetCurrentWeaponSlotIndex();
	if (SlotIndex == -1) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;

	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag) return;
	if (Montage != WeaponFrag->ReloadMontage && Montage != WeaponFrag->ReloadEmptyMontage) return;

	Server_FinishReload();
}

void APlayerCharacter::OnSwitchFireModeMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->Definition)
	{
		UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
		if (WeaponFrag && Montage == WeaponFrag->SwitchFireModeMontage)
		{
			bIsTogglingFireMode = false;
		}
	}
}

void APlayerCharacter::OnSwitchWeaponMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != CurrentSwitchWeaponMontage)
	{
		if (!IsLocallyControlled())
		{
			bIsSwitchingWeapon = false;
			RefreshWeaponVisuals();
			UpdateCharacterHeldSlotAnimLayer();
		}
		return;
	}

	if (PendingHeldSlotProcessing)
	{
		PendingHeldSlotProcessing = false;
		PlayPendingEquip();
		return;
	}

	GetWorldTimerManager().ClearTimer(WeaponSwitchSafetyTimerHandle);
	bIsSwitchingWeapon = false;
	bPendingHeldWeaponRefresh = false;
	CurrentSwitchWeaponMontage = nullptr;
	ClearPendingOldHeldMesh();

	RefreshWeaponVisuals();
	UpdateCharacterHeldSlotAnimLayer();
}

void APlayerCharacter::OnSwitchWeaponMontageBlendOut(UAnimMontage* Montage, bool bInterrupted)
{
	if (!bInterrupted && IsLocallyControlled() && bIsSwitchingWeapon && Montage == CurrentSwitchWeaponMontage)
	{
		if (PendingHeldSlotProcessing)
		{
			UAnimMontage* NextMontage = ResolveEquipMontage(PendingTargetSlot);
			if (PendingTargetSlot == ECharacterHeldSlot::Unarmed || NextMontage != Montage)
			{
				PendingHeldSlotProcessing = false;
				PlayPendingEquip();
			}
			return;
		}

		UpdateCharacterHeldSlotAnimLayer();
		return;
	}

	if (bInterrupted && IsLocallyControlled() && bIsSwitchingWeapon && Montage == CurrentSwitchWeaponMontage)
	{
		if (PendingHeldSlotProcessing)
		{
			PendingHeldSlotProcessing = false;
			PlayPendingEquip();
			return;
		}
		OnSwitchWeaponMontageEnded(Montage, true);
	}
}

	void APlayerCharacter::OnRep_IsClimbing()
{
	if (HasAuthority() || IsLocallyControlled()) return;
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, bIsClimbing ? ECR_Ignore : ECR_Block);

	if (!bIsClimbing)
	{
		if (UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr)
		{
			UAnimMontage* Cur = AnimInst->GetCurrentActiveMontage();
			const bool bIsClimbMontage = Cur && Cur == ActiveClimbMontage;
			const float Remaining = bIsClimbMontage
				? FMath::Max(0.f, Cur->GetPlayLength() - AnimInst->Montage_GetPosition(Cur))
				: 0.f;

			if (!bIsClimbMontage || Remaining <= 0.15f)
			{
				AnimInst->Montage_Stop(0.25f);
				ActiveClimbMontage = nullptr;
			}
		}
		else
		{
			ActiveClimbMontage = nullptr;
		}
	}

	const UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
}

void APlayerCharacter::OnRep_ThrowMode()
{
	UpdateCharacterHeldSlotAnimLayer();
}

void APlayerCharacter::Server_SetCharacterStance_Implementation(ECharacterStance NewCharacterStance)
{
	CharacterStance = NewCharacterStance;
	if (CharacterStance == ECharacterStance::Crouch) Crouch();
	else UnCrouch();
	ApplyCharacterGait();
}

void APlayerCharacter::Server_SetAiming_Implementation(bool bNewAiming)
{
	bIsAiming = bNewAiming;
	ApplyCharacterGait();
}

void APlayerCharacter::Server_SetCharacterGait_Implementation(ECharacterGait NewCharacterGait)
{
	CharacterGait = NewCharacterGait;
	ApplyCharacterGait();
}

void APlayerCharacter::Server_SetControllerRotator_Implementation(float NewYaw, float NewPitch)
{
	ControllerRotator_Yaw = NewYaw;
	ControllerRotator_Pitch = NewPitch;
}

void APlayerCharacter::Server_SetCharacterHeldSlot_Implementation(ECharacterHeldSlot NewSlot)
{
	if (NewSlot == ECharacterHeldSlot::Unarmed)
	{
		CharacterHeldSlot = NewSlot;
		CurrentHeldWeaponInstance = nullptr;
		return;
	}

	int32 SlotIndex = -1;
	if (NewSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (NewSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (NewSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	else if (NewSlot == ECharacterHeldSlot::Melee) SlotIndex = 3;
	else if (NewSlot == ECharacterHeldSlot::Throwable) SlotIndex = 4;

	if (SlotIndex != -1)
	{
		APlayerState* PS = GetPlayerState();
		UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
		if (Comp && Comp->GetWeaponSlotItem(SlotIndex))
		{
			CharacterHeldSlot = NewSlot;
			CurrentHeldWeaponInstance = Comp->GetWeaponSlotItem(SlotIndex);
		}
	}
}

void APlayerCharacter::Multicast_PlayReloadMontage_Implementation(UAnimMontage* MontageToPlay)
{
	if (!MontageToPlay) return;
	UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInst) return;
	if (bIsReloading && ActiveReloadMontage == MontageToPlay && AnimInst->Montage_IsPlaying(MontageToPlay)) return;

	const bool bWasMagOut = bReloadMagOut;
	bReloadMagOut = false;
	ReloadingMagSlotIndex = -1;
	bIsReloading = true;
	ActiveReloadMontage = MontageToPlay;

	if (bWasMagOut) RefreshAttachmentsOnly();

	AnimInst->OnMontageEnded.RemoveDynamic(this, &APlayerCharacter::OnReloadMontageEnded);
	AnimInst->OnMontageEnded.AddDynamic(this, &APlayerCharacter::OnReloadMontageEnded);

	const float PlayedLength = AnimInst->Montage_Play(MontageToPlay);
	if (PlayedLength <= 0.f)
	{
		bIsReloading = false;
		bReloadMagOut = false;
		ReloadingMagSlotIndex = -1;
		ActiveReloadMontage = nullptr;
	}
}

void APlayerCharacter::Server_FinishReload_Implementation()
{
	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	if (SlotIndex == -1) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;
	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag) return;

	int32 CurrentAmmo = 0;
	int32 MaxMagazineSize = WeaponFrag->MagazineSize;
	for (const FItemAttribute& Attr : WeaponItem->ItemAttributes)
	{
		if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo) CurrentAmmo = FMath::RoundToInt(Attr.Value);
		else if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_MagazineSize) MaxMagazineSize = FMath::RoundToInt(Attr.Value);
	}
	int32 NeededAmmo = MaxMagazineSize - CurrentAmmo;
	if (NeededAmmo <= 0) return;

	int32 AmmoLoaded = 0;
	if (IsUnlimitedAmmoLevel())
	{
		AmmoLoaded = NeededAmmo;
	}
	else
	{
		TArray<UBackpackItemInstance*> BackpackItems = Comp->GetBackpackItems();
		for (int32 i = BackpackItems.Num() - 1; i >= 0; --i)
		{
			UBackpackItemInstance* Item = BackpackItems[i];
			if (!Item || !Item->Definition) continue;
			if (Item->Definition->ItemType == EItemType::Ammo)
			{
				UBackpackItemFragment_Ammo* AmmoFrag = Cast<UBackpackItemFragment_Ammo>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(Item->Definition->GetClass(), UBackpackItemFragment_Ammo::StaticClass()));
				if (!AmmoFrag || AmmoFrag->AmmoType != WeaponFrag->WeaponAmmoType) continue;
				int32 TakeAmount = FMath::Min(NeededAmmo - AmmoLoaded, Item->Quantity);
				if (TakeAmount > 0)
				{
					Comp->ConsumeBackpackItem(Item, TakeAmount);
					AmmoLoaded += TakeAmount;
					if (AmmoLoaded >= NeededAmmo) break;
				}
			}
		}
	}

	if (AmmoLoaded > 0)
	{
		bool bFoundAmmoTag = false;
		for (FItemAttribute& Attr : WeaponItem->ItemAttributes)
		{
			if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo)
			{
				Attr.Value += AmmoLoaded;
				bFoundAmmoTag = true;
				break;
			}
		}
		if (!bFoundAmmoTag)
		{
			FItemAttribute NewAmmoAttr;
			NewAmmoAttr.Tag = PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo;
			NewAmmoAttr.Value = AmmoLoaded;
			WeaponItem->ItemAttributes.Add(NewAmmoAttr);
		}
		WeaponItem->ItemAttributes = WeaponItem->ItemAttributes;
		Comp->OnInventoryChanged.Broadcast();
	}
}

void APlayerCharacter::Server_Fire_Implementation(const FVector_NetQuantize& MuzzleLocation, const FVector_NetQuantize& AimPoint)
{
	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	if (SlotIndex == -1) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag || !WeaponFrag->BulletClass) return;

	const float FireInterval = 60.f / FMath::Max(WeaponFrag->RoundsPerMinute, 1.f);
	const float Now = GetWorld()->GetTimeSeconds();
	if (Now - LastFireTime < FireInterval * 0.6f) return;

	bool bAmmoDeducted = false;
	for (FItemAttribute& Attr : WeaponItem->ItemAttributes)
	{
		if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo)
		{
			if (Attr.Value > 0)
			{
				Attr.Value -= 1.f;
				bAmmoDeducted = true;
				WeaponItem->ItemAttributes = WeaponItem->ItemAttributes;
			}
			break;
		}
	}
	if (!bAmmoDeducted)
	{
		Client_FireRejected();
		return;
	}

	LastFireTime = Now;

	if (Comp->WeaponSlots.Entries.IsValidIndex(SlotIndex))
	{
		Comp->WeaponSlots.MarkItemDirty(Comp->WeaponSlots.Entries[SlotIndex]);
	}
	Comp->OnInventoryChanged.Broadcast();

	FVector FireDirection = AimPoint - MuzzleLocation;
	if (FireDirection.IsNearlyZero()) return;
	const FVector FireDirNorm = FireDirection.GetSafeNormal();

#if ENABLE_DRAW_DEBUG
#endif

	bool bRewindHitPlayer = false;
	if (ULagCompensationSubsystem* LagComp = GetWorld()->GetSubsystem<ULagCompensationSubsystem>())
	{
		float OneWayLatency = 0.f;
		if (GLagCompTestRewindSeconds > 0.f)
		{
			OneWayLatency = GLagCompTestRewindSeconds;
		}
		else if (APlayerState* ShooterPS = GetPlayerState())
		{
			OneWayLatency = FMath::Clamp(static_cast<float>(ShooterPS->GetPingInMilliseconds()) * 0.0005f, 0.f, LagComp->GetMaxRewindSeconds());
		}
		const float RewindTime = Now - OneWayLatency;
		const float RewindRange = WeaponFrag->MaxRange > 0.f ? WeaponFrag->MaxRange : 100000.f;

		FHitResult RewindHit;
		const bool bRewindHit = LagComp->RewindTraceHit(this, MuzzleLocation, FVector(MuzzleLocation) + FireDirNorm * RewindRange, RewindTime, RewindHit);
#if ENABLE_DRAW_DEBUG
		if (!bRewindHit)
		{
		}
#endif
		if (bRewindHit)
		{
#if ENABLE_DRAW_DEBUG
			{
				const AActor* HitActor = RewindHit.GetActor();
			}
#endif
			if (APlayerCharacter* Victim = Cast<APlayerCharacter>(RewindHit.GetActor()))
			{
				const float DistanceCm = FVector::Dist(MuzzleLocation, RewindHit.ImpactPoint);
				float Damage = WeaponFrag->BaseDamage;
				if (WeaponFrag->FalloffEndDistance > WeaponFrag->FalloffStartDistance && DistanceCm > WeaponFrag->FalloffStartDistance)
				{
					const float Alpha = FMath::Clamp((DistanceCm - WeaponFrag->FalloffStartDistance) / (WeaponFrag->FalloffEndDistance - WeaponFrag->FalloffStartDistance), 0.f, 1.f);
					Damage = WeaponFrag->BaseDamage * FMath::Lerp(1.f, WeaponFrag->MinDamageMultiplier, Alpha);
				}

				const FName Bone = RewindHit.BoneName;
				float PartMultiplier = 1.f;
				bool bHeadshot = false;
				if (Bone == FName("head")) { PartMultiplier = WeaponFrag->HeadshotMultiplier; bHeadshot = true; }
				else if (Bone == FName("spine_03")) { PartMultiplier = WeaponFrag->ChestMultiplier; }
				Damage *= PartMultiplier;

				TSubclassOf<UGameplayEffect> DamageGE = nullptr;
				if (const ABulletProjectile* BulletCDO = WeaponFrag->BulletClass->GetDefaultObject<ABulletProjectile>())
				{
					DamageGE = BulletCDO->DamageEffectClass;
				}

				UAbilitySystemComponent* SourceASC = nullptr;
				if (IAbilitySystemInterface* SourceASI = Cast<IAbilitySystemInterface>(this))
				{
					SourceASC = SourceASI->GetAbilitySystemComponent();
				}

				if (UAbilitySystemComponent* TargetASC = Cast<IAbilitySystemInterface>(Victim) ? Cast<IAbilitySystemInterface>(Victim)->GetAbilitySystemComponent() : nullptr)
				{
					if (SourceASC && DamageGE)
					{
						FGameplayEffectContextHandle ContextHandle = SourceASC->MakeEffectContext();
						ContextHandle.AddInstigator(this, this);
						ContextHandle.AddHitResult(RewindHit);

						FGameplayEffectSpecHandle SpecHandle = SourceASC->MakeOutgoingSpec(DamageGE, 1.f, ContextHandle);
						if (SpecHandle.IsValid())
						{
							SpecHandle.Data->SetSetByCallerMagnitude(PUBGGameplayTag::PUBG_GE_Damage, -Damage);
							SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(), TargetASC);
						}
					}
				}

				Victim->Multicast_PlayBloodImpact(RewindHit.ImpactPoint, RewindHit.ImpactNormal, bHeadshot ? 1.5f : 1.f);
				Victim->Multicast_PlayHitReaction(MuzzleLocation);
				bRewindHitPlayer = true;
			}
		}
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ABulletProjectile* Bullet = GetWorld()->SpawnActor<ABulletProjectile>(WeaponFrag->BulletClass, MuzzleLocation, FireDirection.Rotation(), SpawnParams);
	if (Bullet)
	{
		Bullet->InitBullet(FireDirNorm, WeaponFrag->MuzzleVelocity,
			WeaponFrag->BallisticGravityScale, MuzzleLocation, WeaponFrag->BaseDamage,
			WeaponFrag->FalloffStartDistance, WeaponFrag->FalloffEndDistance,
			WeaponFrag->MinDamageMultiplier, WeaponFrag->HeadshotMultiplier,
			WeaponFrag->ChestMultiplier, GetController());

		Bullet->bVisualOnly = bRewindHitPlayer;
	}
	Multicast_FireEffect(MuzzleLocation);
}

void APlayerCharacter::Multicast_FireEffect_Implementation(const FVector_NetQuantize& MuzzleLocation)
{
	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	if (SlotIndex == -1) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag) return;

	if (WeaponFrag->FireSound) UGameplayStatics::PlaySoundAtLocation(this, WeaponFrag->FireSound, MuzzleLocation, FRotator::ZeroRotator, 1.f, 1.f, 0.f, GunFireAttenuation);

	USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp();

	if (WeaponFrag->CharacterFireMontage)
	{
		if (UAnimInstance* CharAnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr)
		{
			const float FireInterval = 60.f / FMath::Max(WeaponFrag->RoundsPerMinute, 1.f);
			const float MontageLength = WeaponFrag->CharacterFireMontage->GetPlayLength();
			float PlayRate = MontageLength / FMath::Max(FireInterval, KINDA_SMALL_NUMBER);
			PlayRate = FMath::Clamp(PlayRate, 1.f, 3.f);

			CharAnimInst->Montage_Play(WeaponFrag->CharacterFireMontage, PlayRate);
		}
	}

	if (WeaponFrag->WeaponFireMontage && WeaponMesh)
	{
		if (UAnimInstance* WeaponAnimInst = WeaponMesh->GetAnimInstance())
		{
			const float FireInterval = 60.f / FMath::Max(WeaponFrag->RoundsPerMinute, 1.f);
			const float MontageLength = WeaponFrag->WeaponFireMontage->GetPlayLength();
			float PlayRate = MontageLength / FMath::Max(FireInterval, KINDA_SMALL_NUMBER);
			PlayRate = FMath::Clamp(PlayRate, 1.f, 3.f);

			WeaponAnimInst->Montage_Play(WeaponFrag->WeaponFireMontage, PlayRate);
		}
	}

	if (WeaponFrag->MuzzleFlashFX && WeaponMesh && WeaponFrag->MuzzleSocketName != NAME_None)
	{
		UNiagaraFunctionLibrary::SpawnSystemAttached(WeaponFrag->MuzzleFlashFX, WeaponMesh, WeaponFrag->MuzzleSocketName, FVector::ZeroVector, FRotator::ZeroRotator, EAttachLocation::SnapToTarget, true);
	}

	if (WeaponFrag->ShellEjectFX && WeaponMesh
		&& WeaponFrag->ShellEjectSocketName != NAME_None
		&& WeaponMesh->DoesSocketExist(WeaponFrag->ShellEjectSocketName))
	{
		const FTransform EjectXf = WeaponMesh->GetSocketTransform(WeaponFrag->ShellEjectSocketName);

		UNiagaraComponent* ShellComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), WeaponFrag->ShellEjectFX, EjectXf.GetLocation(), EjectXf.Rotator(), FVector::OneVector, true, false);

		if (ShellComp)
		{
			if (WeaponFrag->ShellEjectMesh)
			{
				ShellComp->SetVariableStaticMesh(TEXT("ShellEjectStaticMesh"), WeaponFrag->ShellEjectMesh);
			}
			ShellComp->Activate(true);
		}
	}
}

void APlayerCharacter::PlayPunchMontage(UAnimMontage* MontageToPlay)
{
	UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (MontageToPlay && AnimInst)
	{
		AnimInst->Montage_Play(MontageToPlay, 1.f);
	}

	bIsPunching = true;
	const float HoldTime = MontageToPlay ? MontageToPlay->GetPlayLength() : 0.5f;

	TWeakObjectPtr<APlayerCharacter> WeakThis(this);
	GetWorldTimerManager().SetTimer(PunchMontageTimerHandle, [WeakThis]()
	{
		if (WeakThis.IsValid())
		{
			WeakThis->bIsPunching = false;
		}
	}, HoldTime, false);
}

void APlayerCharacter::Multicast_PlayPunchMontage_Implementation(UAnimMontage* MontageToPlay)
{

	if (GetLocalRole() != ROLE_Authority && IsLocallyControlled()) return;
	PlayPunchMontage(MontageToPlay);
}

void APlayerCharacter::Multicast_PlayClimbMontage_Implementation(UAnimMontage* Montage)
{
	if (IsLocallyControlled()) return;
	if (!Montage) return;

	if (UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr)
	{
		ActiveClimbMontage = Montage;
		AnimInst->Montage_Play(Montage, 1.f);
	}
}

void APlayerCharacter::PlayHealMontageLocal(UAnimMontage* MontageToPlay)
{
	UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (MontageToPlay && AnimInst)
	{
		AnimInst->Montage_Play(MontageToPlay, 1.f);
	}
}

void APlayerCharacter::Multicast_PlayHealMontage_Implementation(UAnimMontage* MontageToPlay)
{

	if (GetLocalRole() != ROLE_Authority && IsLocallyControlled()) return;
	PlayHealMontageLocal(MontageToPlay);
}

void APlayerCharacter::SetHealing(bool bNew)
{
	if (bIsHealing == bNew) return;
	bIsHealing = bNew;
	ApplyCharacterGait();
}

void APlayerCharacter::OnRep_IsHealing()
{
	ApplyCharacterGait();
}

void APlayerCharacter::Multicast_PlayImpactFX_Implementation(FVector ImpactPoint, FVector ImpactNormal, UNiagaraSystem* ImpactFX, UMaterialInterface* BulletHoleDecal, float BulletHoleSize, float BulletHoleLifeSpan)
{
	if (ImpactFX)
	{
		FRotator SpawnRotation = (-ImpactNormal).Rotation();
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ImpactFX, ImpactPoint, SpawnRotation);
	}

	if (BulletHoleDecal)
	{

		const FVector DecalLoc = ImpactPoint + ImpactNormal * 0.5f;
		FRotator DecalRot = (-ImpactNormal).Rotation();
		DecalRot.Roll = FMath::FRandRange(0.f, 360.f);
		const float Size = BulletHoleSize > 0.f ? BulletHoleSize : 10.f;
		UGameplayStatics::SpawnDecalAtLocation(GetWorld(), BulletHoleDecal, FVector(Size), DecalLoc, DecalRot, BulletHoleLifeSpan);
	}
}

void APlayerCharacter::Multicast_PlayBloodImpact_Implementation(FVector_NetQuantize ImpactPoint, FVector_NetQuantizeNormal ImpactNormal, float Scale)
{
	const FVector Point = ImpactPoint;
	const FVector Normal = FVector(ImpactNormal);
	const float SizeScale = FMath::Max(0.1f, Scale);

	if (BloodImpactFX)
	{
		const FVector RefAxis = FMath::Abs(Normal.Z) < 0.9f ? FVector::UpVector : FVector::RightVector;
		const FVector TangentA = FVector::CrossProduct(Normal, RefAxis).GetSafeNormal();
		const FVector TangentB = FVector::CrossProduct(Normal, TangentA).GetSafeNormal();

		const int32 BurstCount = FMath::Clamp(BloodBurstCount, 1, 24);
		const float Spread = FMath::Max(0.f, BloodBurstSpread);
		const float MinScale = FMath::Min(BloodScaleRange.X, BloodScaleRange.Y);
		const float MaxScale = FMath::Max(BloodScaleRange.X, BloodScaleRange.Y);

		for (int32 BurstIdx = 0; BurstIdx < BurstCount; ++BurstIdx)
		{
			const FVector BurstOffset = TangentA * FMath::FRandRange(-Spread, Spread)
				+ TangentB * FMath::FRandRange(-Spread, Spread)
				+ Normal * FMath::FRandRange(0.f, Spread * 0.5f);

			FRotator SpawnRotation = (-Normal).Rotation();
			SpawnRotation.Roll = FMath::FRandRange(0.f, 360.f);

			const float FinalScale = SizeScale * FMath::FRandRange(MinScale, MaxScale);
			if (UNiagaraComponent* Comp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), BloodImpactFX, Point + BurstOffset, SpawnRotation, FVector(FinalScale)))
			{
				Comp->SetVectorParameter(TEXT("ImpactNormal"), Normal);
				Comp->SetFloatParameter(TEXT("ImpactScale"), FinalScale);

				if (BloodOverrideMaterial)
				{
					const int32 NumMats = Comp->GetNumMaterials();
					for (int32 MatIdx = 0; MatIdx < NumMats; ++MatIdx)
					{
						const UMaterialInterface* CurMat = Comp->GetMaterial(MatIdx);
						const FString CurName = CurMat ? CurMat->GetPathName() : FString();

						const bool bIsSpriteSlot = CurName.Contains(TEXT("BurstSmoke"))
							|| CurName.Contains(TEXT("HitFlash"))
							|| CurName.Contains(TEXT("Burst"))
							|| CurName.Contains(TEXT("Piece"));

						if (bForceOverrideAllBloodSlots || bIsSpriteSlot)
						{
							Comp->SetMaterial(MatIdx, BloodOverrideMaterial);
						}
					}
				}
			}
		}
	}

	if (BloodImpactSound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), BloodImpactSound, Point);
	}

	if (BloodDecalMaterial)
	{
		const FVector DecalLoc = Point + Normal * 0.5f;
		FRotator DecalRot = (-Normal).Rotation();
		DecalRot.Roll = FMath::FRandRange(0.f, 360.f);
		UGameplayStatics::SpawnDecalAtLocation(GetWorld(), BloodDecalMaterial, BloodDecalSize * SizeScale, DecalLoc, DecalRot, BloodDecalLifeSpan);
	}
}

void APlayerCharacter::Multicast_PlaySwitchWeaponMontage_Implementation(UAnimMontage* MontageToPlay, float PlayRate)
{
	UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!MontageToPlay || !AnimInst) return;

	const float SafetyTime = FMath::Max(MontageToPlay->GetPlayLength(), 0.5f) + 0.5f;
	GetWorldTimerManager().ClearTimer(WeaponSwitchSafetyTimerHandle);
	TWeakObjectPtr<APlayerCharacter> WeakThis(this);
	GetWorldTimerManager().SetTimer(WeaponSwitchSafetyTimerHandle, [WeakThis]()
	{
		APlayerCharacter* Self = WeakThis.Get();
		if (!Self) return;
		if (Self->bIsSwitchingWeapon || Self->bPendingHeldWeaponRefresh)
		{
			Self->PendingHeldSlotProcessing = false;
			Self->bPendingHeldWeaponRefresh = false;
			Self->ClearPendingOldHeldMesh();
			Self->bIsSwitchingWeapon = false;
			Self->CurrentSwitchWeaponMontage = nullptr;
			Self->RefreshWeaponVisuals();
			Self->UpdateCharacterHeldSlotAnimLayer();
		}
	}, SafetyTime, false);

	if (AnimInst->Montage_IsPlaying(MontageToPlay))
	{
		return;
	}

	if (PlayRate >= 0.f) AnimInst->Montage_Play(MontageToPlay, PlayRate);
	else
	{
		const float Len = MontageToPlay->GetPlayLength();
		AnimInst->Montage_Play(MontageToPlay, PlayRate, EMontagePlayReturnType::MontageLength, FMath::Max(Len - 0.01f, 0.f));
	}

	AnimInst->OnMontageBlendingOut.RemoveDynamic(this, &APlayerCharacter::OnSwitchWeaponMontageBlendOut);
	AnimInst->OnMontageBlendingOut.AddDynamic(this, &APlayerCharacter::OnSwitchWeaponMontageBlendOut);
	AnimInst->OnMontageEnded.RemoveDynamic(this, &APlayerCharacter::OnSwitchWeaponMontageEnded);
	AnimInst->OnMontageEnded.AddDynamic(this, &APlayerCharacter::OnSwitchWeaponMontageEnded);
}

void APlayerCharacter::Server_StartReload_Implementation(UAnimMontage* MontageToPlay)
{
	if (!MontageToPlay) return;

	int32 SlotIndex = GetCurrentWeaponSlotIndex();
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	UBackpackItemInstance* WeaponItem = (Comp && SlotIndex != -1) ? Comp->GetWeaponSlotItem(SlotIndex) : nullptr;
	if (!Comp || !WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag) return;

	{
		int32 ServerCurrentAmmo = 0;
		int32 ServerMaxMag = WeaponFrag->MagazineSize;
		for (const FItemAttribute& Attr : WeaponItem->ItemAttributes)
		{
			if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo) ServerCurrentAmmo = FMath::RoundToInt(Attr.Value);
			else if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_MagazineSize) ServerMaxMag = FMath::RoundToInt(Attr.Value);
		}
		if (ServerCurrentAmmo >= ServerMaxMag)
		{
			return;
		}
	}

	bool bHasAmmo = false;
	for (UBackpackItemInstance* Item : Comp->GetBackpackItems())
	{
		if (!Item || !Item->Definition || Item->Definition->ItemType != EItemType::Ammo) continue;
		UBackpackItemFragment_Ammo* AmmoFrag = Cast<UBackpackItemFragment_Ammo>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(Item->Definition->GetClass(), UBackpackItemFragment_Ammo::StaticClass()));
		if (AmmoFrag && AmmoFrag->AmmoType == WeaponFrag->WeaponAmmoType && Item->Quantity > 0) { bHasAmmo = true; break; }
	}
	if (!bHasAmmo && !IsUnlimitedAmmoLevel()) return;

	Multicast_PlayReloadMontage(MontageToPlay);
}

void APlayerCharacter::Server_ToggleFireMode_Implementation()
{
	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	if (SlotIndex == -1) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag || WeaponFrag->SupportedFireModes.Num() <= 1) return;

	EWeaponFireMode CurrentMode = GetCurrentFireMode(WeaponItem, WeaponFrag);
	int32 CurrentIndex = WeaponFrag->SupportedFireModes.IndexOfByKey(CurrentMode);
	if (CurrentIndex == INDEX_NONE) CurrentIndex = 0;
	int32 NextIndex = (CurrentIndex + 1) % WeaponFrag->SupportedFireModes.Num();
	EWeaponFireMode NextMode = WeaponFrag->SupportedFireModes[NextIndex];

	bool bFoundTag = false;
	for (FItemAttribute& Attr : WeaponItem->ItemAttributes)
	{
		if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentFireMode)
		{
			Attr.Value = static_cast<float>(NextMode);
			bFoundTag = true;
			break;
		}
	}
	if (!bFoundTag)
	{
		FItemAttribute NewAttr;
		NewAttr.Tag = PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentFireMode;
		NewAttr.Value = static_cast<float>(NextMode);
		WeaponItem->ItemAttributes.Add(NewAttr);
	}
	WeaponItem->ItemAttributes = WeaponItem->ItemAttributes;
	Comp->OnInventoryChanged.Broadcast();
	if (WeaponFrag->SwitchFireModeMontage) Multicast_PlaySwitchFireModeMontage(WeaponFrag->SwitchFireModeMontage);
}

void APlayerCharacter::Multicast_PlaySwitchFireModeMontage_Implementation(UAnimMontage* MontageToPlay)
{
	if (!MontageToPlay) return;

	UAnimInstance* AnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
	if (!AnimInst)
	{
		bIsTogglingFireMode = false;
		return;
	}

	GetWorldTimerManager().ClearTimer(FireModeLockTimerHandle);
	bIsTogglingFireMode = true;
	AnimInst->Montage_Play(MontageToPlay);
	AnimInst->OnMontageEnded.RemoveDynamic(this, &APlayerCharacter::OnSwitchFireModeMontageEnded);
	AnimInst->OnMontageEnded.AddDynamic(this, &APlayerCharacter::OnSwitchFireModeMontageEnded);
}

void APlayerCharacter::Server_SetLeanDirection_Implementation(float NewLeanDirection)
{
	LeanInputValue = NewLeanDirection;
	const bool bInAir = GetCharacterMovement() && GetCharacterMovement()->IsFalling();
	CurrentLeanDirection = bInAir ? 0.f : LeanInputValue;
}

void APlayerCharacter::Server_PlaySwitchWeaponMontage_Implementation(UAnimMontage* MontageToPlay, float PlayRate)
{
	Multicast_PlaySwitchWeaponMontage(MontageToPlay, PlayRate);
}

void APlayerCharacter::Client_FireRejected_Implementation()
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	BurstShotsRemaining = 0;

	int32 SlotIndex = GetCurrentWeaponSlotIndex();
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	UBackpackItemInstance* WeaponItem = (Comp && SlotIndex != -1) ? Comp->GetWeaponSlotItem(SlotIndex) : nullptr;
	if (WeaponItem)
	{
		for (FItemAttribute& Attr : WeaponItem->ItemAttributes)
		{
			if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo)
			{
				Attr.Value = 0.f;
				break;
			}
		}
		if (Comp) Comp->OnInventoryChanged.Broadcast();
	}

	UBackpackItemFragment_Weapon* WeaponFrag = (WeaponItem && WeaponItem->Definition)
		? Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()))
		: nullptr;
	if (WeaponFrag && WeaponFrag->EmptySound)
	{
		USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp();
		FVector MuzzleLoc = (WeaponMesh && WeaponFrag->MuzzleSocketName != NAME_None && WeaponMesh->DoesSocketExist(WeaponFrag->MuzzleSocketName)) ? WeaponMesh->GetSocketLocation(WeaponFrag->MuzzleSocketName) : (WeaponMesh ? WeaponMesh->GetComponentLocation() : GetActorLocation());
		UGameplayStatics::PlaySoundAtLocation(this, WeaponFrag->EmptySound, MuzzleLoc, FRotator::ZeroRotator, 1.f, 1.f, 0.f, GunFireAttenuation);
	}
}

void APlayerCharacter::Multicast_PlayImpactSound_Implementation(USoundBase* ImpactSound, const FVector_NetQuantize& Location)
{
	if (!ImpactSound || !GetWorld()) return;

	UGameplayStatics::PlaySoundAtLocation(this, ImpactSound, Location);
}

void APlayerCharacter::PlayPunchSwingSound(USoundBase* SwingSound, const FVector& Location, bool bSkipOwningClient)
{
	if (!SwingSound) return;

	UWorld* World = GetWorld();

	if (!HasAuthority() && IsLocallyControlled() && World && World->GetNetMode() != NM_DedicatedServer)
	{
		UGameplayStatics::PlaySoundAtLocation(this, SwingSound, Location);
	}

	if (HasAuthority())
	{
		Multicast_PlaySwingSound(SwingSound, Location, bSkipOwningClient);
	}
}

void APlayerCharacter::Multicast_PlaySwingSound_Implementation(USoundBase* SwingSound, const FVector_NetQuantize& Location, bool bSkipOwningClient)
{
	if (!SwingSound || !GetWorld()) return;

	if (bSkipOwningClient && IsLocallyControlled() && !HasAuthority()) return;

	UGameplayStatics::PlaySoundAtLocation(this, SwingSound, Location);
}

void APlayerCharacter::Multicast_PlayHitReaction_Implementation(const FVector_NetQuantize& DamageSourceLocation)
{
	if (!GetMesh()) return;

	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (Now - LastHitReactionTime < HitReactionCooldown) return;

	FVector ToSource = FVector(DamageSourceLocation) - GetActorLocation();
	ToSource.Z = 0.f;
	if (ToSource.IsNearlyZero()) return;
	ToSource.Normalize();

	const float ForwardDot = FVector::DotProduct(GetActorForwardVector(), ToSource);
	const float RightDot   = FVector::DotProduct(GetActorRightVector(), ToSource);

	UAnimMontage* MontageToPlay = nullptr;
	if (ForwardDot > 0.5f)       MontageToPlay = HitReactMontage_Front;
	else if (ForwardDot < -0.5f) MontageToPlay = HitReactMontage_Back;
	else if (RightDot > 0.f)     MontageToPlay = HitReactMontage_Right;
	else                         MontageToPlay = HitReactMontage_Left;

	if (!MontageToPlay) return;
	if (bIsReloading) return;

	if (UAnimInstance* AnimInst = GetMesh()->GetAnimInstance())
	{
		AnimInst->Montage_Play(MontageToPlay);
		LastHitReactionTime = Now;
	}

	if (IsLocallyControlled() && HitCameraShakeClass)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			PC->ClientStartCameraShake(HitCameraShakeClass);
		}
	}
}

EInputMethod APlayerCharacter::GetInputMethodSetting(EToggleableInputAction Action) const
{
	if (const UGameInstance* GameInstance = GetGameInstance())
	{
		if (const USettingsSubsystem* Settings = GameInstance->GetSubsystem<USettingsSubsystem>())
		{
			return Settings->GetInputMethod(Action);
		}
	}
	return EInputMethod::Toggle;
}

void APlayerCharacter::OnCrouch(const FInputActionValue& Value)
{
	if (GetInputMethodSetting(EToggleableInputAction::Crouch) == EInputMethod::Hold)
	{
		if (CharacterStance == ECharacterStance::Crouch) return;
		CharacterStance = ECharacterStance::Crouch;
		Crouch();
	}
	else
	{
		if (CharacterStance == ECharacterStance::Crouch) { CharacterStance = ECharacterStance::Stand; UnCrouch(); }
		else { CharacterStance = ECharacterStance::Crouch; Crouch(); }
	}
	Server_SetCharacterStance(CharacterStance);
	ApplyCharacterGait();
}

void APlayerCharacter::OnCrouchCompleted(const FInputActionValue& Value)
{
	if (GetInputMethodSetting(EToggleableInputAction::Crouch) != EInputMethod::Hold) return;
	if (CharacterStance != ECharacterStance::Crouch) return;

	CharacterStance = ECharacterStance::Stand;
	UnCrouch();
	Server_SetCharacterStance(CharacterStance);
	ApplyCharacterGait();
}

void APlayerCharacter::OnJump(const FInputActionValue& Value)
{
	if (CharacterStance == ECharacterStance::Crouch)
	{
		CharacterStance = ECharacterStance::Stand;
		Server_SetCharacterStance(CharacterStance);
		ApplyCharacterGait();
		UnCrouch();
		return;
	}
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (ASC && ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(PUBGGameplayTag::PUBG_Ability_Movement_ClimbVault))) return;
	Jump();
}

void APlayerCharacter::OnLook(const FInputActionValue& Value)
{
	if (LifeState == ECharacterLifeState::Dead) return;

	FVector2D Vector = Value.Get<FVector2D>();

	float Scale = 0.5f;
	float VerticalScale = 1.f;
	bool bInvertY = false;
	if (const UGameInstance* GameInstance = GetGameInstance())
	{
		if (const USettingsSubsystem* Settings = GameInstance->GetSubsystem<USettingsSubsystem>())
		{
			Scale *= Settings->GetEffectiveSensitivity(bIsADS, bIsAiming);
			VerticalScale = Settings->GetVerticalSensitivityMultiplier();
			bInvertY = Settings->IsInvertMouseY();
		}
	}

	AddControllerPitchInput((bInvertY ? 1.f : -1.f) * Vector.Y * Scale * VerticalScale);
	AddControllerYawInput(Vector.X * Scale);
}

void APlayerCharacter::OnMove(const FInputActionValue& Value)
{
	FVector2D Vector = Value.Get<FVector2D>();
	if (Vector.SizeSquared() > 1.f) Vector.Normalize();

	if (Vector.SizeSquared() > 0.01f && bAutoMoveEnabled)
	{
		bAutoMoveEnabled = false;
		bWantsToSprint = false;
		if (CharacterGait == ECharacterGait::Sprint)
		{
			CharacterGait = ECharacterGait::Jog;
			Server_SetCharacterGait(CharacterGait);
			ApplyCharacterGait();
		}
	}

	AddMovementInput(GetActorForwardVector(), Vector.Y);
	AddMovementInput(GetActorRightVector(), Vector.X);
}

void APlayerCharacter::OnSprint(const FInputActionInstance& Value)
{
	if (CharacterGait == ECharacterGait::Walk) return;

	auto ExitAimForSprint = [this]()
	{
		if (!bIsADS && !bIsAiming && !bIsSoftAiming) return;

		GetWorldTimerManager().ClearTimer(AimHoldTimer);
		bIsADS = false;
		bIsAiming = false;
		bIsSoftAiming = false;
		ApplyCameraState();
		Server_SetAiming(false);
		ApplyCharacterGait();
	};

	if (GetInputMethodSetting(EToggleableInputAction::Sprint) == EInputMethod::Toggle)
	{
		if (Value.GetTriggerEvent() == ETriggerEvent::Started)
		{
			bWantsToSprint = !bWantsToSprint;
			if (bWantsToSprint)
			{
				ExitAimForSprint();
			}
			if (!bWantsToSprint && CharacterGait == ECharacterGait::Sprint)
			{
				CharacterGait = ECharacterGait::Jog;
				Server_SetCharacterGait(CharacterGait);
				ApplyCharacterGait();
			}
		}
		return;
	}

	if (Value.GetTriggerEvent() == ETriggerEvent::Started)
	{
		bWantsToSprint = true;
		ExitAimForSprint();
	}
	else if (Value.GetTriggerEvent() == ETriggerEvent::Completed || Value.GetTriggerEvent() == ETriggerEvent::Canceled)
	{
		if (bAutoMoveEnabled) return;

		bWantsToSprint = false;
		if (CharacterGait == ECharacterGait::Sprint)
		{
			CharacterGait = ECharacterGait::Jog;
			Server_SetCharacterGait(CharacterGait);
			ApplyCharacterGait();
		}
	}
}

void APlayerCharacter::OnSwitchHeld(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	if (bIsCookingGrenade)
	{
		bIsCookingGrenade = false;
		HideGrenadeTrajectory();
	}

	float Number = Value.Get<float>();

	ECharacterHeldSlot NewSlot = ECharacterHeldSlot::Unarmed;
	int32 SlotIndex = -1;
	if (Number == 1.f) { NewSlot = ECharacterHeldSlot::Primary1;  SlotIndex = 0; }
	else if (Number == 2.f) { NewSlot = ECharacterHeldSlot::Primary2;  SlotIndex = 1; }
	else if (Number == 3.f) { NewSlot = ECharacterHeldSlot::Secondary; SlotIndex = 2; }
	else if (Number == 4.f) { NewSlot = ECharacterHeldSlot::Melee;     SlotIndex = 3; }
	else if (Number == 5.f) { NewSlot = ECharacterHeldSlot::Throwable; SlotIndex = 4; }

	if (SlotIndex == -1) return;
	if (CharacterHeldSlot == NewSlot) return;
	if (bIsSwitchingWeapon) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	if (!Comp->GetWeaponSlotItem(SlotIndex)) return;

	ResetWeaponRuntimeState();
	if (GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->Montage_Stop(0.2f);
	}

	BeginSwitchWeapon(NewSlot);
}

void APlayerCharacter::OnTogglePerspective(const FInputActionValue& Value)
{
	if (bIsADS) return;

	if (FirstPersonCamera->IsActive()) { FirstPersonCamera->SetActive(false); ThirdPersonCamera->SetActive(true); PersonHead->SetOwnerNoSee(false); }
	else { FirstPersonCamera->SetActive(true); ThirdPersonCamera->SetActive(false); PersonHead->SetOwnerNoSee(true); }
}

void APlayerCharacter::OnToggleBackpack(const FInputActionValue& Value)
{

	AGlobalPlayerController* GPC = Cast<AGlobalPlayerController>(GetController());
	if (GPC && GPC->IsSpectating()) return;
	if (LifeState == ECharacterLifeState::Dead) return;

	ToggleBackpackUI();
}

void APlayerCharacter::ToggleBackpackUI()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalController()) return;
	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || BackpackWidgetClass.IsNull()) return;
	FGameplayTag MenuTag = PUBGGameplayTag::PUBG_UI_Stack_Menu;
	TSubclassOf<UBaseCommonActivatableWidget> BackpackClass = BackpackWidgetClass.LoadSynchronous();
	if (UISub->IsWidgetActiveInStack(MenuTag, BackpackClass)) { if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(MenuTag)) TopWidget->DeactivateWidget(); }
	else
	{
		if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(MenuTag)) TopWidget->DeactivateWidget();

		bIsHoldingFire = false;
		GetWorldTimerManager().ClearTimer(FireTimerHandle);
		BurstShotsRemaining = 0;

		UISub->PushSoftWidgetToStackAsync(MenuTag, BackpackWidgetClass, [](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
	}
}

void APlayerCharacter::OnToggleMap(const FInputActionValue& Value)
{
	if (LifeState == ECharacterLifeState::Dead) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalController()) return;

	ToggleMapUI();
}

void APlayerCharacter::ToggleMapUI()
{
	if (UGameplayStatics::GetCurrentLevelName(this) == TEXT("Test")) return;

	AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS || !GS->GameModeClass || !GS->GameModeClass->IsChildOf(APlayGameMode::StaticClass())) return;

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub || MapWidgetClass.IsNull()) return;
	FGameplayTag MenuTag = PUBGGameplayTag::PUBG_UI_Stack_Menu;
	TSubclassOf<UBaseCommonActivatableWidget> MapClass = MapWidgetClass.LoadSynchronous();
	if (UISub->IsWidgetActiveInStack(MenuTag, MapClass)) { if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(MenuTag)) TopWidget->DeactivateWidget(); }
	else
	{
		if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(MenuTag)) TopWidget->DeactivateWidget();
		UISub->PushSoftWidgetToStackAsync(MenuTag, MapWidgetClass, [](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
	}
}

void APlayerCharacter::OnToggleSystemMenu(const FInputActionValue& Value)
{

	const bool bDead = (LifeState == ECharacterLifeState::Dead);

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalController()) return;
	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub) return;

	const AGlobalPlayerController* GlobalPC = Cast<AGlobalPlayerController>(PC);
	const bool bZombiePause = GlobalPC && GlobalPC->IsZombieMode() && GetWorld() && GetWorld()->GetNetMode() == NM_Standalone;

	if (UActivatableWidget_AmmoDrop* Dialog = UActivatableWidget_AmmoDrop::GetActiveDialog())
	{
		Dialog->CloseDialog();
		return;
	}

	FGameplayTag MenuTag = PUBGGameplayTag::PUBG_UI_Stack_Menu;

	if (GlobalPC && GlobalPC->IsInMatchWaiting())
	{
		if (UBaseCommonActivatableWidget* Top = UISub->GetTopWidgetInStack(MenuTag))
		{
			if (Top->IsA<UActivatableWidget_SystemMenu>())
			{
				Top->DeactivateWidget();
				return;
			}
		}
		if (SystemMenuWidgetClass.IsNull()) return;
		UISub->PushSoftWidgetToStackAsync(MenuTag, SystemMenuWidgetClass,
			[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget) {});
		return;
	}

	if (UBaseCommonActivatableWidget* TopWidget = UISub->GetTopWidgetInStack(MenuTag))
	{

		if (bDead)
		{
			if (UActivatableWidget_DeathScreen* DeathScreen = Cast<UActivatableWidget_DeathScreen>(TopWidget))
			{
				DeathScreen->ReturnToLobby();
				return;
			}
		}

		if (UActivatableWidget_ChickenDinner* Dinner = Cast<UActivatableWidget_ChickenDinner>(TopWidget))
		{
			Dinner->ReturnToLobby();
			return;
		}
		const bool bClosingSystemMenu = TopWidget->IsA<UActivatableWidget_SystemMenu>();
		TopWidget->DeactivateWidget();
		if (bClosingSystemMenu && bZombiePause)
		{
			UGameplayStatics::SetGamePaused(this, false);
		}
		return;
	}

	if (SystemMenuWidgetClass.IsNull()) return;

	bIsHoldingFire = false;
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	BurstShotsRemaining = 0;

	TWeakObjectPtr<APlayerCharacter> WeakThis(this);
	UISub->PushSoftWidgetToStackAsync(MenuTag, SystemMenuWidgetClass,
		[WeakThis, bZombiePause](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget)
		{
			if (State == EAsyncPushWidgetState::AfterPush && bZombiePause && WeakThis.IsValid())
			{
				UGameplayStatics::SetGamePaused(WeakThis.Get(), true);
			}
		});
}

void APlayerCharacter::OnToggleLobbyMenu(const FInputActionValue& Value)
{
	if (LifeState == ECharacterLifeState::Dead) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalController()) return;

	AGameStateBase* GS = GetWorld() ? GetWorld()->GetGameState() : nullptr;
	if (!GS || !GS->GameModeClass || !GS->GameModeClass->IsChildOf(ALobbyGameMode::StaticClass())) return;

	UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this);
	if (!UISub) return;

	FGameplayTag MenuTag = PUBGGameplayTag::PUBG_UI_Stack_Menu;
	if (UISub->GetTopWidgetInStack(MenuTag))
	{
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		PC->SetShowMouseCursor(false);
		UISub->ClearStack(MenuTag);
		return;
	}

	bool bInParty = (GetWorld()->GetNetMode() == NM_Client) || GS->PlayerArray.Num() > 1;
	if (!bInParty)
	{
		if (const UOnlineSessionSubsystem* OnlineSub = UOnlineSessionSubsystem::Get(this))
		{
			bInParty = OnlineSub->IsAdvertising() && !OnlineSub->IsHostingMatchPool();
		}
	}
	if (bInParty)
	{
		static const FSoftClassPath WaitingRoomPath(TEXT("/Game/PUBG/Blueprint/UI/WBP_ActivatableWidget_WaitingRoom.WBP_ActivatableWidget_WaitingRoom_C"));
		UISub->PushSoftWidgetToStackAsync(MenuTag, TSoftClassPtr<UBaseCommonActivatableWidget>(WaitingRoomPath),
			[](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
		return;
	}

	if (LobbyMenuWidgetClass.IsNull()) return;

	UISub->PushSoftWidgetToStackAsync(MenuTag, LobbyMenuWidgetClass, [](EAsyncPushWidgetState State, UBaseCommonActivatableWidget* Widget){});
}

void APlayerCharacter::OnWalk(const FInputActionInstance& Value)
{
	if (Value.GetTriggerEvent() == ETriggerEvent::Started) { CharacterGait = ECharacterGait::Walk; Server_SetCharacterGait(CharacterGait); ApplyCharacterGait(); }
	else if (Value.GetTriggerEvent() == ETriggerEvent::Canceled || Value.GetTriggerEvent() == ETriggerEvent::Completed)
	{
		if (CharacterGait == ECharacterGait::Walk) { CharacterGait = ECharacterGait::Jog; Server_SetCharacterGait(CharacterGait); ApplyCharacterGait(); }
	}
}

void APlayerCharacter::OnFire(const FInputActionInstance& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	const ETriggerEvent Event = Value.GetTriggerEvent();
	const bool bStarted = Event == ETriggerEvent::Started;
	const bool bResumeFullAuto = Event == ETriggerEvent::Triggered && bIsHoldingFire && !GetWorldTimerManager().IsTimerActive(FireTimerHandle);

	if (bStarted || bResumeFullAuto)
	{
		if (CharacterHeldSlot == ECharacterHeldSlot::Throwable)
		{
			if (bStarted) BeginCookGrenade();
			return;
		}

		if (!IsHoldingFireArm())
		{
			if (bStarted)
			{
				if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
				{
					ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(PUBGGameplayTag::PUBG_Ability_Combat_Punch));
				}
			}
			return;
		}

		if (bIsClimbing || bIsReloading || bIsTogglingFireMode || bIsSwitchingWeapon) return;
		if (CharacterGait == ECharacterGait::Sprint) { CharacterGait = ECharacterGait::Jog; Server_SetCharacterGait(CharacterGait); ApplyCharacterGait(); }

		bIsHoldingFire = true;

		int32 SlotIndex = -1;
		if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
		else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
		else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
		if (SlotIndex == -1) return;

		APlayerState* PS = GetPlayerState();
		UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
		if (!Comp) return;
		UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
		if (!WeaponItem || !WeaponItem->Definition) return;

		UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
		if (!WeaponFrag) return;

		if (GetHeldCurrentAmmo() <= 0)
		{
			bIsHoldingFire = false;
			if (!TryStartReload()) PlayDryFireSound();
			return;
		}

		EWeaponFireMode CurrentMode = GetCurrentFireMode(WeaponItem, WeaponFrag);
		float FireInterval = 60.f / FMath::Max(WeaponFrag->RoundsPerMinute, 1.f);

		if (CurrentMode == EWeaponFireMode::SemiAuto)
		{
			if (bStarted) FireOneShot();
		}
		else if (CurrentMode == EWeaponFireMode::FullAuto)
		{
			FireOneShot();
			if (bIsHoldingFire && !bIsReloading)
			{
				GetWorldTimerManager().SetTimer(FireTimerHandle, this, &APlayerCharacter::FireOneShot, FireInterval, true);
			}
		}
		else if (CurrentMode == EWeaponFireMode::Burst && bStarted)
		{
			if (BurstShotsRemaining <= 0)
			{
				BurstShotsRemaining = 3;
				FireOneShot();
				BurstShotsRemaining--;
				GetWorldTimerManager().SetTimer(FireTimerHandle, this, &APlayerCharacter::FireBurstShot, FireInterval, false);
			}
		}
	}
	else if (Event == ETriggerEvent::Completed || Event == ETriggerEvent::Canceled)
	{
		if (bIsCookingGrenade)
		{
			ReleaseGrenade();
		}

		bIsHoldingFire = false;
		GetWorldTimerManager().ClearTimer(FireTimerHandle);
	}
}

void APlayerCharacter::OnAim(const FInputActionInstance& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	if (CharacterHeldSlot == ECharacterHeldSlot::Throwable)
	{
		if (Value.GetTriggerEvent() == ETriggerEvent::Started)
		{
			ToggleThrowMode();
		}
		return;
	}

	if (!IsHoldingFireArm()) return;

	if (CharacterGait == ECharacterGait::Sprint || bWantsToSprint)
	{
		bWantsToSprint = false;
		if (CharacterGait == ECharacterGait::Sprint)
		{
			CharacterGait = ECharacterGait::Jog;
			Server_SetCharacterGait(CharacterGait);
			ApplyCharacterGait();
		}
	}

	const ETriggerEvent Event = Value.GetTriggerEvent();

	if (GetInputMethodSetting(EToggleableInputAction::Aim) == EInputMethod::Hold)
	{
		if (Event == ETriggerEvent::Started)
		{
			if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
			{
				if (UISub->IsMenuStackActive()) return;
			}

			if (bIsClimbing || bIsReloading || bIsSwitchingWeapon || bIsTogglingFireMode) return;
			if (bIsADS) return;

			bIsADS = true;
			bPreADSFirstPerson = FirstPersonCamera->IsActive();
			bIsAiming = true;
			ApplyCameraState();
			Server_SetAiming(true);
			ApplyCharacterGait();
		}
		else if (Event == ETriggerEvent::Completed || Event == ETriggerEvent::Canceled)
		{
			GetWorldTimerManager().ClearTimer(AimHoldTimer);
			bIsSoftAiming = false;

			if (bIsADS)
			{
				bIsADS = false;
				bIsAiming = false;
				ApplyCameraState();
				Server_SetAiming(false);
				ApplyCharacterGait();
			}
		}
		return;
	}

	if (Event == ETriggerEvent::Started)
	{
		if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
		{
			if (UISub->IsMenuStackActive()) return;
		}

		if (bIsClimbing || bIsReloading || bIsSwitchingWeapon || bIsTogglingFireMode) return;

		TWeakObjectPtr<APlayerCharacter> WeakThis(this);
		GetWorldTimerManager().SetTimer(AimHoldTimer, [WeakThis]()
		{
			APlayerCharacter* Self = WeakThis.Get();
			if (!Self) return;
			if (Self->bIsClimbing || Self->bIsReloading || Self->bIsSwitchingWeapon || Self->bIsTogglingFireMode) return;
			if (!Self->bIsADS)
			{
				Self->bIsSoftAiming = true;
				Self->bIsAiming = true;
				Self->ApplyCameraState();
				Self->Server_SetAiming(true);
				Self->ApplyCharacterGait();
			}
		}, 0.1f, false);
	}
	else if (Event == ETriggerEvent::Completed || Event == ETriggerEvent::Canceled)
	{
		const bool bWasSoftAiming = bIsSoftAiming;
		GetWorldTimerManager().ClearTimer(AimHoldTimer);
		bIsSoftAiming = false;

		if (!bWasSoftAiming && !bIsClimbing && !bIsReloading && !bIsSwitchingWeapon && !bIsTogglingFireMode)
		{
			bIsADS = !bIsADS;
			if (bIsADS) bPreADSFirstPerson = FirstPersonCamera->IsActive();
		}

		bIsAiming = bIsADS;
		ApplyCameraState();
		Server_SetAiming(bIsAiming);
		ApplyCharacterGait();
	}
}

void APlayerCharacter::OnReload(const FInputActionValue& Value)
{
	TryStartReload();
}

bool APlayerCharacter::TryStartReload()
{
	if (LifeState != ECharacterLifeState::Alive) return false;

	if (!IsHoldingFireArm()) return false;
	if (bIsClimbing || bIsTogglingFireMode || bIsSwitchingWeapon) return false;

	if (bIsReloading)
	{
		UAnimInstance* SelfAnimInst = GetMesh() ? GetMesh()->GetAnimInstance() : nullptr;
		if (SelfAnimInst && ActiveReloadMontage && SelfAnimInst->Montage_IsPlaying(ActiveReloadMontage)) return false;
		bIsReloading = false;
		bReloadMagOut = false;
		ReloadingMagSlotIndex = -1;
		ActiveReloadMontage = nullptr;
	}

	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return false;

	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return false;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag || (!WeaponFrag->ReloadMontage && !WeaponFrag->ReloadEmptyMontage)) return false;

	int32 CurrentAmmo = 0, MaxMagazineSize = WeaponFrag->MagazineSize;
	for (const FItemAttribute& Attr : WeaponItem->ItemAttributes)
	{
		if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo) CurrentAmmo = FMath::RoundToInt(Attr.Value);
		else if (Attr.Tag == PUBGGameplayTag::PUBG_BackpackItemInstance_MagazineSize) MaxMagazineSize = FMath::RoundToInt(Attr.Value);
	}
	if (CurrentAmmo >= MaxMagazineSize) return false;

	bool bHasAmmo = false;
	for (UBackpackItemInstance* Item : Comp->GetBackpackItems())
	{
		if (!Item || !Item->Definition || Item->Definition->ItemType != EItemType::Ammo) continue;
		UBackpackItemFragment_Ammo* AmmoFrag = Cast<UBackpackItemFragment_Ammo>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(Item->Definition->GetClass(), UBackpackItemFragment_Ammo::StaticClass()));
		if (AmmoFrag && AmmoFrag->AmmoType == WeaponFrag->WeaponAmmoType && Item->Quantity > 0) { bHasAmmo = true; break; }
	}
	if (!bHasAmmo && !IsUnlimitedAmmoLevel()) return false;

	UAnimMontage* MontageToPlay = (CurrentAmmo <= 0 && WeaponFrag->ReloadEmptyMontage)
		? WeaponFrag->ReloadEmptyMontage
		: WeaponFrag->ReloadMontage;

	if (bIsADS) { bIsADS = false; bIsAiming = false; ApplyCameraState(); Server_SetAiming(false); ApplyCharacterGait(); }
	Server_StartReload(MontageToPlay);
	return true;
}

USoundBase* APlayerCharacter::ResolveDryFireSound() const
{

	if (!CurrentHeldWeaponInstance || !CurrentHeldWeaponInstance->Definition) return nullptr;
	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(
		UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	return WeaponFrag ? WeaponFrag->EmptySound.Get() : nullptr;
}

void APlayerCharacter::PlayDryFireSound()
{

	if (USoundBase* Sound = ResolveDryFireSound())
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound, GetActorLocation());
	}
	Server_PlayDryFireSound();
}

void APlayerCharacter::Server_PlayDryFireSound_Implementation()
{
	Multicast_PlayDryFireSound();
}

void APlayerCharacter::Multicast_PlayDryFireSound_Implementation()
{
	if (IsLocallyControlled()) return;
	if (USoundBase* Sound = ResolveDryFireSound())
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), Sound, GetActorLocation());
	}
}

void APlayerCharacter::OnHolster(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	if (bIsSwitchingWeapon) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;

	ECharacterHeldSlot TargetSlot = ECharacterHeldSlot::Unarmed;

	if (CharacterHeldSlot != ECharacterHeldSlot::Unarmed)
	{
		ResetWeaponRuntimeState();
		if (GetMesh() && GetMesh()->GetAnimInstance())
		{
			GetMesh()->GetAnimInstance()->Montage_Stop(0.2f);
		}

		BeginSwitchWeapon(ECharacterHeldSlot::Unarmed);
	}
	else
	{
		if (!IsSlotOccupied(LastHeldSlot)) return;
		if (LastHeldSlot == ECharacterHeldSlot::Unarmed) return;

		ResetWeaponRuntimeState();
		if (GetMesh() && GetMesh()->GetAnimInstance())
		{
			GetMesh()->GetAnimInstance()->Montage_Stop(0.2f);
		}

		BeginSwitchWeapon(LastHeldSlot);
	}
}

void APlayerCharacter::OnToggleFireMode(const FInputActionValue& Value)
{
	if (CharacterHeldSlot != ECharacterHeldSlot::Primary1 && CharacterHeldSlot != ECharacterHeldSlot::Primary2 && CharacterHeldSlot != ECharacterHeldSlot::Secondary) return;
	if (bIsClimbing || bIsReloading || bIsTogglingFireMode || bIsSwitchingWeapon) return;

	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;
	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	if (!WeaponFrag || WeaponFrag->SupportedFireModes.Num() <= 1) return;

	bIsTogglingFireMode = true;
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	GetWorldTimerManager().SetTimer(FireModeLockTimerHandle, [WeakThis = TWeakObjectPtr<APlayerCharacter>(this)]()
	{
		if (WeakThis.IsValid()) { WeakThis->bIsTogglingFireMode = false; }
	}, 2.0f, false);
	Server_ToggleFireMode();
}

void APlayerCharacter::OnLean(const FInputActionInstance& Value)
{
	if (GetInputMethodSetting(EToggleableInputAction::Lean) == EInputMethod::Toggle)
	{
		if (Value.GetTriggerEvent() != ETriggerEvent::Started) return;

		const float ToggleValue = Value.GetValue().Get<float>();
		if (FMath::IsNearlyZero(ToggleValue)) return;

		LeanInputValue = (CurrentLeanDirection == ToggleValue) ? 0.f : ToggleValue;
		const bool bToggleInAir = GetCharacterMovement() && GetCharacterMovement()->IsFalling();
		CurrentLeanDirection = bToggleInAir ? 0.f : LeanInputValue;

		if (IsLocallyControlled())
		{
			Server_SetLeanDirection(LeanInputValue);
		}
		return;
	}

	float AxisValue = Value.GetValue().Get<float>();

	if (Value.GetTriggerEvent() == ETriggerEvent::Completed)
	{
		AxisValue = 0.f;
	}

	LeanInputValue = AxisValue;
	const bool bInAir = GetCharacterMovement() && GetCharacterMovement()->IsFalling();
	CurrentLeanDirection = bInAir ? 0.f : LeanInputValue;

	if (IsLocallyControlled())
	{
		Server_SetLeanDirection(AxisValue);
	}
}

void APlayerCharacter::OnMovementModeChanged(EMovementMode PrevMovementMode, uint8 PreviousCustomMode)
{
	Super::OnMovementModeChanged(PrevMovementMode, PreviousCustomMode);

	UCharacterMovementComponent* CMC = GetCharacterMovement();
	if (!CMC) return;

	if (CMC->IsFalling())
	{
		CurrentLeanDirection = 0.f;
	}
	else if (PrevMovementMode == MOVE_Falling)
	{
		CurrentLeanDirection = LeanInputValue;
		if (CMC->MovementMode != MOVE_Walking) MaxFallSpeed = 0.f;
	}
}

void APlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	const float FallSpeed = MaxFallSpeed;
	MaxFallSpeed = 0.f;

	if (!HasAuthority()) return;

	if (GetWorld() && GetWorld()->GetAuthGameMode<ALobbyGameMode>()) return;
	if (LifeState != ECharacterLifeState::Alive) return;
	if (FallSpeed <= SafeFallSpeed) return;

	const float Damage = FMath::GetMappedRangeValueClamped(FVector2D(SafeFallSpeed, FatalFallSpeed), FVector2D(0.f, 100.f), FallSpeed);
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (!ASC) return;

	const float MaxHealth = ASC->GetNumericAttribute(UCharacterAttributeSet::GetMaxHealthAttribute());
	const float NewHealth = FMath::Clamp(ASC->GetNumericAttribute(UCharacterAttributeSet::GetHealthAttribute()) - Damage, 0.f, MaxHealth);
	ASC->SetNumericAttributeBase(UCharacterAttributeSet::GetHealthAttribute(), NewHealth);
	if (NewHealth <= 0.f)
	{
		HandleHealthZero();
	}
}

void APlayerCharacter::OnAutoMove(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;
	bAutoMoveEnabled = !bAutoMoveEnabled;

	if (!bAutoMoveEnabled && bWantsToSprint)
	{
		bWantsToSprint = false;
		if (CharacterGait == ECharacterGait::Sprint)
		{
			CharacterGait = ECharacterGait::Jog;
			Server_SetCharacterGait(CharacterGait);
			ApplyCharacterGait();
		}
	}
}

void APlayerCharacter::OnPunch(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	if (const UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		if (Movement->IsFalling() && CharacterHeldSlot == ECharacterHeldSlot::Unarmed)
		{
			return;
		}
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	if (ASC) ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(PUBGGameplayTag::PUBG_Ability_Combat_Punch));
}

void APlayerCharacter::OnUseHeal(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive)
	{
		return;
	}

	if (UUIGameInstanceSubsystem* UISub = UUIGameInstanceSubsystem::Get(this))
	{
		if (UISub->IsMenuStackActive())
		{
			return;
		}
	}

	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	const bool bActivated = ASC && ASC->TryActivateAbilitiesByTag(FGameplayTagContainer(PUBGGameplayTag::PUBG_Ability_HealItem_Bandage));

}

void APlayerCharacter::OnPickup(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalController()) return;

	if (bIsReviving)
	{
		Server_CancelRevive();
		return;
	}

	if (TryStartRevive()) return;

	APickupItem* HitItem = TracePickupItem();
	if (!HitItem) return;

	AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>();
	if (!PS) return;

	if (UBackpackManagerComponent* Manager = PS->FindComponentByClass<UBackpackManagerComponent>())
	{
		Manager->Server_QuickPickupItem(HitItem);
	}
}

void APlayerCharacter::OnMapMarker(const FInputActionValue& Value)
{
	if (LifeState != ECharacterLifeState::Alive) return;

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC || !PC->IsLocalController()) return;

	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	const FVector TraceEnd = ViewLocation + ViewRotation.Vector() * 30000.f;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	FHitResult Hit;
	if (!GetWorld()->LineTraceSingleByChannel(Hit, ViewLocation, TraceEnd, ECC_Visibility, QueryParams)) return;

	if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>())
	{
		const FMapMarkerInfo& Existing = PS->GetMapMarker();
		if (Existing.bHasMarker && FVector::Dist(Existing.Location, Hit.ImpactPoint) <= 500.f)
		{
			PS->Server_ClearMapMarker();
		}
		else
		{
			PS->Server_SetMapMarker(Hit.ImpactPoint);
		}
	}
}

void APlayerCharacter::ApplyCharacterGait()
{
	if (!DT_CharacterGaitSettings) return;

	const bool bUseAimRow = bIsAiming && CharacterGait != ECharacterGait::Sprint;

	FName RowName;
	if (CharacterStance == ECharacterStance::Stand)
	{
		switch (CharacterGait)
		{
		case ECharacterGait::Sprint: RowName = TEXT("StandSprint"); break;
		case ECharacterGait::Jog:    RowName = bUseAimRow ? TEXT("StandJog_Aim") : TEXT("StandJog"); break;
		case ECharacterGait::Walk:   RowName = bUseAimRow ? TEXT("StandWalk_Aim") : TEXT("StandWalk"); break;
		}
	}
	else
	{
		switch (CharacterGait)
		{
		case ECharacterGait::Sprint: RowName = TEXT("CrouchSprint"); break;
		case ECharacterGait::Jog:    RowName = bUseAimRow ? TEXT("CrouchJog_Aim") : TEXT("CrouchJog"); break;
		case ECharacterGait::Walk:   RowName = bUseAimRow ? TEXT("CrouchWalk_Aim") : TEXT("CrouchWalk"); break;
		}
	}

	FCharacterGaitSettings* Settings = DT_CharacterGaitSettings->FindRow<FCharacterGaitSettings>(RowName, TEXT(""));
	if (!Settings) return;

	UCharacterMovementComponent* CMC = GetCharacterMovement();
	if (CharacterStance == ECharacterStance::Stand)
	{
		CMC->MaxWalkSpeed = Settings->MaxWalkSpeed;
	}
	else
	{
		CMC->MaxWalkSpeedCrouched = Settings->MaxWalkSpeed;
	}

	if (bIsHealing)
	{
		if (CharacterStance == ECharacterStance::Stand)
		{
			CMC->MaxWalkSpeed *= HealMoveSpeedMultiplier;
		}
		else
		{
			CMC->MaxWalkSpeedCrouched *= HealMoveSpeedMultiplier;
		}
	}
}

void APlayerCharacter::UpdateCharacterHeldSlotAnimLayer()
{
	if (!CharacterAnimInstance && GetMesh()) CharacterAnimInstance = Cast<UCharacterAnimInstance>(GetMesh()->GetAnimInstance());
	if (!CharacterAnimInstance) return;

	switch (CharacterHeldSlot)
	{
	case ECharacterHeldSlot::Melee: if (CharacterAnimLayerInstance_Melee) CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Melee); break;
	case ECharacterHeldSlot::Primary1: if (CharacterAnimLayerInstance_Rifle) CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Rifle); break;
	case ECharacterHeldSlot::Primary2: if (CharacterAnimLayerInstance_Rifle) CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Rifle); break;
	case ECharacterHeldSlot::Secondary: if (CharacterAnimLayerInstance_Pistol) CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Pistol); break;
	case ECharacterHeldSlot::Throwable:
		if (ThrowMode == EThrowMode::Overhand && CharacterAnimLayerInstance_ThrowableOverhand)
			CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_ThrowableOverhand);
		else if (ThrowMode == EThrowMode::Underhand && CharacterAnimLayerInstance_ThrowableUnderhand)
			CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_ThrowableUnderhand);
		else if (CharacterAnimLayerInstance_Throwable)
			CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Throwable);
		break;
	case ECharacterHeldSlot::Unarmed: if (CharacterAnimLayerInstance_Unarmed && CharacterAnimInstance) CharacterAnimInstance->LinkAnimClassLayers(CharacterAnimLayerInstance_Unarmed); break;
	}
}

void APlayerCharacter::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (APickupItem* Item = Cast<APickupItem>(OtherActor))
	{
		if (GetCapsuleComponent())
		{
			const float FootZ = GetActorLocation().Z - GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			const float ItemZ = Item->GetActorLocation().Z;
			if (ItemZ - FootZ > 120.f || ItemZ - FootZ < -20.f) return;
		}
		if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>())
		{
			if (UBackpackManagerComponent* Manager = PS->FindComponentByClass<UBackpackManagerComponent>()) Manager->AddItemToNearbyPickupItems(Item);
		}
	}
	else if (ADeathBox* Box = Cast<ADeathBox>(OtherActor))
	{
		if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>())
		{
			if (UBackpackManagerComponent* Manager = PS->FindComponentByClass<UBackpackManagerComponent>()) Manager->AddNearbyDeathBox(Box);
		}
	}
}

void APlayerCharacter::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (APickupItem* Item = Cast<APickupItem>(OtherActor))
	{
		if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>())
		{
			if (UBackpackManagerComponent* Manager = PS->FindComponentByClass<UBackpackManagerComponent>()) Manager->RemoveItemFromNearbyPickupItems(Item);
		}
	}
	else if (ADeathBox* Box = Cast<ADeathBox>(OtherActor))
	{
		if (AGlobalPlayerState* PS = GetPlayerState<AGlobalPlayerState>())
		{
			if (UBackpackManagerComponent* Manager = PS->FindComponentByClass<UBackpackManagerComponent>()) Manager->RemoveNearbyDeathBox(Box);
		}
	}
}

void APlayerCharacter::ResetWeaponRuntimeState()
{
	if (IsLocallyControlled())
	{
		if (FMath::Abs(AccumulatedRecoilPitch) > 0.01f) AddControllerPitchInput(AccumulatedRecoilPitch);
		if (FMath::Abs(AccumulatedRecoilYaw) > 0.01f) AddControllerYawInput(-AccumulatedRecoilYaw);
	}

	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	BurstShotsRemaining = 0;
	bIsReloading = false;
	bIsTogglingFireMode = false;
	GetWorldTimerManager().ClearTimer(FireModeLockTimerHandle);
	CurrentRecoilSpread = 0.f;
	LastFireTimeForSpread = -100.f;
	TargetRecoilPitch = 0.f;
	TargetRecoilYaw = 0.f;
	AccumulatedRecoilPitch = 0.f;
	AccumulatedRecoilYaw = 0.f;
	ConsecutiveShots = 0;
	bIsHoldingFire = false;
	bReloadMagOut = false;
	ReloadingMagSlotIndex = -1;

	if (HandMagMeshComp != nullptr)
	{
		HandMagMeshComp->DestroyComponent();
		HandMagMeshComp = nullptr;
	}

	if (USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp())
	{
		if (UAnimInstance* WeaponAnimInst = WeaponMesh->GetAnimInstance())
		{
			WeaponAnimInst->Montage_Stop(0.1f);
		}
	}
}

void APlayerCharacter::PlayPendingEquip()
{
	PendingHeldSlotProcessing = false;

	const ECharacterHeldSlot NewSlot = PendingTargetSlot;
	if (CharacterHeldSlot != NewSlot)
	{
		LastHeldSlot = CharacterHeldSlot;
		CharacterHeldSlot = NewSlot;
	}

	Server_SetCharacterHeldSlot(NewSlot);
	RefreshWeaponVisuals();
	OnWeaponSlotChanged.Broadcast();

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (Comp)
	{
		int32 SlotIndex = -1;
		switch (NewSlot)
		{
		case ECharacterHeldSlot::Primary1:  SlotIndex = 0; break;
		case ECharacterHeldSlot::Primary2:  SlotIndex = 1; break;
		case ECharacterHeldSlot::Secondary: SlotIndex = 2; break;
		case ECharacterHeldSlot::Melee:     SlotIndex = 3; break;
		case ECharacterHeldSlot::Throwable: SlotIndex = 4; break;
		default: break;
		}
		CurrentHeldWeaponInstance = (SlotIndex != -1) ? Comp->GetWeaponSlotItem(SlotIndex) : nullptr;
	}

	if (UAnimMontage* EquipMontage = ResolveEquipMontage(NewSlot))
	{
		CurrentSwitchWeaponMontage = EquipMontage;
		bAttachToHandWhenNotifyFires = true;

		const float PlayRate = (NewSlot == ECharacterHeldSlot::Primary1 || NewSlot == ECharacterHeldSlot::Primary2 || NewSlot == ECharacterHeldSlot::Secondary) ? -1.f : 1.f;

		Multicast_PlaySwitchWeaponMontage(EquipMontage, PlayRate);
		Server_PlaySwitchWeaponMontage(EquipMontage, PlayRate);
	}
	else
	{
		bIsSwitchingWeapon = false;
		CurrentSwitchWeaponMontage = nullptr;
		UpdateCharacterHeldSlotAnimLayer();
	}
}

void APlayerCharacter::BeginSwitchWeapon(ECharacterHeldSlot NewSlot)
{
	if (bIsADS) { bIsADS = false; bIsAiming = false; ApplyCameraState(); Server_SetAiming(false); ApplyCharacterGait(); }

	PendingTargetSlot = NewSlot;
	PendingHeldSlotProcessing = true;
	bIsSwitchingWeapon = true;

	const bool bCurrentHasWeapon = (CharacterHeldSlot != ECharacterHeldSlot::Unarmed);
	UAnimMontage* HolsterMontage = bCurrentHasWeapon ? ResolveEquipMontage(CharacterHeldSlot) : nullptr;

	if (HolsterMontage)
	{
		CurrentSwitchWeaponMontage = HolsterMontage;
		bAttachToHandWhenNotifyFires = false;

		const float HolsterPlayRate = (CharacterHeldSlot == ECharacterHeldSlot::Primary1
			|| CharacterHeldSlot == ECharacterHeldSlot::Primary2
			|| CharacterHeldSlot == ECharacterHeldSlot::Secondary) ? 1.f : -1.f;

		Server_PlaySwitchWeaponMontage(HolsterMontage, HolsterPlayRate);
	}
	else
	{
		PlayPendingEquip();
	}
}

bool APlayerCharacter::IsSlotOccupied(ECharacterHeldSlot Slot) const
{
	if (Slot == ECharacterHeldSlot::Unarmed) return false;

	int32 SlotIndex = -1;
	switch (Slot)
	{
	case ECharacterHeldSlot::Primary1:  SlotIndex = 0; break;
	case ECharacterHeldSlot::Primary2:  SlotIndex = 1; break;
	case ECharacterHeldSlot::Secondary: SlotIndex = 2; break;
	case ECharacterHeldSlot::Melee:     SlotIndex = 3; break;
	case ECharacterHeldSlot::Throwable: SlotIndex = 4; break;
	default: return false;
	}

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	return Comp && Comp->GetWeaponSlotItem(SlotIndex) != nullptr;
}

UStaticMeshComponent* APlayerCharacter::SpawnHandMagMesh(UStaticMesh* MagMesh)
{
	if (!MagMesh || !GetMesh()) return nullptr;
	if (HandMagMeshComp != nullptr) return HandMagMeshComp.Get();

	UStaticMeshComponent* NewComp = NewObject<UStaticMeshComponent>(this);
	NewComp->RegisterComponent();
	NewComp->SetStaticMesh(MagMesh);
	NewComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	NewComp->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("hand_l_socket"));
	HandMagMeshComp = NewComp;
	return NewComp;
}

UStaticMesh* APlayerCharacter::GetHeldMagazineMesh() const
{
	int32 SlotIndex = GetCurrentWeaponSlotIndex();
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	UBackpackItemInstance* WeaponItem = (Comp && SlotIndex != -1) ? Comp->GetWeaponSlotItem(SlotIndex) : nullptr;
	if (!WeaponItem) return nullptr;

	UBackpackItemInstance* MagInst = WeaponItem->GetItemAttachment(EAttachmentSlot::Magazine);
	return (MagInst && MagInst->Definition) ? MagInst->Definition->WorldMesh : nullptr;
}

int32 APlayerCharacter::GetHeldCurrentAmmo() const
{
	int32 SlotIndex = GetCurrentWeaponSlotIndex();
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	UBackpackItemInstance* WeaponItem = (Comp && SlotIndex != -1) ? Comp->GetWeaponSlotItem(SlotIndex) : nullptr;
	if (!WeaponItem) return 0;

	return FMath::RoundToInt(WeaponItem->GetItemAttribute(PUBGGameplayTag::PUBG_BackpackItemInstance_CurrentAmmo));
}

bool APlayerCharacter::IsUnlimitedAmmoLevel() const
{
	const UWorld* World = GetWorld();
	return World && World->GetMapName().Contains(TEXT("Test"));
}

void APlayerCharacter::ClearAttachmentsFromWeaponMesh(USkeletalMeshComponent* WeaponMesh)
{
	if (!IsValid(WeaponMesh)) return;

	TArray<USceneComponent*> AttachedChildren;
	WeaponMesh->GetChildrenComponents(true, AttachedChildren);
	for (USceneComponent* Child : AttachedChildren)
	{
		if (UStaticMeshComponent* SM = Cast<UStaticMeshComponent>(Child))
		{
			SM->DestroyComponent();
		}
	}
}

void APlayerCharacter::ApplyCameraState()
{
	if (bIsADS)
	{
		if (USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp())
		{
			FName SocketToUse = AimCameraSocketName;
			if (CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->GetItemAttachment(EAttachmentSlot::Scope))
			{
				SocketToUse = ScopeAimCameraSocketName;
			}
			if (!WeaponMesh->DoesSocketExist(SocketToUse))
			{
				SocketToUse = AimCameraSocketName;
			}
			if (WeaponMesh->DoesSocketExist(SocketToUse))
			{
				FirstPersonCamera->AttachToComponent(WeaponMesh, FAttachmentTransformRules::KeepWorldTransform, SocketToUse);
			}
		}
		FirstPersonCamera->SetActive(true);
		ThirdPersonCamera->SetActive(false);
		PersonHead->SetOwnerNoSee(true);
	}
	else
	{
		if (FirstPersonCamera->GetAttachParent() != GetMesh())
		{
			FirstPersonCamera->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepWorldTransform, TEXT("Socket_FirstPersonCamera"));
		}
		const bool bForceThirdPerson = (CharacterHeldSlot == ECharacterHeldSlot::Throwable);
		FirstPersonCamera->SetActive(!bForceThirdPerson && bPreADSFirstPerson);
		ThirdPersonCamera->SetActive(bForceThirdPerson || !bPreADSFirstPerson);
		PersonHead->SetOwnerNoSee(!bForceThirdPerson && bPreADSFirstPerson);
	}

	FName RowName = TEXT("TPP");
	if (bIsADS) RowName = TEXT("ADS");
	else if (bIsSoftAiming) RowName = TEXT("HipFire");

	if (!DT_TPPCameraSettings) return;
	if (FTPPCameraSettings* Settings = DT_TPPCameraSettings->FindRow<FTPPCameraSettings>(RowName, TEXT("")))
	{
		TargetArmLength = Settings->TargetArmLength;
		TargetSocketOffset = Settings->SocketOffset;
		TargetFOV = Settings->FOV;
	}
}

APickupItem* APlayerCharacter::TracePickupItem() const
{
	UCameraComponent* ActiveCam = FirstPersonCamera->IsActive() ? FirstPersonCamera : ThirdPersonCamera;
	if (!ActiveCam) return nullptr;

	const FVector Start = ActiveCam->GetComponentLocation();
	const FVector End = Start + ActiveCam->GetForwardVector() * PickupTraceDistance;

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		return Cast<APickupItem>(Hit.GetActor());
	}
	return nullptr;
}

void APlayerCharacter::ToggleThrowMode()
{
	const EThrowMode NewMode = (ThrowMode == EThrowMode::Overhand) ? EThrowMode::Underhand : EThrowMode::Overhand;

	ThrowMode = NewMode;
	UpdateCharacterHeldSlotAnimLayer();
	Server_SetThrowMode(NewMode);
}

void APlayerCharacter::BeginCookGrenade()
{
	if (bIsCookingGrenade || bIsClimbing || bIsReloading || bIsSwitchingWeapon) return;

	UBackpackItemFragment_Throwable* Frag = GetThrowableFrag();
	if (!Frag) return;

	bIsCookingGrenade = true;
	GrenadeCookStartTime = GetWorld()->GetTimeSeconds();

	UAnimMontage* CookMontage = (ThrowMode == EThrowMode::Overhand) ? Frag->CookMontage_Overhand : Frag->CookMontage_Underhand;
	if (CookMontage && GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->Montage_Play(CookMontage);
	}
	Server_PlayGrenadeMontage(CookMontage);
}

void APlayerCharacter::ReleaseGrenade()
{
	if (!bIsCookingGrenade) return;
	bIsCookingGrenade = false;
	HideGrenadeTrajectory();

	UBackpackItemFragment_Throwable* Frag = GetThrowableFrag();
	if (!Frag) return;

	UAnimMontage* ThrowMontage = (ThrowMode == EThrowMode::Overhand) ? Frag->ThrowMontage_Overhand : Frag->ThrowMontage_Underhand;
	if (ThrowMontage && GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->Montage_Play(ThrowMontage);
	}
	Server_PlayGrenadeMontage(ThrowMontage);

	const float GrenadeAO_Yaw = FRotator::NormalizeAxis(GetControlRotation().Yaw - GetActorRotation().Yaw);
	const FVector Dir = FRotationMatrix(FRotator(GetControlRotation().Pitch, GetActorRotation().Yaw + GrenadeAO_Yaw, 0.f)).GetUnitAxis(EAxis::X);
	Server_ThrowGrenade(Dir, Frag->FuseTime);
}

UBackpackItemFragment_Throwable* APlayerCharacter::GetThrowableFrag() const
{
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return nullptr;

	UBackpackItemInstance* Item = Comp->GetWeaponSlotItem(4);
	if (!Item || !Item->Definition) return nullptr;

	return Cast<UBackpackItemFragment_Throwable>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(Item->Definition->GetClass(), UBackpackItemFragment_Throwable::StaticClass()));
}

void APlayerCharacter::UpdateGrenadeTrajectory()
{
	if (!IsLocallyControlled()) return;

	UBackpackItemFragment_Throwable* Frag = GetThrowableFrag();
	if (!Frag) return;

	const float GrenadeAO_Yaw = FRotator::NormalizeAxis(GetControlRotation().Yaw - GetActorRotation().Yaw);
	const FVector Dir = FRotationMatrix(FRotator(GetControlRotation().Pitch, GetActorRotation().Yaw + GrenadeAO_Yaw, 0.f)).GetUnitAxis(EAxis::X);
	const float SpeedCm = ((ThrowMode == EThrowMode::Overhand) ? Frag->ThrowSpeed_Overhand : Frag->ThrowSpeed_Underhand) * 100.f;
	const FVector StartLoc = GetGrenadeStartLocation(Dir);

	FPredictProjectilePathParams Params;
	Params.StartLocation = StartLoc;
	Params.LaunchVelocity = Dir * SpeedCm;
	Params.bTraceWithCollision = true;
	Params.ProjectileRadius = 3.f;
	Params.MaxSimTime = Frag->FuseTime;
	Params.SimFrequency = 30.f;
	Params.TraceChannel = ECC_Visibility;
	Params.ActorsToIgnore.Add(this);
	Params.DrawDebugType = EDrawDebugTrace::None;

	FPredictProjectilePathResult Result;
	UGameplayStatics::PredictProjectilePath(this, Params, Result);

	const TArray<FPredictProjectilePathPointData>& Path = Result.PathData;
	const int32 NumSegments = Path.Num() - 1;

	for (int32 i = 0; i < NumSegments; ++i)
	{
		const bool bDashVisible = (i % 2 == 0);

		USplineMeshComponent* Seg = nullptr;
		if (TrajectorySegments.IsValidIndex(i))
		{
			Seg = TrajectorySegments[i];
		}
		else
		{
			Seg = NewObject<USplineMeshComponent>(this);
			Seg->SetMobility(EComponentMobility::Movable);
			Seg->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Seg->SetGenerateOverlapEvents(false);
			Seg->ForwardAxis = ESplineMeshAxis::Z;
			Seg->SetCastShadow(false);
			if (TrajectoryMesh) Seg->SetStaticMesh(TrajectoryMesh);
			if (TrajectoryMaterial) Seg->SetMaterial(0, TrajectoryMaterial);
			Seg->SetVisibility(true);
			Seg->RegisterComponent();
			AddInstanceComponent(Seg);
			TrajectorySegments.Add(Seg);
		}

		Seg->SetHiddenInGame(!bDashVisible);
		if (bDashVisible)
		{
			Seg->SetWorldTransform(FTransform::Identity);
			const FVector TangentStart = Path[i].Velocity / Params.SimFrequency;
			const FVector TangentEnd = Path[i + 1].Velocity / Params.SimFrequency;
			Seg->SetStartAndEnd(Path[i].Location, TangentStart, Path[i + 1].Location, TangentEnd);
			Seg->SetStartScale(FVector2D(0.03f, 0.03f));
			Seg->SetEndScale(FVector2D(0.03f, 0.03f));
		}
	}

	for (int32 i = NumSegments; i < TrajectorySegments.Num(); ++i)
	{
		if (TrajectorySegments[i]) TrajectorySegments[i]->SetHiddenInGame(true);
	}

	if (Result.HitResult.bBlockingHit && GrenadeLandingMarker)
	{
		GrenadeLandingMarker->SetWorldLocation(Result.HitResult.ImpactPoint + Result.HitResult.ImpactNormal * 2.f);
		GrenadeLandingMarker->SetHiddenInGame(false);
	}
	else if (GrenadeLandingMarker)
	{
		GrenadeLandingMarker->SetHiddenInGame(true);
	}
}

void APlayerCharacter::HideGrenadeTrajectory()
{
	if (GrenadeLandingMarker) GrenadeLandingMarker->SetHiddenInGame(true);
	for (USplineMeshComponent* Seg : TrajectorySegments)
	{
		if (Seg) Seg->SetHiddenInGame(true);
	}
}

bool APlayerCharacter::IsHoldingFireArm() const
{
	return CharacterHeldSlot == ECharacterHeldSlot::Primary1 || CharacterHeldSlot == ECharacterHeldSlot::Primary2 || CharacterHeldSlot == ECharacterHeldSlot::Secondary;
}

EWeaponFireMode APlayerCharacter::GetCurrentFireModeEnum() const
{
	int32 SlotIndex = -1;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) SlotIndex = 0;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) SlotIndex = 1;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Secondary) SlotIndex = 2;
	if (SlotIndex == -1) return EWeaponFireMode::SemiAuto;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return EWeaponFireMode::SemiAuto;

	UBackpackItemInstance* WeaponItem = Comp->GetWeaponSlotItem(SlotIndex);
	if (!WeaponItem || !WeaponItem->Definition) return EWeaponFireMode::SemiAuto;

	UBackpackItemFragment_Weapon* WeaponFrag = Cast<UBackpackItemFragment_Weapon>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(WeaponItem->Definition->GetClass(), UBackpackItemFragment_Weapon::StaticClass()));
	return GetCurrentFireMode(WeaponItem, WeaponFrag);
}

UAnimMontage* APlayerCharacter::ResolveEquipMontage(ECharacterHeldSlot Slot) const
{
	switch (Slot)
	{
	case ECharacterHeldSlot::Primary1:  return EquipPrimary1Montage;
	case ECharacterHeldSlot::Primary2:  return EquipPrimary2Montage;
	case ECharacterHeldSlot::Secondary: return EquipSecondaryMontage;
	case ECharacterHeldSlot::Melee:     return EquipMeleeMontage;
	case ECharacterHeldSlot::Throwable: return EquipThrowableMontage;
	default: return nullptr;
	}
}

void APlayerCharacter::SuppressHeldWeaponFollow(float Seconds)
{
	SuppressHeldWeaponFollowUntil = GetWorld() ? GetWorld()->GetTimeSeconds() + Seconds : -100.f;
}

void APlayerCharacter::ClearPendingOldHeldMesh()
{
	GetWorldTimerManager().ClearTimer(OldHeldMeshCleanupTimerHandle);
	if (IsValid(PendingOldHeldMesh))
	{
		ClearAttachmentsFromWeaponMesh(PendingOldHeldMesh);
		PendingOldHeldMesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		PendingOldHeldMesh->SetVisibility(false, true);
		PendingOldHeldMesh->DestroyComponent();
	}
	PendingOldHeldMesh = nullptr;
}

void APlayerCharacter::OnHeldWeaponRefreshSafety()
{
	bPendingHeldWeaponRefresh = false;
	bIsSwitchingWeapon = false;
	CurrentSwitchWeaponMontage = nullptr;
	ClearPendingOldHeldMesh();
	RefreshWeaponVisuals();
	UpdateCharacterHeldSlotAnimLayer();
}

int32 APlayerCharacter::GetCurrentWeaponSlotIndex() const
{
	switch (CharacterHeldSlot)
	{
	case ECharacterHeldSlot::Primary1:  return 0;
	case ECharacterHeldSlot::Primary2:  return 1;
	case ECharacterHeldSlot::Secondary: return 2;
	default: return -1;
	}
}

void APlayerCharacter::NotifyHeldWeaponSlotContentChanged(int32 SlotIndex)
{
	if (!HasAuthority()) return;

	int32 HeldIndex = GetCurrentWeaponSlotIndex();
	if (HeldIndex != SlotIndex)
	{
		RefreshWeaponVisuals();
		return;
	}

	if (APlayerState* OwnerPS = GetPlayerState())
	{
		if (UBackpackManagerComponent* OwnerComp = OwnerPS->FindComponentByClass<UBackpackManagerComponent>())
		{
			CurrentHeldWeaponInstance = OwnerComp->GetWeaponSlotItem(SlotIndex);
		}
	}

	ClearPendingOldHeldMesh();
	if (WeaponMeshComponents.IsValidIndex(SlotIndex))
	{
		USkeletalMeshComponent* OldMesh = WeaponMeshComponents[SlotIndex];
		WeaponMeshComponents[SlotIndex] = nullptr;
		if (IsValid(OldMesh))
		{
			ClearAttachmentsFromWeaponMesh(OldMesh);
			OldMesh->DestroyComponent();
		}
	}

	bPendingHeldWeaponRefresh = false;
	bIsInterpolatingWeapon = false;
	InterpWeaponMesh = nullptr;
	RefreshWeaponVisuals();

	UAnimMontage* EquipMontage = ResolveEquipMontage(CharacterHeldSlot);
	if (EquipMontage)
	{
		CurrentSwitchWeaponMontage = EquipMontage;
		bAttachToHandWhenNotifyFires = true;
		bIsSwitchingWeapon = true;

		const float PlayRate = (CharacterHeldSlot == ECharacterHeldSlot::Primary1
			|| CharacterHeldSlot == ECharacterHeldSlot::Primary2
			|| CharacterHeldSlot == ECharacterHeldSlot::Secondary) ? -1.f : 1.f;

		Multicast_PlaySwitchWeaponMontage(EquipMontage, PlayRate);
		Server_PlaySwitchWeaponMontage(EquipMontage, PlayRate);

		GetWorldTimerManager().ClearTimer(WeaponSwitchSafetyTimerHandle);
		GetWorldTimerManager().SetTimer(WeaponSwitchSafetyTimerHandle, this, &APlayerCharacter::OnHeldWeaponRefreshSafety, 1.5f, false);
	}
	else
	{
		bPendingHeldWeaponRefresh = false;
		RefreshWeaponVisuals();
	}
}

void APlayerCharacter::BeginClimbState()
{
	if (bIsADS) { bIsADS = false; bIsAiming = false; ApplyCameraState(); Server_SetAiming(false); ApplyCharacterGait(); }
	bIsSoftAiming = false;
	bIsClimbing = true;
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Ignore);
}

void APlayerCharacter::EndClimbState()
{
	bIsClimbing = false;
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->Velocity = FVector::ZeroVector;
		Move->bJustTeleported = true;
		if (Move->MovementMode == MOVE_Flying)
		{
			Move->SetMovementMode(MOVE_Walking);
		}
	}
}

bool APlayerCharacter::ShouldEnableUpperBodyAim() const
{
	return CharacterHeldSlot == ECharacterHeldSlot::Throwable && bIsCookingGrenade;
}

FString APlayerCharacter::GetCurrentWeaponName() const
{
	if (CurrentHeldWeaponInstance && CurrentHeldWeaponInstance->Definition)
	{
		return CurrentHeldWeaponInstance->Definition->ItemName.ToString();
	}

	return NSLOCTEXT("PUBG", "Kill_Fist", "拳头").ToString();
}

bool APlayerCharacter::ShouldEnableWeaponIK() const
{
	if (!IsHoldingFireArm())
	{
		return false;
	}

	if (bIsSwitchingWeapon || bIsInterpolatingWeapon || PendingHeldSlotProcessing)
	{
		return false;
	}

	if (!GetHeldWeaponComp())
	{
		return false;
	}

	return true;
}

void APlayerCharacter::Server_SetThrowMode_Implementation(EThrowMode NewMode)
{
	ThrowMode = NewMode;
}

void APlayerCharacter::Server_PlayGrenadeMontage_Implementation(UAnimMontage* MontageToPlay)
{
	Multicast_PlayGrenadeMontage(MontageToPlay);
}

void APlayerCharacter::Multicast_PlayGrenadeMontage_Implementation(UAnimMontage* MontageToPlay)
{
	if (IsLocallyControlled()) return;
	if (!MontageToPlay || !GetMesh()) return;
	if (UAnimInstance* AnimInst = GetMesh()->GetAnimInstance())
	{
		AnimInst->Montage_Play(MontageToPlay);
	}
}

void APlayerCharacter::Server_ThrowGrenade_Implementation(FVector_NetQuantizeNormal ThrowDirection, float RemainingFuse)
{
	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp) return;

	UBackpackItemInstance* Item = Comp->GetWeaponSlotItem(4);
	if (!Item || !Item->Definition) return;

	UBackpackItemFragment_Throwable* Frag = Cast<UBackpackItemFragment_Throwable>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(Item->Definition->GetClass(), UBackpackItemFragment_Throwable::StaticClass()));
	if (!Frag) return;

	const FVector Dir = FVector(ThrowDirection).GetSafeNormal();
	const float SpeedCm = ((ThrowMode == EThrowMode::Overhand) ? Frag->ThrowSpeed_Overhand : Frag->ThrowSpeed_Underhand) * 100.f;

	const FVector SpawnLoc = GetGrenadeStartLocation(Dir);

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.Instigator = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (AGrenadeProjectile* Grenade = GetWorld()->SpawnActor<AGrenadeProjectile>(AGrenadeProjectile::StaticClass(), SpawnLoc, Dir.Rotation(), Params))
	{
		Grenade->InitGrenade(Dir, SpeedCm, Item->Definition, FMath::Clamp(RemainingFuse, 0.f, Frag->FuseTime));
	}

	if (Comp->ConsumeWeaponSlotItem(4, 1) && !Comp->GetWeaponSlotItem(4))
	{
		Server_SetCharacterHeldSlot(ECharacterHeldSlot::Unarmed);
	}
}

void APlayerCharacter::AnimNotify_AttachWeaponToHand()
{
	if (!bAttachToHandWhenNotifyFires) return;

	USkeletalMeshComponent* WeaponMesh = GetHeldWeaponComp();
	if (!WeaponMesh) return;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp || !CurrentHeldWeaponInstance || !CurrentHeldWeaponInstance->Definition) return;

	UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(CurrentHeldWeaponInstance->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
	if (!MountFrag || !GetMesh()) return;

	InterpWeaponMesh = WeaponMesh;
	InterpStartLoc = WeaponMesh->GetComponentLocation();
	InterpStartRot = WeaponMesh->GetComponentRotation();
	InterpTargetSocket = MountFrag->HeldSocketName;

	WeaponMesh->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

	InterpAlpha = 0.f;
	bIsInterpolatingWeapon = true;
}

void APlayerCharacter::AnimNotify_AttachWeaponToBack()
{
	if (bAttachToHandWhenNotifyFires) return;

	int32 LastIndex = -1;
	switch (CharacterHeldSlot)
	{
	case ECharacterHeldSlot::Primary1:  LastIndex = 0; break;
	case ECharacterHeldSlot::Primary2:  LastIndex = 1; break;
	case ECharacterHeldSlot::Secondary: LastIndex = 2; break;
	case ECharacterHeldSlot::Melee:     LastIndex = 3; break;
	case ECharacterHeldSlot::Throwable: LastIndex = 4; break;
	default: break;
	}

	if (!WeaponMeshComponents.IsValidIndex(LastIndex)) return;
	USkeletalMeshComponent* WeaponMesh = WeaponMeshComponents[LastIndex];
	if (!WeaponMesh) return;

	InterpWeaponMesh = WeaponMesh;

	APlayerState* PS = GetPlayerState();
	UBackpackManagerComponent* Comp = PS ? PS->FindComponentByClass<UBackpackManagerComponent>() : nullptr;
	if (!Comp || !GetMesh()) return;

	UBackpackItemInstance* LastWeaponItem = Comp->GetWeaponSlotItem(LastIndex);
	if (!LastWeaponItem || !LastWeaponItem->Definition) return;

	UBackpackItemFragment_Mount* MountFrag = Cast<UBackpackItemFragment_Mount>(UBackpackItemDefinition::FindBackpackItemFragmentByClass(LastWeaponItem->Definition->GetClass(), UBackpackItemFragment_Mount::StaticClass()));
	if (!MountFrag) return;

	FName TargetSocketName = MountFrag->AttachSocketName;
	if (CharacterHeldSlot == ECharacterHeldSlot::Primary1) TargetSocketName = Primary1Socket_Character;
	else if (CharacterHeldSlot == ECharacterHeldSlot::Primary2) TargetSocketName = Primary2Socket_Character;

	if (TargetSocketName == NAME_None) return;

	InterpStartLoc = WeaponMesh->GetComponentLocation();
	InterpStartRot = WeaponMesh->GetComponentRotation();
	InterpTargetSocket = TargetSocketName;

	InterpAlpha = 0.f;
	bIsInterpolatingWeapon = true;
}
