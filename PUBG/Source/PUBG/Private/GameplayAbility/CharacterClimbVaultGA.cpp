#include "GameplayAbility/CharacterClimbVaultGA.h"

#include "MotionWarpingComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Character/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"

UCharacterClimbVaultGA::UCharacterClimbVaultGA()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

bool UCharacterClimbVaultGA::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags)) return false;

	const APlayerCharacter* Char = Cast<APlayerCharacter>(ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr);
	if (!Char) return false;

	FClimbVaultDetectResult Result;
	return DetectClimbTarget(Char, Result);
}

void UCharacterClimbVaultGA::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	APlayerCharacter* Char = Cast<APlayerCharacter>(GetAvatarActorFromActorInfo());
	if (!Char) { EndAbility(Handle, ActorInfo, ActivationInfo, true, true); return; }

	FClimbVaultDetectResult Result;
	if (!DetectClimbTarget(Char, Result) || !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	int32 TierIdx = -1;
	UAnimMontage* Montage = SelectTierMontage(Result.ObstacleHeight, Result.bIsVault, &TierIdx);
	if (!Montage) { EndAbility(Handle, ActorInfo, ActivationInfo, true, false); return; }

	const float CapsuleRadius = Char->GetCapsuleComponent()->GetScaledCapsuleRadius();
	const float MinStandOff = CapsuleRadius + 20.f;
	if (Result.WallDistance < MinStandOff)
	{
		const float BackOff = MinStandOff - Result.WallDistance;
		const FVector BackDir = -Char->GetActorForwardVector();
		Char->SetActorLocation(Char->GetActorLocation() + BackDir * BackOff, true);

		UE_LOG(LogTemp, Warning, TEXT("PUBGClimb: %s 离墙太近(%.1f)，后退 %.1f 到 %.1f 再爬"),
			*Char->GetName(), Result.WallDistance, BackOff, MinStandOff);
	}

	const float HalfH = Char->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector FinalCapsuleCenter = Result.FinalFeetLocation + FVector(0.f, 0.f, HalfH + LandingZOffset);

	Char->ClimbTopTarget = Result.LedgePoint;
	Char->ClimbWarpTarget = FinalCapsuleCenter;
	Char->ForceNetUpdate();

	if (UMotionWarpingComponent* MW = Char->FindComponentByClass<UMotionWarpingComponent>())
	{
		MW->AddOrUpdateWarpTargetFromLocation(TEXT("ClimbTop"), Result.LedgePoint);
		MW->AddOrUpdateWarpTargetFromLocation(WarpTargetName, FinalCapsuleCenter);
		if (Result.bIsVault && TierIdx >= 0)
		{
			static const float VaultRiseAtWall[5] = { 57.f, 80.f, 108.f, 145.f, 185.f };
			FVector WallFacePoint = Char->GetActorLocation() + Char->GetActorForwardVector() * Result.WallDistance;
			WallFacePoint.Z = Char->GetActorLocation().Z + VaultRiseAtWall[TierIdx];
			MW->AddOrUpdateWarpTargetFromLocation(TEXT("ClimbWall"), WallFacePoint);
		}
	}

	Char->BeginClimbState();

	if (Char->HasAuthority())
	{
		Char->Multicast_PlayClimbMontage(Montage);
	}

	UE_LOG(LogTemp, Warning, TEXT("PUBGClimb: %s 触发攀爬 %s 高度=%.0f 蒙太奇=%s"),
		*Char->GetName(),
		Char->HasAuthority() ? TEXT("服务端") : (Char->IsLocallyControlled() ? TEXT("本地预测") : TEXT("其他")),
		Result.ObstacleHeight, *Montage->GetName());

	UAbilityTask_PlayMontageAndWait* Task = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, Montage, 1.f, NAME_None, false);
	Task->OnCompleted.AddDynamic(this, &UCharacterClimbVaultGA::OnMontageFinished);
	Task->OnInterrupted.AddDynamic(this, &UCharacterClimbVaultGA::OnMontageFinished);
	Task->OnCancelled.AddDynamic(this, &UCharacterClimbVaultGA::OnMontageFinished);
	Task->ReadyForActivation();
}

void UCharacterClimbVaultGA::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (APlayerCharacter* Char = Cast<APlayerCharacter>(GetAvatarActorFromActorInfo()))
	{
		if (bWasCancelled)
		{
			if (UAnimInstance* AnimInst = Char->GetMesh() ? Char->GetMesh()->GetAnimInstance() : nullptr)
			{
				AnimInst->Montage_Stop(0.2f);
			}
		}

		if (UWorld* World = Char->GetWorld())
		{
			UCapsuleComponent* Capsule = Char->GetCapsuleComponent();
			const float HalfH = Capsule->GetScaledCapsuleHalfHeight();
			const FVector CurLoc = Char->GetActorLocation();

			FHitResult LandHit;
			FCollisionQueryParams LandParams(SCENE_QUERY_STAT(ClimbLand), false, Char);
			if (World->LineTraceSingleByChannel(LandHit,
				CurLoc + FVector(0.f, 0.f, HalfH),
				CurLoc - FVector(0.f, 0.f, HalfH + 60.f), ECC_Visibility, LandParams))
			{
				FVector NewLoc = CurLoc;
				NewLoc.Z = LandHit.ImpactPoint.Z + HalfH;
				Char->SetActorLocation(NewLoc, false, nullptr, ETeleportType::TeleportPhysics);
			}
		}

		Char->EndClimbState();
	}
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UCharacterClimbVaultGA::OnMontageFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

