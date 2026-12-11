// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ZoneWallActor.generated.h"

class UProceduralMeshComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;

UCLASS()
class PUBG_API AZoneWallActor : public AActor
{
	GENERATED_BODY()

public:
	AZoneWallActor();

	UFUNCTION(BlueprintCallable, Category = "ZoneWall")
	void SetWallVisible(bool bVisible);

	void UpdateWallGeometry(const FVector& Center, float Radius);

protected:
	virtual void BeginPlay() override;

	float BuiltRadius = -1.f;

	void EnsureMaterial();

	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall")
	FLinearColor WallColor = FLinearColor(0.30f, 0.33f, 0.90f, 1.0f);

	void RebuildMesh(float Radius);

	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall|Quality")
	float RebuildThreshold = 10.f;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall|Quality")
	int32 Segments = 128;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall")
	float WallBottomOffset = 300.f;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall")
	float WallBottomRatio = 0.35f;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall")
	float WallHeight = 3000.f;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall")
	float WallHeightRatio = 2.5f;
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> WallMID;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall")
	TObjectPtr<UMaterialInterface> WallMaterial;
	UPROPERTY(VisibleAnywhere, Category = "ZoneWall")
	TObjectPtr<UProceduralMeshComponent> WallMesh;
	UPROPERTY(EditDefaultsOnly, Category = "ZoneWall", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float WallOpacity = 0.75f;
};
