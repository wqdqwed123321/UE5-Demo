// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BulletProjectile.generated.h"

class UGameplayEffect;
class UMaterialInterface;
class UNiagaraSystem;
class UProjectileMovementComponent;
class USphereComponent;

UCLASS()
class PUBG_API ABulletProjectile : public AActor
{
	GENERATED_BODY()

public:
	ABulletProjectile();

	UPROPERTY(EditDefaultsOnly)
	float BulletHoleDecalLifeSpan = 30.f;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UMaterialInterface> BulletHoleDecalMaterial;
	UPROPERTY(EditDefaultsOnly)
	float BulletHoleDecalSize = 18.f;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> DamageEffectClass;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> DefaultImpactFX;
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UNiagaraSystem> FleshImpactFX;
	UPROPERTY(EditDefaultsOnly)
	TMap<TEnumAsByte<EPhysicalSurface>, TObjectPtr<UNiagaraSystem>> ImpactFXMap;

	void InitBullet(const FVector& InDirection, float InSpeedMS, float InGravityScale, const FVector& InStartLocation, float InBaseDamage, float InFalloffStart, float InFalloffEnd, float InMinMultiplier, float InHeadshotMultiplier, float InChestMultiplier, AController* InInstigatorController);

	virtual void Tick(float DeltaTime) override;

	UPROPERTY()
	bool bVisualOnly = false;

protected:
	void ApplyDamageToTarget(AActor* Target, const FHitResult& Hit);

	virtual void BeginPlay() override;

	float CalcDamage(float DistanceCm, FName BoneName) const;

	UFUNCTION()
	void HandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

private:
	float BaseDamage;
	float ChestMultiplier;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> CollisionComp;
	float FalloffEnd;
	float FalloffStart;
	float HeadshotMultiplier;
	TWeakObjectPtr<AController> InstigatorController;
	float MinMultiplier;
	FVector PreviousLocation = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	FVector StartLocation;
};