UAnimMontage* UCharacterClimbVaultGA::SelectTierMontage(float Height, bool bVault, int32* OutTierIdx) const
{
	static const float RefHeights[] = { 60.f, 90.f, 120.f, 160.f, 200.f };

	const TObjectPtr<UAnimMontage> VaultTiers[] = { VaultMontage60, VaultMontage90, VaultMontage120, VaultMontage160, VaultMontage200 };
	const TObjectPtr<UAnimMontage> ClimbTiers[] = { ClimbMontage60, ClimbMontage90, ClimbMontage120, ClimbMontage160, ClimbMontage200 };
	const TObjectPtr<UAnimMontage>* Tiers = bVault ? VaultTiers : ClimbTiers;

	int32 BestIdx = 0;
	float BestDist = MAX_FLT;
	for (int32 i = 0; i < 5; ++i)
	{
		const float Dist = FMath::Abs(Height - RefHeights[i]);
		if (Dist < BestDist)
		{
			BestDist = Dist;
			BestIdx = i;
		}
	}

	for (int32 Offset = 0; Offset < 5; ++Offset)
	{
		const int32 Lower = BestIdx - Offset;
		const int32 Upper = BestIdx + Offset;
		if (Lower >= 0 && Tiers[Lower])
		{
			if (OutTierIdx) *OutTierIdx = Lower;
			return Tiers[Lower];
		}
		if (Upper < 5 && Tiers[Upper])
		{
			if (OutTierIdx) *OutTierIdx = Upper;
			return Tiers[Upper];
		}
	}
	return nullptr;
}

