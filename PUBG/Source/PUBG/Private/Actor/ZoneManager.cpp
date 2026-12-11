// Fill out your copyright notice in the Description page of Project Settings.

#include "Actor/ZoneManager.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "Character/PlayerCharacter.h"
#include "EngineUtils.h"
#include "GameMode/PlayGameMode.h"
#include "GameplayEffect.h"
#include "Net/UnrealNetwork.h"
#include "PUBGGameplayTag.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

AZoneManager::AZoneManager()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;
	bAlwaysRelevant = true;
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
}

void AZoneManager::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AZoneManager, CurrentCenter);
	DOREPLIFETIME(AZoneManager, CurrentRadius);
	DOREPLIFETIME(AZoneManager, TargetCenter);
	DOREPLIFETIME(AZoneManager, TargetRadius);
	DOREPLIFETIME(AZoneManager, ZoneState);
	DOREPLIFETIME(AZoneManager, StateTimeRemaining);
	DOREPLIFETIME(AZoneManager, PhaseIndex);
}

void AZoneManager::BeginPlay()
{
	Super::BeginPlay();

	if (!HasAuthority()) return;

	CurrentCenter = TargetCenter = FVector::ZeroVector;
	CurrentRadius = TargetRadius = InitialRadius;

	if (Phases.Num() > 0)
	{
		PhaseIndex = 0;
		ZoneState = EZoneState::Waiting;
		PickTargetCircle();
		ServerStateTimeLeft = Phases[0].WaitTime;
		StateTimeRemaining = ServerStateTimeLeft;
	}
	else
	{
		ZoneState = EZoneState::Finished;
	}

	GetWorldTimerManager().SetTimer(DamageTimerHandle, this, &AZoneManager::ApplyZoneDamage, 1.0f, true);
}

void AZoneManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TickZoneWall();
	TickLocalBlueTint();

	if (!HasAuthority() || !bMatchStarted || ZoneState == EZoneState::Finished || Phases.Num() == 0) return;

	ServerStateTimeLeft -= DeltaTime;

	if (ZoneState == EZoneState::Waiting)
	{
		if (ServerStateTimeLeft <= 0.f)
		{
			ZoneState = EZoneState::Shrinking;
			ShrinkStartCenter = CurrentCenter;
			ShrinkStartRadius = CurrentRadius;
			ShrinkDuration = Phases[PhaseIndex].ShrinkTime;
			ServerStateTimeLeft = ShrinkDuration;
		}
	}
	else if (ZoneState == EZoneState::Shrinking)
	{
		const float Alpha = FMath::Clamp(1.f - ServerStateTimeLeft / ShrinkDuration, 0.f, 1.f);
		CurrentCenter = FMath::Lerp(ShrinkStartCenter, FVector(TargetCenter), Alpha);
		CurrentRadius = FMath::Lerp(ShrinkStartRadius, TargetRadius, Alpha);

		if (ServerStateTimeLeft <= 0.f)
		{
			CurrentCenter = TargetCenter;
			CurrentRadius = TargetRadius;

			if (PhaseIndex + 1 < Phases.Num())
			{
				PhaseIndex++;
				ZoneState = EZoneState::Waiting;
				PickTargetCircle();
				ServerStateTimeLeft = Phases[PhaseIndex].WaitTime;
			}
			else
			{
				ZoneState = EZoneState::Finished;
			}
		}
	}

	RepTimer -= DeltaTime;
	if (RepTimer <= 0.f)
	{
		RepTimer = 0.25f;
		StateTimeRemaining = FMath::Max(0.f, ServerStateTimeLeft);
	}
}

void AZoneManager::PickTargetCircle()
{
	const FZonePhaseInfo& Phase = Phases[PhaseIndex];
	TargetRadius = CurrentRadius * Phase.RadiusScale;

	const float MaxOffset = FMath::Max(0.f, CurrentRadius - TargetRadius);
	const float Angle = FMath::FRandRange(0.f, 2.f * PI);
	const float Dist = FMath::Sqrt(FMath::FRand()) * MaxOffset;
	TargetCenter = CurrentCenter + FVector(FMath::Cos(Angle) * Dist, FMath::Sin(Angle) * Dist, 0.f);
}

