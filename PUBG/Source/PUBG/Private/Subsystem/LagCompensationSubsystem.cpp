// Fill out your copyright notice in the Description page of Project Settings.

#include "Subsystem/LagCompensationSubsystem.h"

#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Components/CapsuleComponent.h"

void ULagCompensationSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!GetWorld()) return;
	if (GetWorld()->GetNetMode() == NM_Client) return;

	SampleAccumulator += DeltaTime;
	if (SampleAccumulator < SampleInterval) return;
	SampleAccumulator = 0.f;

	const float Now = GetWorld()->GetTimeSeconds();

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		APlayerController* PC = It->Get();
		if (!PC || !PC->GetPawn()) continue;

		AActor* Pawn = PC->GetPawn();
		TArray<FRewindSample>& Samples = History.FindOrAdd(Pawn);

		FRewindSample& NewSample = Samples.AddDefaulted_GetRef();
		NewSample.ServerTime = Now;
		NewSample.Location = Pawn->GetActorLocation();

		while (Samples.Num() > 1 && Now - Samples[0].ServerTime > HistorySeconds)
		{
			Samples.RemoveAt(0);
		}
	}
}

TStatId ULagCompensationSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(ULagCompensationSubsystem, STATGROUP_Tickables);
}

bool ULagCompensationSubsystem::HasHistoryFor(const AActor* Target) const
{
	const TArray<FRewindSample>* Samples = Target ? History.Find(const_cast<AActor*>(Target)) : nullptr;
	return Samples && Samples->Num() > 0;
}

FVector ULagCompensationSubsystem::GetRewoundLocation(const AActor* Target, float RewindTime) const
{
	if (!Target) return FVector::ZeroVector;

	const TArray<FRewindSample>* Samples = History.Find(const_cast<AActor*>(Target));
	if (!Samples || Samples->Num() == 0) return Target->GetActorLocation();

	const TArray<FRewindSample>& S = *Samples;
	if (RewindTime <= S[0].ServerTime) return S[0].Location;
	if (RewindTime >= S.Last().ServerTime) return S.Last().Location;

	for (int32 i = S.Num() - 1; i > 0; --i)
	{
		if (S[i].ServerTime >= RewindTime && S[i - 1].ServerTime <= RewindTime)
		{
			const float Span = FMath::Max(S[i].ServerTime - S[i - 1].ServerTime, KINDA_SMALL_NUMBER);
			const float Alpha = (RewindTime - S[i - 1].ServerTime) / Span;
			return FMath::Lerp(S[i - 1].Location, S[i].Location, Alpha);
		}
	}

	return S.Last().Location;
}

bool ULagCompensationSubsystem::RewindTraceHit(const AActor* Shooter, const FVector& Start, const FVector& End,
	float RewindTime, FHitResult& OutHit) const
{
	UWorld* World = GetWorld();
	if (!World || !Shooter) return false;

	FCollisionQueryParams WallParams(SCENE_QUERY_STAT(RewindWall), false, Shooter);
	for (const auto& Pair : History)
	{
		if (AActor* Pawn = Pair.Key.Get())
		{
			WallParams.AddIgnoredActor(Pawn);
		}
	}

	FHitResult WallHit;
	const bool bBlocked = World->LineTraceSingleByChannel(WallHit, Start, End, ECC_Visibility, WallParams);
	const FVector EffectiveEnd = bBlocked ? WallHit.ImpactPoint : End;

	bool bAnyHit = false;
	float BestScore = MAX_flt;

	for (const auto& Pair : History)
	{
		AActor* Target = Pair.Key.Get();
		if (!Target || Target == Shooter) continue;
		if (!Target->IsA(APawn::StaticClass())) continue;

		float CapsuleHalfHeight = 88.f;
		float CapsuleRadius = 34.f;
		const ACharacter* TargetChar = Cast<ACharacter>(Target);
		if (TargetChar)
		{
			if (const UCapsuleComponent* Capsule = TargetChar->GetCapsuleComponent())
			{
				CapsuleHalfHeight = Capsule->GetScaledCapsuleHalfHeight();
				CapsuleRadius = Capsule->GetScaledCapsuleRadius();
			}
		}

		const FVector OldFeet = GetRewoundLocation(Target, RewindTime);
		const int32 NumSamples = 7;
		FVector BestPointOnRay = FVector::ZeroVector;
		float BestSampleDist = MAX_flt;
		float BestSampleZ = 0.f;

		for (int32 k = 0; k < NumSamples; ++k)
		{
			const float ZOffset = CapsuleHalfHeight * (static_cast<float>(k) / static_cast<float>(NumSamples - 1) * 2.f - 1.f);
			const FVector SamplePoint = OldFeet + FVector(0.f, 0.f, CapsuleHalfHeight + ZOffset);
			const FVector ClosestOnRay = FMath::ClosestPointOnSegment(SamplePoint, Start, EffectiveEnd);
			const float RadialDist = FVector::Dist(ClosestOnRay, SamplePoint);
			if (RadialDist > CapsuleRadius + 2.f) continue;

			if (RadialDist < BestSampleDist)
			{
				BestSampleDist = RadialDist;
				BestPointOnRay = ClosestOnRay;
				BestSampleZ = ZOffset;
			}
		}
		if (BestSampleDist >= MAX_flt) continue;

		const float Score = FVector::Dist(Start, BestPointOnRay);
		if (Score >= BestScore) continue;

		if (bBlocked && Score > FVector::Dist(Start, WallHit.ImpactPoint)) continue;

		BestScore = Score;
		bAnyHit = true;

		OutHit = FHitResult();
		OutHit.bBlockingHit = true;
		OutHit.Location = BestPointOnRay;
		OutHit.ImpactPoint = BestPointOnRay;
		OutHit.ImpactNormal = (Start - BestPointOnRay).GetSafeNormal();

		UPrimitiveComponent* HitComponent = TargetChar ? Cast<UPrimitiveComponent>(TargetChar->GetCapsuleComponent()) : nullptr;
		if (!HitComponent)
		{
			HitComponent = Cast<UPrimitiveComponent>(Target->GetRootComponent());
		}
		OutHit.Component = HitComponent;

		if (BestSampleZ > CapsuleHalfHeight * 0.45f)
		{
			OutHit.BoneName = FName("head");
		}
		else if (BestSampleZ > CapsuleHalfHeight * 0.1f)
		{
			OutHit.BoneName = FName("spine_03");
		}
		else
		{
			OutHit.BoneName = FName("spine_01");
		}
	}

	return bAnyHit;
}