bool UCharacterClimbVaultGA::DetectClimbTarget(const APlayerCharacter* Char, FClimbVaultDetectResult& OutResult) const
{
	if (!Char || Char->bIsClimbing) return false;

	const UCapsuleComponent* Capsule = Char->GetCapsuleComponent();
	const float HalfHeight = Capsule->GetScaledCapsuleHalfHeight();
	const float Radius = Capsule->GetScaledCapsuleRadius();
	const FVector Forward = Char->GetActorForwardVector();
	const FVector Feet = Char->GetActorLocation() - FVector(0.f, 0.f, HalfHeight);

	FCollisionQueryParams Params(SCENE_QUERY_STAT(Climb), false, Char);
	UWorld* World = Char->GetWorld();
	if (!World) return false;

	const float SweepRadius = Radius - 2.f;

	FHitResult WallHit;
	const FVector Chest = Char->GetActorLocation() + FVector(0.f, 0.f, 20.f);
	bool bWallFound = World->SweepSingleByChannel(WallHit, Char->GetActorLocation(), Char->GetActorLocation() + Forward * ClimbForwardDistance,
		FQuat::Identity, ECC_Visibility, FCollisionShape::MakeCapsule(SweepRadius, HalfHeight - 20.f), Params)
		&& !WallHit.bStartPenetrating;
	if (!bWallFound)
	{
		bWallFound = World->LineTraceSingleByChannel(WallHit, Chest, Chest + Forward * (ClimbForwardDistance + Radius + 10.f), ECC_Visibility, Params);
	}
	if (!bWallFound) return false;
	if (FMath::Abs(WallHit.ImpactNormal.Z) > 0.2f) return false;

	OutResult.WallDistance = FMath::Max(0.f, FVector::DotProduct(WallHit.ImpactPoint - Char->GetActorLocation(), Forward));

	const float ScanStep = 15.f;
	const float ScanMax = MaxHeight + HalfHeight + 20.f;
	const float ScanDist = ClimbForwardDistance + Radius + 10.f;
	float OpenBottom = -1.f;
	float OpenTop = -1.f;
	bool bLintelFound = false;

	for (float H = 20.f; H <= ScanMax; H += ScanStep)
	{
		FHitResult ScanHit;
		const FVector ScanStart = Feet + FVector(0.f, 0.f, H) - Forward * 5.f;
		const bool bHit = World->LineTraceSingleByChannel(ScanHit, ScanStart, ScanStart + Forward * ScanDist, ECC_Visibility, Params);

		if (!bHit)
		{
			if (OpenBottom < 0.f) OpenBottom = H;
		}
		else if (OpenBottom >= 0.f)
		{
			OpenTop = H;
			bLintelFound = true;
			break;
		}
	}
	if (OpenBottom < 0.f) return false;
	if (bLintelFound && (OpenTop - OpenBottom) < MinOpeningHeight) return false;

	FHitResult TopHit;
	bool bTopFound = false;
	const float ProbeOffsets[] = { 3.f, 8.f, 15.f, 25.f, 35.f };
	for (const float Offset : ProbeOffsets)
	{
		FHitResult Hit;
		const FVector ProbeBase = WallHit.ImpactPoint + Forward * Offset;
		const FVector ProbeStart(ProbeBase.X, ProbeBase.Y, Feet.Z + OpenBottom - 3.f);
		const bool bHit = World->LineTraceSingleByChannel(Hit, ProbeStart, ProbeStart - FVector(0.f, 0.f, 40.f), ECC_Visibility, Params);

		if (!bHit || Hit.ImpactNormal.Z < 0.7f) continue;

		const float H = Hit.ImpactPoint.Z - Feet.Z;
		if (H < MinHeight || H > MaxHeight) continue;

		if (!bTopFound || Hit.ImpactPoint.Z > TopHit.ImpactPoint.Z)
		{
			TopHit = Hit;
			bTopFound = true;
		}
	}
	if (!bTopFound) return false;

	const float Height = TopHit.ImpactPoint.Z - Feet.Z;

	float TopDepth = 0.f;
	const float MaxProbeDepth = Radius * 2.f + 60.f;
	for (float D = 10.f; D <= MaxProbeDepth; D += 10.f)
	{
		FHitResult Hit;
		const FVector P = TopHit.ImpactPoint + Forward * D + FVector(0.f, 0.f, 10.f);
		const bool bHit = World->LineTraceSingleByChannel(Hit, P, P - FVector(0.f, 0.f, 20.f), ECC_Visibility, Params);

		if (!bHit || Hit.ImpactNormal.Z < 0.7f) break;
		TopDepth = D;
	}
	const bool bCanStandOnTop = TopDepth >= Radius * 2.f + 10.f;

	FHitResult BackFloorHit;
	const FVector BackProbe = TopHit.ImpactPoint + Forward * (Radius * 2.f + 15.f) + FVector(0.f, 0.f, 10.f);
	const bool bLandingHit = World->LineTraceSingleByChannel(BackFloorHit,
		BackProbe, BackProbe - FVector(0.f, 0.f, VaultMaxDrop + 100.f), ECC_Visibility, Params);

	if (!bCanStandOnTop)
	{
		OutResult.bIsVault = true;

		if (bLandingHit && BackFloorHit.ImpactNormal.Z > 0.7f
			&& (TopHit.ImpactPoint.Z - BackFloorHit.ImpactPoint.Z) <= VaultMaxDrop)
		{
			OutResult.bIsCliffVault = false;
			OutResult.FinalFeetLocation = BackFloorHit.ImpactPoint;
		}
		else
		{
			OutResult.bIsCliffVault = true;
			OutResult.FinalFeetLocation = TopHit.ImpactPoint + Forward * (Radius * 2.f + 15.f);
		}
	}
	else
	{
		OutResult.bIsVault = false;
		OutResult.bIsCliffVault = false;
		OutResult.FinalFeetLocation = TopHit.ImpactPoint + Forward * (Radius + 5.f);
	}
	OutResult.ObstacleHeight = Height;

	OutResult.LedgePoint = WallHit.ImpactPoint + Forward * HandLedgeOffset;
	OutResult.LedgePoint.Z = TopHit.ImpactPoint.Z;

	if (!OutResult.bIsCliffVault)
	{
		FHitResult LandHit;
		const FVector LandProbe = OutResult.FinalFeetLocation + FVector(0.f, 0.f, 10.f);
		if (World->LineTraceSingleByChannel(LandHit, LandProbe, LandProbe - FVector(0.f, 0.f, 40.f), ECC_Visibility, Params)
			&& LandHit.ImpactNormal.Z > 0.5f)
		{
			OutResult.FinalFeetLocation.Z = LandHit.ImpactPoint.Z;
		}
	}

	if (!OutResult.bIsCliffVault)
	{
		const FVector EndCenter = OutResult.FinalFeetLocation + FVector(0.f, 0.f, HalfHeight + 2.f);
		FHitResult BlockHit;
		const bool bBlocked = World->SweepSingleByChannel(BlockHit, EndCenter, EndCenter, FQuat::Identity, ECC_Visibility,
			FCollisionShape::MakeCapsule(SweepRadius, HalfHeight - 5.f), Params);
		if (bBlocked) return false;
	}

	if (!OutResult.bIsVault)
	{
		const FVector HeadCenter = OutResult.LedgePoint + FVector(0.f, 0.f, HalfHeight + 10.f);
		FHitResult BlockHit;
		const bool bBlocked = World->SweepSingleByChannel(BlockHit, HeadCenter, HeadCenter, FQuat::Identity, ECC_Visibility,
			FCollisionShape::MakeCapsule(SweepRadius, HalfHeight - 10.f), Params);
		if (bBlocked) return false;
	}

	return true;
}