float AZoneManager::GetCurrentDamagePerSecond() const
{
	if (Phases.Num() == 0) return 0.f;
	const int32 Idx = FMath::Clamp(PhaseIndex, 0, Phases.Num() - 1);
	return Phases[Idx].DamagePerSecond;
}

void AZoneManager::ApplyZoneDamage()
{
	if (!HasAuthority() || !DamageEffectClass || PhaseIndex < 0) return;

	const float DPS = GetCurrentDamagePerSecond();
	if (DPS <= 0.f) return;

	for (TActorIterator<APlayerCharacter> It(GetWorld()); It; ++It)
	{
		APlayerCharacter* Character = *It;
		if (!Character || Character->GetLifeState() == ECharacterLifeState::Dead) continue;

		const FVector2D Delta2D(Character->GetActorLocation().X - CurrentCenter.X, Character->GetActorLocation().Y - CurrentCenter.Y);
		if (Delta2D.SizeSquared() <= CurrentRadius * CurrentRadius) continue;

		IAbilitySystemInterface* ASI = Cast<IAbilitySystemInterface>(Character);
		UAbilitySystemComponent* ASC = ASI ? ASI->GetAbilitySystemComponent() : nullptr;
		if (!ASC) continue;

		FGameplayEffectContextHandle Context = ASC->MakeEffectContext();
		FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(DamageEffectClass, 1.f, Context);
		if (Spec.IsValid())
		{
			Character->SetLastKillerPS(nullptr);
			Spec.Data->SetSetByCallerMagnitude(PUBGGameplayTag::PUBG_GE_Damage, -DPS);
			ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
		}
	}
}

void AZoneManager::EnsureZoneWall()
{
	if (IsValid(ZoneWall)) return;

	UWorld* World = GetWorld();
	if (!World) return;

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	UClass* WallClass = ZoneWallClass ? ZoneWallClass.Get() : AZoneWallActor::StaticClass();
	ZoneWall = World->SpawnActor<AZoneWallActor>(WallClass, GetActorTransform(), SpawnParams);

}

void AZoneManager::TickZoneWall()
{
	if (!bDrawZoneWall) return;
	if (GetNetMode() == NM_DedicatedServer) return;

	EnsureZoneWall();
	if (!IsValid(ZoneWall)) return;

	ZoneWall->UpdateWallGeometry(CurrentCenter, CurrentRadius);
}

void AZoneManager::TickLocalBlueTint()
{
	if (GetNetMode() == NM_DedicatedServer) return;

	UWorld* World = GetWorld();
	if (!World) return;

	APlayerController* PC = World->GetFirstPlayerController();
	if (!PC || !PC->IsLocalController() || !PC->PlayerCameraManager) return;

	APawn* Pawn = PC->GetPawn();
	if (!Pawn) return;

	if (!IsValid(LocalBlueTintModifier))
	{
		LocalBlueTintModifier = Cast<UZoneBlueCameraModifier>(
			PC->PlayerCameraManager->AddNewCameraModifier(UZoneBlueCameraModifier::StaticClass()));
	}
	if (!IsValid(LocalBlueTintModifier)) return;

	const float Radius = FMath::Max(CurrentRadius, 1.f);
	const float Dist = FVector::Dist2D(Pawn->GetActorLocation(), FVector(CurrentCenter));

	float Blend = 0.f;
	if (Dist > Radius)
	{
		const float Band = FMath::Max(Radius * 0.05f, 200.f);
		const float Out = FMath::Clamp((Dist - Radius) / Band, 0.f, 1.f);
		Blend = FMath::Lerp(0.7f, 1.0f, Out);
	}

	LocalBlueTintModifier->SetBlend(Blend);
}
